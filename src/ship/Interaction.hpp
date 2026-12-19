#pragma once

#include "DeckModel.hpp"

#include <cmath>
#include <string_view>

namespace grand_adventure::ship {

struct Interactable {
    Vec2 position{};
    float radius = 0.0f;
    std::string_view prompt{};
    bool enabled = true;
};

struct InteractionState {
    bool promptVisible = false;
    bool activated = false;
    std::string_view prompt{};
};

[[nodiscard]] inline bool isInInteractionRange(
    Vec2 playerPosition,
    const Interactable& target
) noexcept {
    if (!target.enabled || !std::isfinite(playerPosition.x) ||
        !std::isfinite(playerPosition.y) ||
        !std::isfinite(target.position.x) ||
        !std::isfinite(target.position.y) ||
        !std::isfinite(target.radius) || target.radius < 0.0f) {
        return false;
    }

    const float dx = playerPosition.x - target.position.x;
    const float dy = playerPosition.y - target.position.y;
    return std::hypot(dx, dy) <= target.radius;
}

// Pure interaction decision: the scene layer can render the prompt and
// dispatch its action from this result without coupling tests to Geode UI.
[[nodiscard]] inline InteractionState evaluateInteraction(
    Vec2 playerPosition,
    const Interactable& target,
    bool interactPressed
) noexcept {
    if (!isInInteractionRange(playerPosition, target)) return {};

    return {
        .promptVisible = !target.prompt.empty(),
        .activated = interactPressed,
        .prompt = target.prompt,
    };
}

} // namespace grand_adventure::ship
