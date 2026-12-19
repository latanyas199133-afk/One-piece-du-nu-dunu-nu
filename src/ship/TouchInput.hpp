#pragma once

#include "DeckModel.hpp"

#include <algorithm>
#include <cmath>

namespace grand_adventure::ship {

struct TouchInputSample {
    Vec2 joystickCenter{};
    Vec2 joystickTouch{};
    float joystickRadius = 1.0f;
    float deadzone = 0.12f;
    bool joystickActive = false;
    bool interactPressed = false;
};

struct TouchInputState {
    Vec2 movement{};
    bool interactPressed = false;
};

// Converts a virtual on-screen joystick into a bounded, analog movement vector.
// The UI layer owns touch tracking; this pure model keeps input math testable.
[[nodiscard]] inline TouchInputState evaluateTouchInput(
    const TouchInputSample& sample
) noexcept {
    TouchInputState state{.interactPressed = sample.interactPressed};
    if (!sample.joystickActive ||
        !std::isfinite(sample.joystickCenter.x) ||
        !std::isfinite(sample.joystickCenter.y) ||
        !std::isfinite(sample.joystickTouch.x) ||
        !std::isfinite(sample.joystickTouch.y) ||
        !std::isfinite(sample.joystickRadius) ||
        !std::isfinite(sample.deadzone) ||
        sample.joystickRadius <= 0.0f ||
        sample.deadzone < 0.0f || sample.deadzone >= 1.0f) {
        return state;
    }

    const float dx = (sample.joystickTouch.x - sample.joystickCenter.x) /
        sample.joystickRadius;
    const float dy = (sample.joystickTouch.y - sample.joystickCenter.y) /
        sample.joystickRadius;
    const float magnitude = std::hypot(dx, dy);
    if (!std::isfinite(magnitude) || magnitude <= sample.deadzone) return state;

    const float clampedMagnitude = std::min(magnitude, 1.0f);
    const float remappedMagnitude =
        (clampedMagnitude - sample.deadzone) / (1.0f - sample.deadzone);
    const float scale = remappedMagnitude / magnitude;
    state.movement = {dx * scale, dy * scale};
    return state;
}

} // namespace grand_adventure::ship
