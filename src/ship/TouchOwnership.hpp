#pragma once

namespace grand_adventure::ship {

// Tracks the independent touch that owns each ship-deck control.
// This small model is engine-independent so ownership rules can be tested.
template <class Touch>
class TouchOwnership {
public:
    struct Released {
        bool joystick = false;
        bool interact = false;
    };

    [[nodiscard]] bool claimJoystick(Touch* touch) noexcept {
        if (!touch || m_joystick) return false;
        m_joystick = touch;
        return true;
    }

    [[nodiscard]] bool claimInteract(Touch* touch) noexcept {
        if (!touch || m_interact) return false;
        m_interact = touch;
        return true;
    }

    [[nodiscard]] bool ownsJoystick(const Touch* touch) const noexcept {
        return touch && touch == m_joystick;
    }

    [[nodiscard]] Released release(Touch* touch) noexcept {
        if (!touch) return {};
        Released result;
        if (touch == m_joystick) {
            m_joystick = nullptr;
            result.joystick = true;
        }
        if (touch == m_interact) {
            m_interact = nullptr;
            result.interact = true;
        }
        return result;
    }

    void clear() noexcept {
        m_joystick = nullptr;
        m_interact = nullptr;
    }

private:
    Touch* m_joystick = nullptr;
    Touch* m_interact = nullptr;
};

} // namespace grand_adventure::ship
