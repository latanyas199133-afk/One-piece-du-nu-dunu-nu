#include "../src/ship/DeckFrame.hpp"

#include <cassert>
#include <cmath>

using namespace grand_adventure::ship;

int main() {
    const Bounds deck{0.0f, 0.0f, 100.0f, 60.0f};
    const Interactable helm{{20.0f, 10.0f}, 2.0f, "Use the helm"};

    // A rightward joystick update moves the player by speed times elapsed time.
    auto frame = updateDeckFrame(
        {10.0f, 10.0f},
        {.joystickCenter = {0.0f, 0.0f}, .joystickTouch = {100.0f, 0.0f},
         .joystickRadius = 100.0f, .deadzone = 0.0f, .joystickActive = true},
        10.0f, 1.0f, deck, helm
    );
    assert(std::fabs(frame.playerPosition.x - 20.0f) < 0.001f);
    assert(frame.playerPosition.y == 10.0f);
    assert(frame.interaction.promptVisible && !frame.interaction.activated);

    // Interaction is evaluated after movement, so entering range this frame works.
    frame = updateDeckFrame(
        {10.0f, 10.0f},
        {.joystickCenter = {0.0f, 0.0f}, .joystickTouch = {100.0f, 0.0f},
         .joystickRadius = 100.0f, .deadzone = 0.0f, .joystickActive = true,
         .interactPressed = true},
        10.0f, 1.0f, deck, helm
    );
    assert(frame.interaction.promptVisible && frame.interaction.activated);

    // Movement cannot carry the player beyond the deck edge.
    frame = updateDeckFrame(
        {99.0f, 30.0f},
        {.joystickCenter = {0.0f, 0.0f}, .joystickTouch = {100.0f, 0.0f},
         .joystickRadius = 100.0f, .deadzone = 0.0f, .joystickActive = true},
        50.0f, 1.0f, deck, helm
    );
    assert(frame.playerPosition.x == 100.0f);
    assert(deck.contains(frame.playerPosition));

    // Releasing the joystick stops movement without changing the position.
    frame = updateDeckFrame({40.0f, 25.0f}, {}, 10.0f, 1.0f, deck, helm);
    assert(frame.playerPosition.x == 40.0f && frame.playerPosition.y == 25.0f);

    // A distant player cannot activate the helm even when interact is pressed.
    frame = updateDeckFrame(
        {80.0f, 40.0f}, {.interactPressed = true},
        10.0f, 1.0f, deck, helm
    );
    assert(!frame.interaction.promptVisible && !frame.interaction.activated);

    return 0;
}
