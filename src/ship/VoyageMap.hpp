#pragma once

#include <algorithm>
#include <cmath>
#include <limits>

#include "SailingModel.hpp"

namespace grand_adventure::ship {

struct WorldPoint {
    float x = 0.0f;
    float y = 0.0f;
};

struct VoyageDestination {
    WorldPoint position{};
    float arrivalRadius = 90.0f;
};

struct VoyageState {
    WorldPoint shipPosition{};
    float distanceToDestination = 0.0f;
    bool destinationReached = false;
    bool docked = false;
};

inline constexpr float kVoyageWorldLimit = 1000.0f;

// Heading convention: 0 degrees is north, 90 is east, clockwise increases.
[[nodiscard]] inline float distanceBetween(
    WorldPoint a,
    WorldPoint b
) noexcept {
    if (!std::isfinite(a.x) || !std::isfinite(a.y) ||
        !std::isfinite(b.x) || !std::isfinite(b.y)) {
        return std::numeric_limits<float>::infinity();
    }
    return std::hypot(b.x - a.x, b.y - a.y);
}

[[nodiscard]] inline VoyageState updateVoyage(
    VoyageState state,
    const SailingState& sailing,
    const VoyageDestination& destination,
    float deltaSeconds
) noexcept {
    if (!std::isfinite(state.shipPosition.x) ||
        !std::isfinite(state.shipPosition.y) ||
        !std::isfinite(destination.position.x) ||
        !std::isfinite(destination.position.y) ||
        !std::isfinite(destination.arrivalRadius) ||
        destination.arrivalRadius <= 0.0f) {
        // Never preserve a stale arrival flag when the position or destination
        // is invalid: downstream docking must fail closed.
        state.distanceToDestination = std::numeric_limits<float>::infinity();
        state.destinationReached = false;
        return state;
    }

    state.shipPosition.x = std::clamp(
        state.shipPosition.x, -kVoyageWorldLimit, kVoyageWorldLimit
    );
    state.shipPosition.y = std::clamp(
        state.shipPosition.y, -kVoyageWorldLimit, kVoyageWorldLimit
    );

    if (sailing.underway &&
        std::isfinite(sailing.headingDegrees) &&
        std::isfinite(sailing.speed) &&
        sailing.speed >= 0.0f &&
        std::isfinite(deltaSeconds) && deltaSeconds > 0.0f) {
        const float radians = sailing.headingDegrees * 0.01745329251994329577f;
        const float travel = std::min(deltaSeconds, 0.05f) * sailing.speed;
        state.shipPosition.x = std::clamp(
            state.shipPosition.x + std::sin(radians) * travel,
            -kVoyageWorldLimit, kVoyageWorldLimit
        );
        state.shipPosition.y = std::clamp(
            state.shipPosition.y + std::cos(radians) * travel,
            -kVoyageWorldLimit, kVoyageWorldLimit
        );
    }

    state.distanceToDestination = distanceBetween(
        state.shipPosition, destination.position
    );
    state.destinationReached =
        state.distanceToDestination <= destination.arrivalRadius;
    return state;
}


// Docking is explicit and in-memory: the ship must be stopped and within
// the destination arrival radius. It never writes player or game data.
[[nodiscard]] inline VoyageState dockAtDestination(
    VoyageState state,
    const SailingState& sailing
) noexcept {
    if (!sailing.underway && state.destinationReached) {
        state.docked = true;
    }
    return state;
}

} // namespace grand_adventure::ship
