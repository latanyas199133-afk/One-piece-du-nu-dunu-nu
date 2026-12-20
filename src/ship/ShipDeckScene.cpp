#include <Geode/Geode.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>

#include "DeckFrame.hpp"
#include "IslandModel.hpp"
#include "SailingModel.hpp"
#include "TouchOwnership.hpp"
#include "VoyageMap.hpp"

using namespace geode;
using namespace cocos2d;

namespace grand_adventure::ship {

void openFirstIsland(VoyageState voyage, SailingState sailing, IslandState islandState);

class ShipDeckLayer final : public CCLayer {
public:
    static ShipDeckLayer* create() {
        auto layer = new ShipDeckLayer();
        if (layer && layer->init()) {
            layer->autorelease();
            return layer;
        }
        CC_SAFE_DELETE(layer);
        return nullptr;
    }

    static ShipDeckLayer* create(
        VoyageState voyage,
        SailingState sailing,
        IslandState islandState
    ) {
        auto* layer = create();
        if (layer) {
            layer->m_voyage = voyage;
            layer->m_sailing = sailing;
            layer->m_islandState = islandState;
        }
        return layer;
    }

    bool init() override {
        if (!CCLayer::init()) return false;

        const auto size = CCDirector::sharedDirector()->getWinSize();
        m_size = size;
        m_bounds = {
            28.0f,
            132.0f,
            size.width - 28.0f,
            size.height - 76.0f,
        };
        m_player = {size.width * 0.32f, size.height * 0.50f};
        m_helm = {
            {size.width * 0.72f, size.height * 0.50f},
            46.0f,
            "Press INTERACT to inspect the helm",
            true,
        };

        this->addChild(CCLayerColor::create(ccColor4B{15, 35, 51, 255}), -10);
        this->buildOcean();
        this->buildDeck();
        this->buildControls();

        m_playerMarker = CCLayerColor::create(
            ccColor4B{255, 224, 104, 255}, 26.0f, 26.0f
        );
        if (!m_playerMarker) return false;
        this->addChild(m_playerMarker, 5);

        m_helmMarker = CCLayerColor::create(
            ccColor4B{173, 104, 54, 255}, 38.0f, 38.0f
        );
        if (!m_helmMarker) return false;
        this->addChild(m_helmMarker, 4);
        m_helmMarker->setPosition(
            m_helm.position.x - 19.0f,
            m_helm.position.y - 19.0f
        );

        m_status = CCLabelBMFont::create(
            "Explore the deck. Find the helm!",
            "bigFont.fnt"
        );
        if (m_status) {
            m_status->setScale(0.42f);
            m_status->setPosition(size.width * 0.5f, size.height - 38.0f);
            this->addChild(m_status, 10);
        }

        m_prompt = CCLabelBMFont::create("", "bigFont.fnt");
        if (m_prompt) {
            m_prompt->setScale(0.38f);
            m_prompt->setPosition(size.width * 0.5f, size.height - 64.0f);
            this->addChild(m_prompt, 10);
        }

        m_sailingReadout = CCLabelBMFont::create(
            "ANCHORED  |  HEADING 0 deg  |  SPEED 0.0",
            "bigFont.fnt"
        );
        if (m_sailingReadout) {
            m_sailingReadout->setScale(0.32f);
            m_sailingReadout->setPosition(
                size.width * 0.5f,
                size.height - 88.0f
            );
            this->addChild(m_sailingReadout, 10);
        }

        m_destinationReadout = CCLabelBMFont::create(
            "DESTINATION: EAST BLUE ISLAND  |  DIST 600",
            "bigFont.fnt"
        );
        if (m_destinationReadout) {
            m_destinationReadout->setScale(0.30f);
            m_destinationReadout->setPosition(
                size.width * 0.5f,
                size.height - 110.0f
            );
            this->addChild(m_destinationReadout, 10);
        }

        // Standard all-at-once dispatch provides the complete active touch set,
        // allowing movement and INTERACT to be held by separate fingers.
        this->setTouchMode(kCCTouchesAllAtOnce);
        this->setTouchPriority(-500);
        this->setTouchEnabled(true);
        this->scheduleUpdateWithPriority(0);
        this->refreshPlayer();
        return true;
    }

    void onExit() override {
        m_touchOwners.clear();
        m_input.joystickActive = false;
        m_input.interactPressed = false;
        CCLayer::onExit();
    }

    void ccTouchesBegan(CCSet* touches, CCEvent*) override {
        if (!touches) return;
        for (auto it = touches->begin(); it != touches->end(); ++it) {
            auto* touch = static_cast<CCTouch*>(*it);
            if (this->beginTouch(touch)) break;
        }
    }

    void ccTouchesMoved(CCSet* touches, CCEvent*) override {
        if (!touches) return;
        for (auto it = touches->begin(); it != touches->end(); ++it) {
            auto* touch = static_cast<CCTouch*>(*it);
            if (!m_touchOwners.ownsJoystick(touch)) continue;
            m_joystickPosition = touch->getLocation();
            this->refreshJoystick();
        }
    }

    void ccTouchesEnded(CCSet* touches, CCEvent*) override {
        this->releaseTouches(touches);
    }

    void ccTouchesCancelled(CCSet* touches, CCEvent*) override {
        this->releaseTouches(touches);
    }

    void update(float dt) override {
        auto deckInput = m_input;
        // While underway, the joystick belongs to the helm, not the walking
        // controller. Keep INTERACT available so the player can anchor again.
        if (m_sailing.underway) deckInput.joystickActive = false;
        const auto frame = updateDeckFrame(
            m_player,
            deckInput,
            190.0f,
            std::clamp(dt, 0.0f, 0.05f),
            m_bounds,
            m_helm
        );
        m_player = frame.playerPosition;
        this->refreshPlayer();

        if (frame.interaction.activated && !m_helmWasActivated) {
            m_helmWasActivated = true;
            if (m_voyage.destinationReached &&
                !m_sailing.underway && !m_voyage.docked) {
                m_voyage = dockAtDestination(m_voyage, m_sailing);
                if (m_status) {
                    m_status->setString("Ship docked at East Blue Island!");
                }
            } else {
                m_sailing = setUnderway(m_sailing, !m_sailing.underway);
                if (m_sailing.underway) m_voyage.docked = false;
                if (m_status) {
                    m_status->setString(
                        m_sailing.underway
                            ? "We're underway! Steer with the joystick."
                            : "Anchored. Explore the deck!"
                    );
                }
            }
        }
        if (!frame.interaction.activated) m_helmWasActivated = false;

        if (m_sailing.underway) {
            const auto controls = evaluateTouchInput(m_input);
            m_sailing = updateSailing(
                m_sailing,
                sailingInputFromJoystick(
                    controls.movement.x,
                    controls.movement.y
                ),
                std::clamp(dt, 0.0f, 0.05f)
            );
        }

        m_voyage = updateVoyage(
            m_voyage,
            m_sailing,
            m_destination,
            std::clamp(dt, 0.0f, 0.05f)
        );
        // Re-arm the arrival notification after sailing back outside the
        // destination radius, so a later approach is announced again.
        if (!m_voyage.destinationReached) m_destinationWasReached = false;
        if (m_voyage.destinationReached && !m_destinationWasReached) {
            m_destinationWasReached = true;
            if (m_status) {
                m_status->setString("Island spotted! Anchor at the helm.");
            }
        }

        if (m_prompt) {
            m_prompt->setString(
                frame.interaction.promptVisible
                    ? (m_sailing.underway
                        ? "HELM IN RANGE - TAP INTERACT TO ANCHOR"
                        : (m_voyage.destinationReached
                            ? "HELM IN RANGE - TAP INTERACT TO DOCK"
                            : "HELM IN RANGE - TAP INTERACT TO SAIL"))
                    : ""
            );
        }

        this->refreshOcean();

        if (m_destinationReadout) {
            char destinationText[96];
            std::snprintf(
                destinationText,
                sizeof(destinationText),
                "EAST BLUE ISLAND  |  DIST %.0f  |  BRG %.0f deg  |  %s",
                m_voyage.distanceToDestination,
                bearingToDestinationDegrees(m_voyage.shipPosition, m_destination.position),
                m_voyage.docked ? "DOCKED" :
                    (m_voyage.destinationReached ? "ARRIVAL RANGE" : "AT SEA")
            );
            m_destinationReadout->setString(destinationText);
        }

        if (m_sailingReadout) {
            char readout[96];
            std::snprintf(
                readout,
                sizeof(readout),
                "%s  |  HEADING %.0f deg  |  SPEED %.1f",
                m_sailing.underway ? "UNDERWAY" : "ANCHORED",
                m_sailing.headingDegrees,
                m_sailing.speed
            );
            m_sailingReadout->setString(readout);
        }
    }

private:
    struct Rect {
        float left;
        float bottom;
        float right;
        float top;
    };

    CCSize m_size{};
    Bounds m_bounds{};
    Vec2 m_player{};
    Interactable m_helm{};
    TouchInputSample m_input{};
    SailingState m_sailing{};
    VoyageState m_voyage{};
    IslandState m_islandState{};
    VoyageDestination m_destination{{0.0f, 600.0f}, 90.0f};
    TouchOwnership<CCTouch> m_touchOwners{};
    CCPoint m_joystickCenter{86.0f, 82.0f};
    CCPoint m_joystickPosition{86.0f, 82.0f};
    float m_joystickRadius = 58.0f;
    Rect m_interactRect{};
    Rect m_backRect{};
    Rect m_landRect{};
    CCLayerColor* m_playerMarker = nullptr;
    CCLayerColor* m_helmMarker = nullptr;
    CCLayerColor* m_joystickBase = nullptr;
    CCLayerColor* m_joystickThumb = nullptr;
    CCLabelBMFont* m_status = nullptr;
    CCLabelBMFont* m_prompt = nullptr;
    CCLabelBMFont* m_sailingReadout = nullptr;
    CCLabelBMFont* m_destinationReadout = nullptr;
    std::array<CCLayerColor*, 24> m_oceanWaves{};
    bool m_destinationWasReached = false;
    bool m_helmWasActivated = false;

    bool inside(CCPoint point, const Rect& rect) const {
        return point.x >= rect.left && point.x <= rect.right &&
            point.y >= rect.bottom && point.y <= rect.top;
    }

    bool beginTouch(CCTouch* touch) {
        if (!touch) return false;
        const auto point = touch->getLocation();

        if (this->inside(point, m_backRect)) {
            CCDirector::sharedDirector()->replaceScene(MenuLayer::scene(false));
            return true;
        }

        if (this->inside(point, m_landRect)) {
            if (m_voyage.docked && !m_sailing.underway) {
                openFirstIsland(m_voyage, m_sailing, m_islandState);
            } else if (m_status) {
                m_status->setString("Reach East Blue Island and dock first!");
            }
            return true;
        }

        if (this->inside(point, m_interactRect)) {
            if (m_touchOwners.claimInteract(touch)) {
                m_input.interactPressed = true;
            }
            return false;
        }

        const float dx = point.x - m_joystickCenter.x;
        const float dy = point.y - m_joystickCenter.y;
        if (dx * dx + dy * dy <= m_joystickRadius * m_joystickRadius * 2.25f &&
            m_touchOwners.claimJoystick(touch)) {
            m_joystickPosition = point;
            m_input.joystickActive = true;
            this->refreshJoystick();
        }
        return false;
    }

    void releaseTouch(CCTouch* touch) {
        const auto released = m_touchOwners.release(touch);
        if (released.joystick) {
            m_input.joystickActive = false;
            m_joystickPosition = m_joystickCenter;
            this->refreshJoystick();
        }
        if (released.interact) {
            m_input.interactPressed = false;
        }
    }

    void releaseTouches(CCSet* touches) {
        if (!touches) return;
        for (auto it = touches->begin(); it != touches->end(); ++it) {
            this->releaseTouch(static_cast<CCTouch*>(*it));
        }
    }

    void addPanel(ccColor4B color, float x, float y, float width, float height, int z) {
        auto panel = CCLayerColor::create(color, width, height);
        if (!panel) return;
        panel->setPosition(x, y);
        this->addChild(panel, z);
    }

    void buildOcean() {
        for (std::size_t i = 0; i < m_oceanWaves.size(); ++i) {
            auto* wave = CCLayerColor::create(
                ccColor4B{91, 176, 195, 185}, 30.0f, 3.0f
            );
            if (!wave) continue;
            m_oceanWaves[i] = wave;
            this->addChild(wave, -8);
        }
        this->refreshOcean();
    }

    void refreshOcean() {
        const float width = std::max(1.0f, m_size.width + 30.0f);
        const float offset = oceanWaveOffset(m_sailing.distanceTravelled);
        for (std::size_t i = 0; i < m_oceanWaves.size(); ++i) {
            auto* wave = m_oceanWaves[i];
            if (!wave) continue;

            const float unwrappedX =
                static_cast<float>(i) * 97.0f - offset;
            const float rawX = std::fmod(
                std::fmod(unwrappedX, width) + width,
                width
            );
            const std::size_t row = i % 6;
            const float inset = 24.0f + static_cast<float>(row % 3) * 22.0f;
            const float y = row < 3 ? inset : m_size.height - inset;
            wave->setPosition(rawX - 15.0f, y);
        }
    }

    void buildDeck() {
        const float width = m_size.width - 42.0f;
        const float height = m_size.height - 170.0f;
        addPanel(ccColor4B{119, 76, 48, 255}, 21.0f, 85.0f, width, height, -5);

        for (int row = 1; row < 9; ++row) {
            const float y = 85.0f + height * static_cast<float>(row) / 9.0f;
            addPanel(ccColor4B{75, 48, 34, 255}, 24.0f, y, width - 6.0f, 3.0f, -4);
        }

        addPanel(ccColor4B{46, 57, 62, 255}, 0.0f, 0.0f, m_size.width, 18.0f, 0);
        addPanel(ccColor4B{46, 57, 62, 255}, 0.0f, m_size.height - 18.0f, m_size.width, 18.0f, 0);
        addPanel(ccColor4B{46, 57, 62, 255}, 0.0f, 18.0f, 18.0f, m_size.height - 36.0f, 0);
        addPanel(ccColor4B{46, 57, 62, 255}, m_size.width - 18.0f, 18.0f, 18.0f, m_size.height - 36.0f, 0);

        auto title = CCLabelBMFont::create("GRAND ADVENTURE - SHIP DECK", "bigFont.fnt");
        if (title) {
            title->setScale(0.34f);
            title->setPosition(m_size.width * 0.5f, m_size.height - 12.0f);
            this->addChild(title, 8);
        }
    }

    void buildControls() {
        m_joystickBase = CCLayerColor::create(
            ccColor4B{35, 44, 51, 190}, 116.0f, 116.0f
        );
        m_joystickThumb = CCLayerColor::create(
            ccColor4B{207, 220, 226, 230}, 38.0f, 38.0f
        );
        if (m_joystickBase) {
            m_joystickBase->setPosition(
                m_joystickCenter.x - 58.0f,
                m_joystickCenter.y - 58.0f
            );
            this->addChild(m_joystickBase, 8);
        }
        if (m_joystickThumb) {
            this->addChild(m_joystickThumb, 9);
        }

        const float buttonWidth = 116.0f;
        const float buttonHeight = 62.0f;
        const float buttonX = m_size.width - buttonWidth - 24.0f;
        const float buttonY = 48.0f;
        m_interactRect = {
            buttonX, buttonY, buttonX + buttonWidth, buttonY + buttonHeight
        };
        addPanel(ccColor4B{43, 112, 91, 230}, buttonX, buttonY,
            buttonWidth, buttonHeight, 8);

        auto interactLabel = CCLabelBMFont::create("INTERACT", "bigFont.fnt");
        if (interactLabel) {
            interactLabel->setScale(0.42f);
            interactLabel->setPosition(
                buttonX + buttonWidth * 0.5f,
                buttonY + buttonHeight * 0.5f
            );
            this->addChild(interactLabel, 9);
        }

        m_landRect = {
            m_size.width - 142.0f, m_size.height - 132.0f,
            m_size.width - 24.0f, m_size.height - 82.0f
        };
        addPanel(ccColor4B{58, 128, 75, 235}, m_landRect.left, m_landRect.bottom,
            m_landRect.right - m_landRect.left, m_landRect.top - m_landRect.bottom, 8);
        auto landLabel = CCLabelBMFont::create("GO ASHORE", "bigFont.fnt");
        if (landLabel) {
            landLabel->setScale(0.34f);
            landLabel->setPosition(
                (m_landRect.left + m_landRect.right) * 0.5f,
                (m_landRect.bottom + m_landRect.top) * 0.5f
            );
            this->addChild(landLabel, 9);
        }

        m_backRect = {
            m_size.width - 96.0f, m_size.height - 64.0f,
            m_size.width - 18.0f, m_size.height - 18.0f
        };
        addPanel(ccColor4B{126, 51, 51, 230}, m_backRect.left, m_backRect.bottom,
            m_backRect.right - m_backRect.left, m_backRect.top - m_backRect.bottom, 8);

        auto backLabel = CCLabelBMFont::create("BACK", "bigFont.fnt");
        if (backLabel) {
            backLabel->setScale(0.38f);
            backLabel->setPosition(
                (m_backRect.left + m_backRect.right) * 0.5f,
                (m_backRect.bottom + m_backRect.top) * 0.5f
            );
            this->addChild(backLabel, 9);
        }
    }

    void refreshJoystick() {
        if (!m_joystickThumb) return;
        m_joystickThumb->setPosition(
            m_joystickPosition.x - 19.0f,
            m_joystickPosition.y - 19.0f
        );
        m_input.joystickCenter = {m_joystickCenter.x, m_joystickCenter.y};
        m_input.joystickTouch = {m_joystickPosition.x, m_joystickPosition.y};
        m_input.joystickRadius = m_joystickRadius;
        m_input.deadzone = 0.12f;
    }

    void refreshPlayer() {
        if (m_playerMarker) {
            m_playerMarker->setPosition(m_player.x - 13.0f, m_player.y - 13.0f);
        }
    }
};


class FirstIslandLayer final : public CCLayer {
public:
    static FirstIslandLayer* create(
        VoyageState voyage,
        SailingState sailing,
        IslandState islandState
    ) {
        auto* layer = new FirstIslandLayer();
        if (layer && layer->initWithState(voyage, sailing, islandState)) {
            layer->autorelease();
            return layer;
        }
        CC_SAFE_DELETE(layer);
        return nullptr;
    }

    bool initWithState(
        VoyageState voyage,
        SailingState sailing,
        IslandState islandState
    ) {
        if (!CCLayer::init()) return false;
        m_voyage = voyage;
        m_sailing = sailing;
        m_state = enterFirstIsland(voyage, sailing, islandState);
        if (!m_state.entered) return false;
        m_size = CCDirector::sharedDirector()->getWinSize();
        m_scaleX = m_size.width / 320.0f;
        m_scaleY = m_size.height / 320.0f;

        this->addChild(CCLayerColor::create(ccColor4B{79, 151, 92, 255}), -5);
        this->panel(ccColor4B{191, 164, 111, 255},
            m_size.width * 0.30f, 0.0f, m_size.width * 0.40f, m_size.height, -3);
        this->panel(ccColor4B{125, 95, 58, 255},
            m_size.width * 0.46f, m_size.height * 0.34f,
            m_size.width * 0.08f, m_size.height * 0.34f, -2);

        // Simple stylized palms and a sign make the landing visibly distinct
        // from the ship deck while keeping the scene lightweight for Android.
        for (int i = 0; i < 4; ++i) {
            const float x = m_size.width * (0.12f + 0.24f * i);
            this->panel(ccColor4B{105, 71, 42, 255}, x,
                m_size.height * 0.55f, 9.0f, 52.0f, 1);
            this->panel(ccColor4B{34, 111, 58, 255}, x - 19.0f,
                m_size.height * 0.55f + 35.0f, 48.0f, 25.0f, 2);
        }

        m_player = CCLayerColor::create(
            ccColor4B{255, 224, 104, 255}, 24.0f, 24.0f
        );
        if (!m_player) return false;
        this->addChild(m_player, 5);

        m_sign = CCLayerColor::create(
            ccColor4B{105, 61, 34, 255}, 26.0f, 42.0f
        );
        if (!m_sign) return false;
        m_sign->setPosition(kFirstIslandLandmark.position.x * m_scaleX - 13.0f,
            kFirstIslandLandmark.position.y * m_scaleY - 21.0f);
        this->addChild(m_sign, 3);

        m_npc = CCLayerColor::create(
            ccColor4B{66, 115, 173, 255}, 30.0f, 30.0f
        );
        if (m_npc) {
            m_npc->setPosition(
                kFirstIslandNpc.position.x * m_scaleX - 15.0f,
                kFirstIslandNpc.position.y * m_scaleY - 15.0f
            );
            this->addChild(m_npc, 4);
        }

        m_cache = CCLayerColor::create(
            ccColor4B{194, 151, 66, 255}, 28.0f, 22.0f
        );
        if (m_cache) {
            m_cache->setPosition(
                kFirstIslandSupplyCache.position.x * m_scaleX - 14.0f,
                kFirstIslandSupplyCache.position.y * m_scaleY - 11.0f
            );
            this->addChild(m_cache, 4);
        }

        m_shell = CCLayerColor::create(
            ccColor4B{225, 235, 229, 255}, 18.0f, 12.0f
        );
        if (m_shell) {
            m_shell->setPosition(
                kFirstIslandSeaShell.position.x * m_scaleX - 9.0f,
                kFirstIslandSeaShell.position.y * m_scaleY - 6.0f
            );
            this->addChild(m_shell, 4);
        }

        m_status = CCLabelBMFont::create(
            "EAST BLUE ISLAND - Explore the shore!", "bigFont.fnt"
        );
        if (m_status) {
            m_status->setScale(0.38f);
            m_status->setPosition(m_size.width * 0.5f, m_size.height - 34.0f);
            this->addChild(m_status, 10);
        }
        m_prompt = CCLabelBMFont::create(
            firstIslandInteractionPrompt(m_state), "bigFont.fnt"
        );
        if (m_prompt) {
            m_prompt->setScale(0.29f);
            m_prompt->setPosition(m_size.width * 0.5f, m_size.height - 62.0f);
            this->addChild(m_prompt, 10);
        }

        m_questReadout = CCLabelBMFont::create(
            firstIslandQuestObjective(m_state), "bigFont.fnt"
        );
        if (m_questReadout) {
            m_questReadout->setScale(0.29f);
            m_questReadout->setPosition(
                m_size.width * 0.5f, m_size.height - 88.0f
            );
            this->addChild(m_questReadout, 10);
        }

        const float bottom = 24.0f;
        m_interactRect = {m_size.width - 142.0f, bottom,
            m_size.width - 24.0f, bottom + 54.0f};
        m_returnRect = {24.0f, bottom, 142.0f, bottom + 54.0f};
        this->panel(ccColor4B{43, 112, 91, 235}, m_interactRect.left,
            m_interactRect.bottom, 118.0f, 54.0f, 8);
        this->panel(ccColor4B{126, 51, 51, 235}, m_returnRect.left,
            m_returnRect.bottom, 118.0f, 54.0f, 8);
        this->label("INTERACT", m_interactRect, 0.36f);
        this->label("TO SHIP", m_returnRect, 0.38f);

        this->setTouchMode(kCCTouchesAllAtOnce);
        this->setTouchPriority(-500);
        this->setTouchEnabled(true);
        this->scheduleUpdateWithPriority(0);
        this->refreshPlayer();
        return true;
    }

    void onExit() override {
        m_walkTouch = nullptr;
        m_walking = false;
        CCLayer::onExit();
    }

    void update(float dt) override {
        if (m_walking) {
            m_state = moveIslandPlayerTowardTarget(m_state, m_walkTarget,
                std::clamp(dt, 0.0f, 0.05f));
            this->refreshPlayer();
        }
        if (m_questReadout) {
            m_questReadout->setString(firstIslandQuestObjective(m_state));
        }
        if (m_prompt) {
            m_prompt->setString(firstIslandInteractionPrompt(m_state));
        }
        // Keep undiscovered objectives hidden until the player unlocks them.
        // Collected objects disappear so the world reflects quest progress.
        if (m_cache) {
            m_cache->setVisible(
                m_state.supplyQuestAccepted &&
                !m_state.supplyCacheFound &&
                !m_state.supplyQuestCompleted
            );
        }
        if (m_shell) {
            m_shell->setVisible(
                m_state.landmarkInspected && !m_state.seaShellCollected
            );
        }
    }

    void ccTouchesBegan(CCSet* touches, CCEvent*) override {
        if (!touches) return;
        for (auto it = touches->begin(); it != touches->end(); ++it) {
            auto* touch = static_cast<CCTouch*>(*it);
            if (!touch) continue;
            const auto p = touch->getLocation();
            if (this->inside(p, m_returnRect)) {
                this->returnToShipScene();
                return;
            }
            if (this->inside(p, m_interactRect)) {
                const auto beforeNpc = m_state;
                m_state = interactWithVillageNpc(m_state, true);
                if (m_status && m_state.villageNpcMet != beforeNpc.villageNpcMet) {
                    m_status->setString(
                        "Sailor: Please find my missing supply cache!"
                    );
                } else if (m_status &&
                    m_state.supplyQuestAccepted != beforeNpc.supplyQuestAccepted) {
                    m_status->setString(
                        "Quest accepted: Find the gold supply cache."
                    );
                } else if (m_status &&
                    m_state.supplyQuestCompleted != beforeNpc.supplyQuestCompleted) {
                    m_status->setString(
                        "Quest complete! You earned 50 berries."
                    );
                } else {
                    const auto beforeCache = m_state;
                    m_state = collectSupplyCache(m_state, true);
                    if (m_status && m_state.supplyCacheFound != beforeCache.supplyCacheFound) {
                        m_status->setString(
                            "Supply cache found! Return to the blue sailor."
                        );
                    } else {
                        const auto beforeSign = m_state;
                        m_state = inspectFirstIslandLandmark(m_state, true);
                        if (m_status && m_state.landmarkInspected !=
                            beforeSign.landmarkInspected) {
                            m_status->setString(
                                "Sign: The village is just beyond the palms!"
                            );
                        } else {
                            const auto beforeShell = m_state;
                            m_state = collectSeaShell(m_state, true);
                            if (m_status && m_state.seaShellCollected !=
                                beforeShell.seaShellCollected) {
                                m_status->setString(
                                    "Discovery: You found a pearly sea shell!"
                                );
                            } else if (m_status) {
                                m_status->setString(
                                    "Move closer to the sailor, cache, sign, or shell."
                                );
                            }
                        }
                    }
                }
                continue;
            }
            if (!m_walkTouch) {
                m_walkTouch = touch;
                this->updateWalkDirection(touch);
            }
        }
    }

    void ccTouchesMoved(CCSet* touches, CCEvent*) override {
        if (!touches || !m_walkTouch) return;
        for (auto it = touches->begin(); it != touches->end(); ++it) {
            auto* touch = static_cast<CCTouch*>(*it);
            if (touch == m_walkTouch) {
                this->updateWalkDirection(touch);
                break;
            }
        }
    }

    void ccTouchesEnded(CCSet* touches, CCEvent*) override {
        this->releaseWalkTouch(touches);
    }

    void ccTouchesCancelled(CCSet* touches, CCEvent*) override {
        this->releaseWalkTouch(touches);
    }

private:
    struct Rect {
        float left;
        float bottom;
        float right;
        float top;
    };
    VoyageState m_voyage{};
    SailingState m_sailing{};
    IslandState m_state{};
    CCSize m_size{};
    float m_scaleX = 1.0f;
    float m_scaleY = 1.0f;
    Vec2 m_walkTarget{};
    CCTouch* m_walkTouch = nullptr;
    bool m_walking = false;
    CCLayerColor* m_player = nullptr;
    CCLayerColor* m_sign = nullptr;
    CCLayerColor* m_npc = nullptr;
    CCLayerColor* m_cache = nullptr;
    CCLayerColor* m_shell = nullptr;
    CCLabelBMFont* m_status = nullptr;
    CCLabelBMFont* m_prompt = nullptr;
    CCLabelBMFont* m_questReadout = nullptr;
    Rect m_interactRect{};
    Rect m_returnRect{};

    void panel(ccColor4B color, float x, float y, float w, float h, int z) {
        auto* node = CCLayerColor::create(color, w, h);
        if (!node) return;
        node->setPosition(x, y);
        this->addChild(node, z);
    }
    void label(const char* value, const Rect& rect, float scale) {
        auto* node = CCLabelBMFont::create(value, "bigFont.fnt");
        if (!node) return;
        node->setScale(scale);
        node->setPosition((rect.left + rect.right) * 0.5f,
            (rect.bottom + rect.top) * 0.5f);
        this->addChild(node, 9);
    }
    bool inside(CCPoint p, const Rect& r) const {
        return p.x >= r.left && p.x <= r.right &&
            p.y >= r.bottom && p.y <= r.top;
    }
    void updateWalkDirection(CCTouch* touch) {
        if (!touch) return;
        const auto point = touch->getLocation();
        m_walkTarget = kFirstIslandBounds.clamp({
            point.x / m_scaleX,
            point.y / m_scaleY
        });
        m_walking = std::hypot(
            m_walkTarget.x - m_state.playerPosition.x,
            m_walkTarget.y - m_state.playerPosition.y
        ) > 0.001f;
    }
    void releaseWalkTouch(CCSet* touches) {
        if (!touches || !m_walkTouch) return;
        for (auto it = touches->begin(); it != touches->end(); ++it) {
            if (*it == m_walkTouch) {
                m_walkTouch = nullptr;
                m_walking = false;
                break;
            }
        }
    }
    void refreshPlayer() {
        if (!m_player) return;
        m_player->setPosition(m_state.playerPosition.x * m_scaleX - 12.0f,
            m_state.playerPosition.y * m_scaleY - 12.0f);
    }
    void returnToShipScene() {
        // Build the destination first. If scene/layer allocation fails, leave
        // the current island state untouched so the player can keep playing.
        auto returningState = returnToShip(m_state);
        auto* scene = CCScene::create();
        if (!scene) {
            FLAlertLayer::create(
                "Grand Adventure",
                "The ship could not be opened. Your island progress is unchanged.",
                "OK"
            )->show();
            return;
        }

        auto* deck = ShipDeckLayer::create(
            m_voyage, m_sailing, returningState
        );
        if (!deck) {
            FLAlertLayer::create(
                "Grand Adventure",
                "The ship could not be opened. Your island progress is unchanged.",
                "OK"
            )->show();
            return;
        }

        scene->addChild(deck);
        CCDirector::sharedDirector()->replaceScene(scene);
    }
};

void openFirstIsland(
    VoyageState voyage,
    SailingState sailing,
    IslandState islandState
) {
    auto* scene = CCScene::create();
    auto* island = FirstIslandLayer::create(voyage, sailing, islandState);
    if (!scene || !island) {
        FLAlertLayer::create("Grand Adventure",
            "The island could not be opened. Your voyage is unchanged.", "OK")->show();
        return;
    }
    scene->addChild(island);
    CCDirector::sharedDirector()->replaceScene(scene);
}

} // namespace grand_adventure::ship

class $modify(GrandAdventureMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto button = Button::createWithLabel(
            "GRAND ADVENTURE",
            "bigFont.fnt",
            [](Button*) {
                auto scene = CCScene::create();
                auto deck = grand_adventure::ship::ShipDeckLayer::create();
                if (!scene || !deck) {
                    FLAlertLayer::create(
                        "Grand Adventure",
                        "The ship deck could not be opened.",
                        "OK"
                    )->show();
                    return;
                }
                scene->addChild(deck);
                CCDirector::sharedDirector()->replaceScene(scene);
            }
        );
        if (!button) return true;

        const auto size = CCDirector::sharedDirector()->getWinSize();
        button->setPosition(size.width * 0.5f, size.height * 0.12f);
        button->setScale(0.75f);
        this->addChild(button, 100);
        return true;
    }
};
