#include "../src/ship/SailingModel.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>

using namespace grand_adventure::ship;

namespace {
void expect(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\\n';
        std::exit(1);
    }
}
bool near(float a, float b, float epsilon = 0.001f) {
    return std::fabs(a - b) <= epsilon;
}
}

int main() {
    SailingState docked{};
    auto idle = updateSailing(docked, {1.0f, 1.0f}, 0.05f);
    expect(!idle.underway && near(idle.speed, 0.0f),
        "docked ship ignores sailing controls");

    auto sailing = setUnderway(docked, true);
    sailing = updateSailing(sailing, {1.0f, 0.0f}, 0.05f);
    expect(sailing.underway && near(sailing.speed, 1.5f),
        "throttle accelerates at the configured rate");

    sailing.speed = kMaxSailingSpeed - 0.5f;
    sailing = updateSailing(sailing, {1.0f, 0.0f}, 0.05f);
    expect(near(sailing.speed, kMaxSailingSpeed),
        "speed is capped at the maximum");

    sailing.headingDegrees = 359.0f;
    sailing = updateSailing(sailing, {0.0f, 1.0f}, 0.05f);
    expect(near(sailing.headingDegrees, 3.5f),
        "heading wraps cleanly through north");

    sailing.headingDegrees = -721.0f;
    sailing = updateSailing(sailing, {0.0f, 0.0f}, 0.05f);
    expect(near(sailing.headingDegrees, 359.0f),
        "negative multi-revolution headings normalize into range");

    sailing.speed = 10.0f;
    const auto stopped = setUnderway(sailing, false);
    expect(!stopped.underway && near(stopped.speed, 0.0f),
        "stopping sailing returns to docked speed");

    auto moving = setUnderway(SailingState{}, true);
    moving = updateSailing(moving, {1.0f, 0.0f}, 1.0f);
    expect(near(moving.speed, 1.5f),
        "large frame delta is capped to prevent jumps");

    const auto before = moving;
    moving = updateSailing(moving, {NAN, 0.0f}, 0.05f);
    expect(near(moving.speed, before.speed) &&
        near(moving.distanceTravelled, before.distanceTravelled),
        "non-finite controls are ignored safely");

    moving = updateSailing(moving, {-1.0f, -1.0f}, 0.05f);
    expect(moving.speed >= 0.0f && moving.speed <= kMaxSailingSpeed,
        "reverse throttle cannot create negative speed");

    std::cout << "Sailing model tests: PASS (9 scenarios)\\n";
}
