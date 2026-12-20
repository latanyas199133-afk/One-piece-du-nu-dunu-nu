#pragma once

#include "DeckModel.hpp"
#include "Interaction.hpp"
#include "VoyageMap.hpp"

namespace grand_adventure::ship {

struct IslandState {
    Vec2 playerPosition{160.0f, 110.0f};
    bool entered = false;
    bool landmarkInspected = false;
    bool villageNpcMet = false;
    bool supplyQuestAccepted = false;
    bool supplyCacheFound = false;
    bool supplyQuestCompleted = false;
    int berries = 0;
    bool seaShellCollected = false;
};

inline constexpr Bounds kFirstIslandBounds{
    36.0f, 52.0f, 284.0f, 238.0f
};
inline constexpr Interactable kFirstIslandLandmark{
    {160.0f, 184.0f}, 42.0f,
    "A weathered sign points toward the village.", true
};
inline constexpr Interactable kFirstIslandNpc{
    {236.0f, 154.0f}, 38.0f,
    "A village sailor needs help finding a supply cache.", true
};
inline constexpr Interactable kFirstIslandSupplyCache{
    {82.0f, 208.0f}, 34.0f,
    "A small supply cache is tucked beside the shore.", true
};
inline constexpr Interactable kFirstIslandSeaShell{
    {270.0f, 82.0f}, 30.0f,
    "A pearly sea shell rests in the sand.", true
};

// Island progress is intentionally in-memory only. No file or GD save access.
[[nodiscard]] inline IslandState enterFirstIsland(
    const VoyageState& voyage,
    const SailingState& sailing,
    IslandState previousState = {}
) noexcept {
    if (!voyage.docked || sailing.underway) return {};
    previousState.playerPosition = {160.0f, 110.0f};
    previousState.entered = true;
    return previousState;
}

[[nodiscard]] // Move toward a fixed touch destination, stopping exactly at the target
// instead of continuing forever in the direction of the initial touch.
[[nodiscard]] inline IslandState moveIslandPlayerTowardTarget(
    IslandState state,
    Vec2 target,
    float deltaSeconds
) noexcept {
    if (!state.entered || !std::isfinite(target.x) ||
        !std::isfinite(target.y) || !std::isfinite(deltaSeconds) ||
        deltaSeconds <= 0.0f) return state;

    target = kFirstIslandBounds.clamp(target);
    const float dx = target.x - state.playerPosition.x;
    const float dy = target.y - state.playerPosition.y;
    const float distance = std::hypot(dx, dy);
    if (!std::isfinite(distance) || distance <= 0.0001f) return state;

    constexpr float speed = 150.0f;
    const float step = std::min(distance, speed * std::min(deltaSeconds, 0.05f));
    state.playerPosition = moveWithinBounds(
        state.playerPosition, {dx / distance, dy / distance},
        speed, step / speed, kFirstIslandBounds
    );
    return state;
}

inline IslandState updateIslandPlayer(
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

[[nodiscard]] inline IslandState interactWithVillageNpc(
    IslandState state,
    bool interactPressed
) noexcept {
    if (!state.entered) return state;
    const auto interaction = evaluateInteraction(
        state.playerPosition, kFirstIslandNpc, interactPressed
    );
    if (!interaction.activated) return state;
    if (!state.villageNpcMet) state.villageNpcMet = true;
    else if (state.supplyCacheFound && !state.supplyQuestCompleted) {
        state.supplyQuestCompleted = true;
        state.berries += 50;
    } else if (!state.supplyQuestCompleted) {
        state.supplyQuestAccepted = true;
    }
    return state;
}

[[nodiscard]] inline const char* firstIslandQuestObjective(
    const IslandState& state
) noexcept {
    if (state.supplyQuestCompleted) {
        return "QUEST COMPLETE: +50 BERRIES!";
    }
    if (state.supplyCacheFound) {
        return "QUEST: Return the gold cache to the sailor.";
    }
    if (state.supplyQuestAccepted) {
        return "QUEST: Find the gold supply cache.";
    }
    if (state.villageNpcMet) {
        return "QUEST: Ask the sailor about the missing supplies.";
    }
    return "QUEST: Talk to the village sailor.";
}

[[nodiscard]] inline IslandState collectSupplyCache(
    IslandState state,
    bool interactPressed
) noexcept {
    if (!state.entered || !state.supplyQuestAccepted ||
        state.supplyQuestCompleted) return state;
    const auto interaction = evaluateInteraction(
        state.playerPosition, kFirstIslandSupplyCache, interactPressed
    );
    if (interaction.activated) state.supplyCacheFound = true;
    return state;
}

[[nodiscard]] inline IslandState collectSeaShell(
    IslandState state,
    bool interactPressed
) noexcept {
    if (!state.entered || !state.landmarkInspected ||
        state.seaShellCollected) return state;
    const auto interaction = evaluateInteraction(
        state.playerPosition, kFirstIslandSeaShell, interactPressed
    );
    if (interaction.activated) state.seaShellCollected = true;
    return state;
}

[[nodiscard]] [[nodiscard]] inline const char* firstIslandInteractionPrompt(
    const IslandState& state
) noexcept {
    if (isInInteractionRange(state.playerPosition, kFirstIslandNpc)) {
        if (state.supplyCacheFound && !state.supplyQuestCompleted) {
            return "TAP INTERACT: RETURN THE CACHE TO THE SAILOR";
        }
        if (!state.villageNpcMet) {
            return "TAP INTERACT: TALK TO THE SAILOR";
        }
        if (!state.supplyQuestAccepted && !state.supplyQuestCompleted) {
            return "TAP INTERACT: ACCEPT THE SAILOR'S QUEST";
        }
        return "TAP INTERACT: TALK TO THE SAILOR";
    }
    if (state.supplyQuestAccepted && !state.supplyCacheFound &&
        isInInteractionRange(state.playerPosition, kFirstIslandSupplyCache)) {
        return "TAP INTERACT: OPEN THE SUPPLY CACHE";
    }
    if (!state.landmarkInspected &&
        isInInteractionRange(state.playerPosition, kFirstIslandLandmark)) {
        return "TAP INTERACT: READ THE ISLAND SIGN";
    }
    if (state.landmarkInspected && !state.seaShellCollected &&
        isInInteractionRange(state.playerPosition, kFirstIslandSeaShell)) {
        return "TAP INTERACT: COLLECT THE SEA SHELL";
    }
    return "HOLD TO WALK | INTERACT NEAR MARKERS";
}

inline IslandState returnToShip(IslandState state) noexcept {
    state.entered = false;
    return state;
}

} // namespace grand_adventure::ship
