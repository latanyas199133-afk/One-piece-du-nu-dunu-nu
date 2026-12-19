#include "../src/ship/SailingModel.hpp"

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
    expect(near(oceanWaveOffset(0.0f), 0.0f),
        "ocean waves begin at a stable offset");
    expect(near(oceanWaveOffset(42.0f / kOceanWaveDriftPerDistance), 0.0f),
        "ocean wave drift wraps at its spacing");
    expect(near(oceanWaveOffset(-1.0f), 0.0f) &&
        near(oceanWaveOffset(NAN), 0.0f),
        "invalid voyage distance produces a safe neutral wave offset");

    const auto helmInput = sailingInputFromJoystick(0.7f, 0.4f);
    expect(near(helmInput.steering, 0.7f) && near(helmInput.throttle, 0.4f),
        "helm maps horizontal joystick to steering and vertical to throttle");
    const auto clampedHelm = sailingInputFromJoystick(4.0f, -3.0f);
    expect(near(clampedHelm.steering, 1.0f) && near(clampedHelm.throttle, -1.0f),
        "helm clamps joystick axes to valid control range");
    const auto invalidHelm = sailingInputFromJoystick(NAN, 0.5f);
    expect(near(invalidHelm.steering, 0.0f) && near(invalidHelm.throttle, 0.0f),
        "helm ignores non-finite joystick input");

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

    std::cout << "Sailing model tests: PASS (15 scenarios)\n";
}
