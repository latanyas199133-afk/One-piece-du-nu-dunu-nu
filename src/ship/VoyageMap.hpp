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

// Absolute route bearing using the same convention as ship heading:
// 0 degrees is north, 90 east, 180 south, and 270 west.
[[nodiscard]] inline float bearingToDestinationDegrees(
    WorldPoint from,
    WorldPoint destination
) noexcept {
    if (!std::isfinite(from.x) || !std::isfinite(from.y) ||
        !std::isfinite(destination.x) || !std::isfinite(destination.y)) {
        return std::numeric_limits<float>::infinity();
    }
    const float dx = destination.x - from.x;
    const float dy = destination.y - from.y;
    if (dx == 0.0f && dy == 0.0f) return 0.0f;
    constexpr float radiansToDegrees = 57.29577951308232f;
    const float degrees = std::atan2(dx, dy) * radiansToDegrees;
    return std::fmod(std::fmod(degrees, 360.0f) + 360.0f, 360.0f);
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
