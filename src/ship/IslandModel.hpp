#pragma once

#include "DeckModel.hpp"
#include "Interaction.hpp"
#include "VoyageMap.hpp"

namespace grand_adventure::ship {

struct IslandState {
    Vec2 playerPosition{160.0f, 110.0f};
    bool entered = false;
    bool landmarkInspected = false;
};

inline constexpr Bounds kFirstIslandBounds{
    36.0f, 52.0f, 284.0f, 238.0f
};
inline constexpr Interactable kFirstIslandLandmark{
    {160.0f, 184.0f}, 42.0f,
    "A weathered sign points toward the village.", true
};

// The first island is an in-memory test area. Entry is permitted only after
// explicit docking; no save, filesystem, or Geometry Dash data is touched.
[[nodiscard]] inline IslandState enterFirstIsland(
    const VoyageState& voyage,
    const SailingState& sailing
) noexcept {
    if (!voyage.docked || sailing.underway) return {};
    return {
        .playerPosition = {160.0f, 110.0f},
        .entered = true,
        .landmarkInspected = false,
    };
}

[[nodiscard]] inline IslandState updateIslandPlayer(
    IslandState state,
    Vec2 direction,
    float deltaSeconds
) noexcept {
    if (!state.entered) return state;
    state.playerPosition = moveWithinBounds(
        state.playerPosition, direction, 150.0f,
        deltaSeconds, kFirstIslandBounds
    );
    return state;
}

[[nodiscard]] inline IslandState inspectFirstIslandLandmark(
    IslandState state,
    bool interactPressed
) noexcept {
    if (!state.entered) return state;
    const auto interaction = evaluateInteraction(
        state.playerPosition, kFirstIslandLandmark, interactPressed
    );
    if (interaction.activated) state.landmarkInspected = true;
    return state;
}

[[nodiscard]] inline IslandState returnToShip(IslandState state) noexcept {
    state.entered = false;
    return state;
}

} // namespace grand_adventure::ship
