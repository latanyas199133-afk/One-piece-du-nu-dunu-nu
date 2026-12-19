#include "../src/ship/TouchOwnership.hpp"

#include <cassert>
#include <iostream>

using grand_adventure::ship::TouchOwnership;

struct FakeTouch {};

int main() {
    TouchOwnership<FakeTouch> owners;
    FakeTouch joystickTouch;
    FakeTouch interactTouch;
    FakeTouch extraTouch;

    // Both controls can be owned at once by different fingers.
    assert(owners.claimJoystick(&joystickTouch));
    assert(owners.claimInteract(&interactTouch));
    assert(owners.ownsJoystick(&joystickTouch));
    assert(!owners.ownsJoystick(&interactTouch));

    // A second finger cannot steal an already-owned control.
    assert(!owners.claimJoystick(&extraTouch));
    assert(!owners.claimInteract(&extraTouch));

    // Releasing interaction must not stop joystick movement.
    auto released = owners.release(&interactTouch);
    assert(!released.joystick);
    assert(released.interact);
    assert(owners.ownsJoystick(&joystickTouch));

    // Releasing an unrelated finger changes neither owner.
    released = owners.release(&extraTouch);
    assert(!released.joystick && !released.interact);
    assert(owners.ownsJoystick(&joystickTouch));

    // The joystick can be released and reclaimed independently.
    released = owners.release(&joystickTouch);
    assert(released.joystick && !released.interact);
    assert(owners.claimJoystick(&extraTouch));

    // A null touch is always rejected and cannot release a live owner.
    assert(!owners.claimInteract(nullptr));
    released = owners.release(nullptr);
    assert(!released.joystick && !released.interact);
    assert(owners.ownsJoystick(&extraTouch));

    owners.clear();
    assert(!owners.ownsJoystick(&extraTouch));

    std::cout << "Touch ownership tests: PASS (7 scenarios)\\n";
}
