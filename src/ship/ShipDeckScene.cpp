#include <Geode/Geode.hpp>
#include <Geode/ui/Button.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>

#include "DeckFrame.hpp"
#include "SailingModel.hpp"
#include "TouchOwnership.hpp"
#include "VoyageMap.hpp"

using namespace geode;
using namespace cocos2d;

namespace grand_adventure::ship {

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
                "EAST BLUE ISLAND  |  DIST %.0f  |  %s",
                m_voyage.distanceToDestination,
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
    VoyageDestination m_destination{{0.0f, 600.0f}, 90.0f};
    TouchOwnership<CCTouch> m_touchOwners{};
    CCPoint m_joystickCenter{86.0f, 82.0f};
    CCPoint m_joystickPosition{86.0f, 82.0f};
    float m_joystickRadius = 58.0f;
    Rect m_interactRect{};
    Rect m_backRect{};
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
