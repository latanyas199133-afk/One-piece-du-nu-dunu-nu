#include "../src/ship/Interaction.hpp"

#include <cassert>
#include <limits>

using grand_adventure::ship::Interactable;
using grand_adventure::ship::Vec2;
using grand_adventure::ship::evaluateInteraction;
using grand_adventure::ship::isInInteractionRange;

int main() {
    const Interactable helm{{10.0f, 5.0f}, 3.0f, "Press interact to inspect the helm"};

    // Nearby player sees the prompt, but does not activate without input.
    auto state = evaluateInteraction({12.0f, 5.0f}, helm, false);
    assert(state.promptVisible && !state.activated);
    assert(state.prompt == helm.prompt);

    // Pressing interact while in range activates the target.
    state = evaluateInteraction({12.0f, 5.0f}, helm, true);
    assert(state.promptVisible && state.activated);

    // Out-of-range players see no prompt and cannot activate the target.
    state = evaluateInteraction({14.0f, 5.0f}, helm, true);
    assert(!state.promptVisible && !state.activated && state.prompt.empty());

    // Disabled targets and malformed coordinates cannot be activated.
    auto disabled = helm;
    disabled.enabled = false;
    assert(!isInInteractionRange({10.0f, 5.0f}, disabled));
    assert(!evaluateInteraction({10.0f, 5.0f}, disabled, true).activated);
    assert(!isInInteractionRange(
        {std::numeric_limits<float>::quiet_NaN(), 5.0f}, helm));

    // Invalid radii fail closed; exact range boundary remains inclusive.
    auto invalid = helm;
    invalid.radius = -1.0f;
    assert(!isInInteractionRange({10.0f, 5.0f}, invalid));
    assert(isInInteractionRange({13.0f, 5.0f}, helm));

    return 0;
}
