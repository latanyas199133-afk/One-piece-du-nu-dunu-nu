#include "../src/ship/IslandModel.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

using namespace grand_adventure::ship;

namespace {
void expect(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}
bool near(float a, float b, float epsilon = 0.001f) {
    return std::fabs(a - b) <= epsilon;
}
}

int main() {
    const VoyageState dockedVoyage{{0.0f, 600.0f}, 0.0f, true, true};
    const SailingState anchored{false, 0.0f, 0.0f, 0.0f};

    IslandState questText{};
    expect(std::string(firstIslandQuestObjective(questText)) ==
        "QUEST: Talk to the village sailor.",
        "quest tracker starts with the village sailor objective");
    questText.villageNpcMet = true;
    expect(std::string(firstIslandQuestObjective(questText)) ==
        "QUEST: Ask the sailor about the missing supplies.",
        "quest tracker updates after meeting the sailor");
    questText.supplyQuestAccepted = true;
    expect(std::string(firstIslandQuestObjective(questText)) ==
        "QUEST: Find the gold supply cache.",
        "quest tracker points to the cache after quest acceptance");
    questText.supplyCacheFound = true;
    expect(std::string(firstIslandQuestObjective(questText)) ==
        "QUEST: Return the gold cache to the sailor.",
        "quest tracker points back to the sailor after finding the cache");
    questText.supplyQuestCompleted = true;
    expect(std::string(firstIslandQuestObjective(questText)) ==
        "QUEST COMPLETE: +50 BERRIES!",
        "quest tracker displays the completed reward");

    auto island = enterFirstIsland(dockedVoyage, anchored);
    auto promptState = island;
    expect(std::string(firstIslandInteractionPrompt(promptState)) ==
        "HOLD TO WALK | INTERACT NEAR MARKERS",
        "island shows general movement guidance when no marker is in range");
    promptState.playerPosition = kFirstIslandNpc.position;
    expect(std::string(firstIslandInteractionPrompt(promptState)) ==
        "TAP INTERACT: TALK TO THE SAILOR",
        "nearby sailor prompt tells the player to talk");
    promptState.villageNpcMet = true;
    expect(std::string(firstIslandInteractionPrompt(promptState)) ==
        "TAP INTERACT: ACCEPT THE SAILOR'S QUEST",
        "sailor prompt changes to quest acceptance after introduction");
    promptState.supplyQuestAccepted = true;
    promptState.playerPosition = kFirstIslandSupplyCache.position;
    expect(std::string(firstIslandInteractionPrompt(promptState)) ==
        "TAP INTERACT: OPEN THE SUPPLY CACHE",
        "accepted quest shows a contextual cache interaction prompt");
    promptState.supplyCacheFound = true;
    promptState.playerPosition = kFirstIslandNpc.position;
    expect(std::string(firstIslandInteractionPrompt(promptState)) ==
        "TAP INTERACT: RETURN THE CACHE TO THE SAILOR",
        "found cache changes the sailor prompt to the return objective");
    promptState.landmarkInspected = false;
    promptState.supplyQuestCompleted = true;
    promptState.playerPosition = kFirstIslandLandmark.position;
    expect(std::string(firstIslandInteractionPrompt(promptState)) ==
        "TAP INTERACT: READ THE ISLAND SIGN",
        "uninspected landmark shows a contextual sign prompt");
    promptState.landmarkInspected = true;
    promptState.playerPosition = kFirstIslandSeaShell.position;
    expect(std::string(firstIslandInteractionPrompt(promptState)) ==
        "TAP INTERACT: COLLECT THE SEA SHELL",
        "uncollected shell shows a contextual discovery prompt");
    expect(island.entered && near(promptState.playerPosition.x, 160.0f) &&
        near(promptState.playerPosition.y, 110.0f),
        "docked ship can enter the first island at its spawn point");

    auto blocked = enterFirstIsland(
        VoyageState{{0.0f, 0.0f}, 600.0f, false, false}, anchored
    );
    expect(!blocked.entered, "island entry is blocked before docking");

    blocked = enterFirstIsland(
        dockedVoyage, SailingState{true, 0.0f, 1.0f, 0.0f}
    );
    expect(!blocked.entered, "island entry is blocked while underway");

    island = updateIslandPlayer(island, {1.0f, 0.0f}, 0.1f);
    expect(near(island.playerPosition.x, 175.0f),
        "island player movement uses deterministic frame speed");

    auto targetMove = island;
    targetMove = moveIslandPlayerTowardTarget(targetMove, {190.0f, 110.0f}, 0.05f);
    expect(near(targetMove.playerPosition.x, 182.5f),
        "touch-target movement advances from the current position toward a fixed destination");
    targetMove = moveIslandPlayerTowardTarget(targetMove, {190.0f, 110.0f}, 1.0f);
    expect(near(targetMove.playerPosition.x, 190.0f),
        "touch-target movement stops exactly at the destination without overshooting");
    targetMove = moveIslandPlayerTowardTarget(targetMove, {190.0f, 110.0f}, 0.05f);
    expect(near(targetMove.playerPosition.x, 190.0f),
        "holding at the destination does not cause player drift");
    targetMove = moveIslandPlayerTowardTarget(targetMove,
        {std::numeric_limits<float>::quiet_NaN(), 110.0f}, 0.05f);
    expect(near(targetMove.playerPosition.x, 190.0f),
        "invalid touch destinations fail closed without moving the player");


    island = updateIslandPlayer(island, {1.0f, 0.0f}, 10.0f);
    expect(near(island.playerPosition.x, kFirstIslandBounds.right),
        "island movement is clamped to walkable bounds");

    island.playerPosition = kFirstIslandLandmark.position;
    island = inspectFirstIslandLandmark(island, false);
    expect(!island.landmarkInspected,
        "landmark does not activate without interaction input");

    island = inspectFirstIslandLandmark(island, true);
    expect(island.landmarkInspected,
        "nearby landmark records its interaction in memory");

    auto outsideRange = island;
    outsideRange.playerPosition = {36.0f, 52.0f};
    outsideRange.landmarkInspected = false;
    outsideRange = inspectFirstIslandLandmark(outsideRange, true);
    expect(!outsideRange.landmarkInspected,
        "landmark cannot activate from outside interaction range");


    island.playerPosition = kFirstIslandSeaShell.position;
    auto shellBeforeSign = island;
    shellBeforeSign.landmarkInspected = false;
    shellBeforeSign.seaShellCollected = false;
    shellBeforeSign = collectSeaShell(shellBeforeSign, true);
    expect(!shellBeforeSign.seaShellCollected,
        "sea shell discovery is gated until the island sign is inspected");

    island.landmarkInspected = true;
    island.seaShellCollected = false;
    auto shellOutOfRange = island;
    shellOutOfRange.playerPosition = {36.0f, 52.0f};
    shellOutOfRange = collectSeaShell(shellOutOfRange, true);
    expect(!shellOutOfRange.seaShellCollected,
        "sea shell cannot be collected from outside its interaction range");

    island.playerPosition = kFirstIslandSeaShell.position;
    island = collectSeaShell(island, true);
    expect(island.seaShellCollected,
        "inspecting the sign unlocks a nearby one-time sea shell discovery");
    island = collectSeaShell(island, true);
    expect(island.seaShellCollected,
        "sea shell discovery remains collected after repeat interaction");

    island.playerPosition = kFirstIslandNpc.position;
    island = interactWithVillageNpc(island, true);
    expect(island.villageNpcMet && !island.supplyQuestAccepted,
        "first NPC interaction introduces the village sailor");

    island = interactWithVillageNpc(island, true);
    expect(island.supplyQuestAccepted,
        "second NPC interaction accepts the supply-cache quest");

    island.playerPosition = {36.0f, 52.0f};
    island = collectSupplyCache(island, true);
    expect(!island.supplyCacheFound,
        "supply cache cannot be collected from outside its range");

    island.playerPosition = kFirstIslandSupplyCache.position;
    auto unaccepted = island;
    unaccepted.supplyQuestAccepted = false;
    unaccepted = collectSupplyCache(unaccepted, true);
    expect(!unaccepted.supplyCacheFound,
        "supply cache remains unavailable before quest acceptance");

    island = collectSupplyCache(island, true);
    expect(island.supplyCacheFound && !island.supplyQuestCompleted,
        "accepted quest allows cache collection but not instant completion");

    island.playerPosition = kFirstIslandNpc.position;
    island = interactWithVillageNpc(island, true);
    expect(island.supplyQuestCompleted && island.berries == 50,
        "returning to the NPC completes the quest and grants 50 berries");

    island = interactWithVillageNpc(island, true);
    expect(island.berries == 50,
        "repeated NPC interaction cannot duplicate the quest reward");

    island = returnToShip(island);
    expect(!island.entered && island.landmarkInspected &&
        island.supplyQuestCompleted,
        "return path exits island while preserving in-memory visit and quest state");

    const auto reentered = enterFirstIsland(dockedVoyage, anchored, island);
    expect(reentered.entered && reentered.landmarkInspected &&
        reentered.villageNpcMet && reentered.supplyQuestAccepted &&
        reentered.supplyCacheFound && reentered.supplyQuestCompleted &&
        reentered.seaShellCollected && reentered.berries == 50,
        "re-entering the island preserves quest, discovery, and berry progress");
    expect(near(reentered.playerPosition.x, 160.0f) &&
        near(reentered.playerPosition.y, 110.0f),
        "re-entering the island resets only the player spawn position");

    std::cout << "Island model tests: PASS (34 scenarios)\n";
}
