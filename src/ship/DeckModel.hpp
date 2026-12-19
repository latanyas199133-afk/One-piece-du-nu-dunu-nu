#pragma once

#include <algorithm>
#include <cmath>

namespace grand_adventure::ship {

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
};

struct Bounds {
    float left = 0.0f;
    float bottom = 0.0f;
    float right = 0.0f;
    float top = 0.0f;

    [[nodiscard]] bool isValid() const noexcept {
        return std::isfinite(left) && std::isfinite(bottom) &&
            std::isfinite(right) && std::isfinite(top) &&
            left <= right && bottom <= top;
    }

    [[nodiscard]] bool contains(Vec2 point) const noexcept {
        return isValid() && std::isfinite(point.x) && std::isfinite(point.y) &&
            point.x >= left && point.x <= right &&
            point.y >= bottom && point.y <= top;
    }

    [[nodiscard]] Vec2 clamp(Vec2 point) const noexcept {
        if (!isValid()) return {};
        if (!std::isfinite(point.x) || !std::isfinite(point.y)) return {};
        return {
            std::clamp(point.x, left, right),
            std::clamp(point.y, bottom, top),
        };
    }
};

// Deterministic, engine-independent movement for the first ship-deck slice.
// Direction is normalized so diagonal input is never faster than straight input.
[[nodiscard]] inline Vec2 moveWithinBounds(
    Vec2 position,
    Vec2 direction,
    float unitsPerSecond,
    float deltaSeconds,
    const Bounds& bounds
) noexcept {
    if (!bounds.isValid()) return {};
    position = bounds.clamp(position);

    if (!std::isfinite(direction.x) || !std::isfinite(direction.y) ||
        !std::isfinite(unitsPerSecond) || !std::isfinite(deltaSeconds) ||
        unitsPerSecond <= 0.0f || deltaSeconds <= 0.0f) {
        return position;
    }

    const float magnitude = std::hypot(direction.x, direction.y);
    if (!std::isfinite(magnitude) || magnitude <= 0.0001f) return position;

    const float scale = std::min(1.0f, 1.0f / magnitude);
    const float distance = unitsPerSecond * deltaSeconds;
    return bounds.clamp({
        position.x + direction.x * scale * distance,
        position.y + direction.y * scale * distance,
    });
}

} // namespace grand_adventure::ship
