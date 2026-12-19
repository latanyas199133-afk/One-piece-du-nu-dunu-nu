#pragma once

#include <algorithm>
#include <cmath>

namespace grand_adventure::ship {

struct SailingState {
    bool underway = false;
    float headingDegrees = 0.0f;
    float speed = 0.0f;
    float distanceTravelled = 0.0f;
};

struct SailingInput {
    float throttle = 0.0f; // -1..1
    float steering = 0.0f; // -1..1
};

inline constexpr float kMaxSailingSpeed = 120.0f;
inline constexpr float kSailingAcceleration = 30.0f;
inline constexpr float kSailingTurnRate = 90.0f;
inline constexpr float kOceanWaveSpacing = 42.0f;
inline constexpr float kOceanWaveDriftPerDistance = 0.65f;

// Deterministic visual drift for water streaks outside the deck rails.
// It is derived from in-memory voyage distance and never owns world/save state.
[[nodiscard]] inline float oceanWaveOffset(float distanceTravelled) noexcept {
    if (!std::isfinite(distanceTravelled) || distanceTravelled < 0.0f) return 0.0f;
    const float offset = std::fmod(
        distanceTravelled * kOceanWaveDriftPerDistance,
        kOceanWaveSpacing
    );
    return std::isfinite(offset) ? offset : 0.0f;
}

// The deck joystick becomes a helm when sailing: horizontal input steers,
// vertical input controls throttle. Invalid values become neutral input.
[[nodiscard]] inline SailingInput sailingInputFromJoystick(
    float horizontal,
    float vertical
) noexcept {
    if (!std::isfinite(horizontal) || !std::isfinite(vertical)) return {};
    return {
        std::clamp(vertical, -1.0f, 1.0f),
        std::clamp(horizontal, -1.0f, 1.0f)
    };
}

// Starting/stopping sailing changes only this in-memory model. It performs no
// file I/O and deliberately has no dependency on Geometry Dash save systems.
[[nodiscard]] inline SailingState setUnderway(
    SailingState state,
    bool underway
) noexcept {
    state.underway = underway;
    if (!underway) state.speed = 0.0f;
    return state;
}

// Deterministic sailing update suitable for simulation and unit tests.
// Invalid input or state is ignored safely; delta time is capped to avoid
// large frame stalls causing sudden jumps.
[[nodiscard]] inline SailingState updateSailing(
    SailingState state,
    SailingInput input,
    float deltaSeconds
) noexcept {
    if (!state.underway) {
        state.speed = 0.0f;
        return state;
    }

    if (!std::isfinite(state.headingDegrees) ||
        !std::isfinite(state.speed) ||
        !std::isfinite(state.distanceTravelled) ||
        !std::isfinite(input.throttle) ||
        !std::isfinite(input.steering) ||
        !std::isfinite(deltaSeconds) ||
        deltaSeconds <= 0.0f) {
        return state;
    }

    const float dt = std::min(deltaSeconds, 0.05f);
    const float throttle = std::clamp(input.throttle, -1.0f, 1.0f);
    const float steering = std::clamp(input.steering, -1.0f, 1.0f);

    state.speed = std::clamp(
        state.speed + throttle * kSailingAcceleration * dt,
        0.0f,
        kMaxSailingSpeed
    );
    const float rawHeading =
        state.headingDegrees + steering * kSailingTurnRate * dt;
    state.headingDegrees = std::fmod(
        std::fmod(rawHeading, 360.0f) + 360.0f,
        360.0f
    );
    state.distanceTravelled += state.speed * dt;
    return state;
}

} // namespace grand_adventure::ship
