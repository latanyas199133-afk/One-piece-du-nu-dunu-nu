#include "../src/ship/DeckModel.hpp"

#include <cassert>
#include <cmath>
#include <limits>

using grand_adventure::ship::Bounds;
using grand_adventure::ship::Vec2;
using grand_adventure::ship::moveWithinBounds;

int main() {
    const Bounds deck{0.0f, 0.0f, 100.0f, 60.0f};

    // Straight movement uses the requested speed and elapsed time.
    auto p = moveWithinBounds({50.0f, 30.0f}, {1.0f, 0.0f}, 10.0f, 0.5f, deck);
    assert(std::fabs(p.x - 55.0f) < 0.001f && std::fabs(p.y - 30.0f) < 0.001f);

    // Diagonal input is normalized, so it does not move faster.
    p = moveWithinBounds({50.0f, 30.0f}, {1.0f, 1.0f}, 10.0f, 1.0f, deck);
    assert(std::fabs(std::hypot(p.x - 50.0f, p.y - 30.0f) - 10.0f) < 0.001f);

    // The player is clamped to the deck edge instead of escaping it.
    p = moveWithinBounds({99.0f, 30.0f}, {1.0f, 0.0f}, 50.0f, 1.0f, deck);
    assert(p.x == 100.0f && p.y == 30.0f && deck.contains(p));

    // Invalid time or speed cannot move the player or introduce NaNs.
    p = moveWithinBounds({20.0f, 20.0f}, {1.0f, 0.0f}, 10.0f, -1.0f, deck);
    assert(p.x == 20.0f && p.y == 20.0f);
    p = moveWithinBounds({20.0f, 20.0f}, {1.0f, 0.0f},
        std::numeric_limits<float>::quiet_NaN(), 1.0f, deck);
    assert(p.x == 20.0f && p.y == 20.0f);

    // Invalid bounds fail closed; malformed positions are handled safely.
    const Bounds invalid{10.0f, 0.0f, 0.0f, 60.0f};
    assert(!invalid.isValid());
    p = moveWithinBounds({20.0f, 20.0f}, {1.0f, 0.0f}, 10.0f, 1.0f, invalid);
    assert(p.x == 0.0f && p.y == 0.0f);
    assert(!deck.contains({std::numeric_limits<float>::quiet_NaN(), 1.0f}));

    return 0;
}
