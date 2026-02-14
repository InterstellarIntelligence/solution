#pragma once

#include "types.hpp"

namespace nav {
    enum class ActionType : u8 {
        Wait, 
        Thrust, 
        Land,
        Takeoff,
        Collect
    };

    struct Action {
        ActionType type;

        // parameter slots
        u8 p0 = 0x00, p1 = 0x00, p2 = 0x00;
    };

    /**
     * Action representation.
     * 
     * Parameter semantics:
     * Wait:
     * * { ActionType::Wait, 0, 0, 0 }
     * 
     * Thrust:
     * * { ActionType::Thrust, angle_index, magnitude_index, 0 }
     * 
     * Land:
     * * { ActionType::Land, landable_planet_index, 0, 0 }
     * 
     * Takeoff:
     * * { ActionType::Takeoff, 0, 0, 0 }
     * 
     * Collect:
     * * { ActionType::Collect, artifact_index, 0, 0 }
     */
}