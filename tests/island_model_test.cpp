#include "../src/ship/IslandModel.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>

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

    auto island = enterFirstIsland(dockedVoyage, anchored);
    expect(island.entered && near(island.playerPosition.x, 160.0f) &&
        near(island.playerPosition.y, 110.0f),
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

    island = updateIslandPlayer(island, {1.0f, 0.0f}, 10.0f);
    expect(near(island.playerPosition.x, kFirstIslandBounds.right),
        "island movement is clamped to walkable bounds");

    island.playerPosition = {160.0f, 184.0f};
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

    island = returnToShip(island);
    expect(!island.entered && island.landmarkInspected,
        "return path exits island while preserving current in-memory visit state");

    std::cout << "Island model tests: PASS (8 scenarios)\n";
}
