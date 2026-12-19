#include "../src/ship/TouchInput.hpp"

#include <cassert>
#include <cmath>
#include <limits>

using grand_adventure::ship::TouchInputSample;
using grand_adventure::ship::evaluateTouchInput;

int main() {
    // Inactive joystick produces no movement while preserving the interact press.
    auto state = evaluateTouchInput({.interactPressed = true});
    assert(state.movement.x == 0.0f && state.movement.y == 0.0f);
    assert(state.interactPressed);

    // A touch inside the deadzone does not cause character drift.
    state = evaluateTouchInput({
        .joystickCenter = {100.0f, 100.0f},
        .joystickTouch = {104.0f, 100.0f},
        .joystickRadius = 50.0f,
        .deadzone = 0.12f,
        .joystickActive = true,
    });
    assert(state.movement.x == 0.0f && state.movement.y == 0.0f);

    // A half-radius touch yields analog movement between zero and full speed.
    state = evaluateTouchInput({
        .joystickCenter = {0.0f, 0.0f},
        .joystickTouch = {50.0f, 0.0f},
        .joystickRadius = 100.0f,
        .deadzone = 0.0f,
        .joystickActive = true,
    });
    assert(std::fabs(state.movement.x - 0.5f) < 0.001f);
    assert(state.movement.y == 0.0f);

    // Diagonal touches are clamped to the unit circle, not a faster square.
    state = evaluateTouchInput({
        .joystickCenter = {0.0f, 0.0f},
        .joystickTouch = {100.0f, 100.0f},
        .joystickRadius = 100.0f,
        .deadzone = 0.0f,
        .joystickActive = true,
    });
    assert(std::fabs(std::hypot(state.movement.x, state.movement.y) - 1.0f) < 0.001f);

    // Invalid radius, deadzone, and coordinates fail closed.
    auto invalid = TouchInputSample{
        .joystickCenter = {0.0f, 0.0f},
        .joystickTouch = {10.0f, 0.0f},
        .joystickRadius = 0.0f,
        .joystickActive = true,
    };
    assert(evaluateTouchInput(invalid).movement.x == 0.0f);
    invalid.joystickRadius = 100.0f;
    invalid.deadzone = 1.0f;
    assert(evaluateTouchInput(invalid).movement.x == 0.0f);
    invalid.deadzone = 0.1f;
    invalid.joystickTouch.x = std::numeric_limits<float>::quiet_NaN();
    assert(evaluateTouchInput(invalid).movement.x == 0.0f);

    return 0;
}
