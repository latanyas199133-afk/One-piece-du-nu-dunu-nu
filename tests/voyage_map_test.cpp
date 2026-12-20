#include "../src/ship/VoyageMap.hpp"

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
    const VoyageDestination island{{0.0f, 100.0f}, 10.0f};
    expect(std::isinf(distanceBetween(
        WorldPoint{NAN, 0.0f}, WorldPoint{0.0f, 0.0f}
    )), "invalid coordinates produce an infinite distance, never false proximity");
    expect(std::isinf(distanceBetween(
        WorldPoint{0.0f, 0.0f}, WorldPoint{INFINITY, 0.0f}
    )), "infinite coordinates produce an infinite distance");
    VoyageState staleArrival{{NAN, 0.0f}, 0.0f, true, false};
    staleArrival = updateVoyage(staleArrival, SailingState{}, island, 0.05f);
    expect(!staleArrival.destinationReached &&
        std::isinf(staleArrival.distanceToDestination),
        "invalid ship coordinates clear stale destination arrival state");
    expect(!dockAtDestination(
        staleArrival, SailingState{false, 0.0f, 0.0f, 0.0f}
    ).docked, "invalid ship coordinates cannot be used to dock");

    VoyageState staleDestination{{0.0f, 100.0f}, 0.0f, true, false};
    staleDestination = updateVoyage(
        staleDestination, SailingState{},
        VoyageDestination{{NAN, 100.0f}, 10.0f}, 0.05f
    );
    expect(!staleDestination.destinationReached &&
        std::isinf(staleDestination.distanceToDestination),
        "invalid destination clears stale arrival state");

    expect(near(bearingToDestinationDegrees({0.0f, 0.0f}, {0.0f, 10.0f}), 0.0f),
        "route bearing points north at zero degrees");
    expect(near(bearingToDestinationDegrees({0.0f, 0.0f}, {10.0f, 0.0f}), 90.0f),
        "route bearing points east at ninety degrees");
    expect(near(bearingToDestinationDegrees({0.0f, 0.0f}, {0.0f, -10.0f}), 180.0f),
        "route bearing points south at one hundred eighty degrees");
    expect(near(bearingToDestinationDegrees({0.0f, 0.0f}, {-10.0f, 0.0f}), 270.0f),
        "route bearing points west at two hundred seventy degrees");
    expect(std::isinf(bearingToDestinationDegrees(
        {NAN, 0.0f}, {0.0f, 10.0f}
    )), "invalid route coordinates fail closed");

    VoyageState voyage{};

    auto updated = updateVoyage(voyage, SailingState{}, island, 0.05f);
    expect(near(updated.shipPosition.x, 0.0f) &&
        near(updated.shipPosition.y, 0.0f),
        "docked ship remains at its world position");
    expect(near(updated.distanceToDestination, 100.0f) &&
        !updated.destinationReached,
        "destination distance is calculated while docked");

    SailingState northbound{true, 0.0f, 20.0f, 0.0f};
    updated = updateVoyage(voyage, northbound, island, 0.05f);
    expect(near(updated.shipPosition.y, 1.0f) &&
        near(updated.shipPosition.x, 0.0f),
        "zero-degree heading moves north deterministically");

    SailingState eastbound{true, 90.0f, 20.0f, 0.0f};
    updated = updateVoyage(voyage, eastbound, island, 0.05f);
    expect(near(updated.shipPosition.x, 1.0f) &&
        near(updated.shipPosition.y, 0.0f),
        "ninety-degree heading moves east deterministically");

    updated = updateVoyage(
        VoyageState{{0.0f, 91.0f}, 0.0f, false},
        SailingState{}, island, 0.05f
    );
    expect(updated.destinationReached &&
        near(updated.distanceToDestination, 9.0f),
        "arrival is detected inside the destination radius");

    updated = updateVoyage(
        VoyageState{{0.0f, 0.0f}, 0.0f, false},
        SailingState{true, 0.0f, 100.0f, 0.0f},
        island, 1.0f
    );
    expect(near(updated.shipPosition.y, 5.0f),
        "voyage frame delta is capped to prevent large jumps");

    updated = updateVoyage(
        VoyageState{{2000.0f, -2000.0f}, 0.0f, false},
        SailingState{}, island, 0.05f
    );
    expect(near(updated.shipPosition.x, kVoyageWorldLimit) &&
        near(updated.shipPosition.y, -kVoyageWorldLimit),
        "world coordinates remain inside bounded navigation limits");

    updated = updateVoyage(
        VoyageState{}, SailingState{true, NAN, 20.0f, 0.0f},
        island, 0.05f
    );
    expect(near(updated.shipPosition.x, 0.0f) &&
        near(updated.shipPosition.y, 0.0f),
        "invalid heading cannot move the ship");

    updated = updateVoyage(
        VoyageState{}, SailingState{},
        VoyageDestination{{0.0f, 10.0f}, -1.0f}, 0.05f
    );
    expect(std::isinf(updated.distanceToDestination) &&
        !updated.destinationReached,
        "invalid destination radius fails closed");

    auto dockedVoyage = dockAtDestination(
        VoyageState{{0.0f, 95.0f}, 5.0f, true, false},
        SailingState{false, 0.0f, 0.0f, 0.0f}
    );
    expect(dockedVoyage.docked &&
        near(dockedVoyage.shipPosition.y, 95.0f),
        "anchored ship can dock without changing its world position");

    auto underwayVoyage = dockAtDestination(
        VoyageState{{0.0f, 95.0f}, 5.0f, true, false},
        SailingState{true, 0.0f, 10.0f, 0.0f}
    );
    expect(!underwayVoyage.docked,
        "ship cannot dock while still underway");

    auto distantVoyage = dockAtDestination(
        VoyageState{{0.0f, 0.0f}, 100.0f, false, false},
        SailingState{false, 0.0f, 0.0f, 0.0f}
    );
    expect(!distantVoyage.docked,
        "ship cannot dock outside the destination arrival radius");

    std::cout << "Voyage map tests: PASS (21 scenarios)\n";
}
