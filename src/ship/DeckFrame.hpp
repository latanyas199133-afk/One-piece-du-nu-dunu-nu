#pragma once

#include "DeckModel.hpp"
#include "Interaction.hpp"
#include "TouchInput.hpp"

namespace grand_adventure::ship {

struct DeckFrameState {
    Vec2 playerPosition{};
    InteractionState interaction{};
};

// Runs one deterministic ship-deck update in gameplay order:
// decode input, move within deck bounds, then evaluate nearby interaction.
[[nodiscard]] inline DeckFrameState updateDeckFrame(
    Vec2 playerPosition,
    const TouchInputSample& input,
    float movementSpeed,
    float deltaSeconds,
    const Bounds& deckBounds,
    const Interactable& target
) noexcept {
    const auto touch = evaluateTouchInput(input);
    const auto nextPosition = moveWithinBounds(
        playerPosition,
        touch.movement,
        movementSpeed,
        deltaSeconds,
        deckBounds
    );
    return {
        .playerPosition = nextPosition,
        .interaction = evaluateInteraction(
            nextPosition,
            target,
            touch.interactPressed
        ),
    };
}

} // namespace grand_adventure::ship
