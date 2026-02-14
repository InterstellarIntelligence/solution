#pragma once

#include <array>
#include <vector>
#include "types.hpp"

namespace nav {
    struct ThrustDescripter {
        std::vector<f64> angles;
        std::vector<f64> magnitudes;

        struct Details {
            std::vector<f64> fuel_costs;
        } details;
    };


    struct WaitDescripter {
        struct Details {} details;
    };

    struct LandDescripter {
        std::vector<i32> landable_planets;

        struct Details {
            f64 max_distance; // from planet center to spaceship
            f64 max_velocity; // relative velocity to planet
            f64 fuel_cost;
        } details;
    };

    struct TakeoffDescripter {
        struct Details {
            // [x, y] - diff from planet center to detach point
            std::array<f64, 2> detach_diff;
            f64 fuel_cost;
        } details;
    };

    struct CollectDescripter {
        std::vector<i32> collectibles;

        struct Details {
            f64 max_distance;
        } details;
    };

    struct ActionSpace {
        f64 tick_duration;
        ThrustDescripter thrust;
        WaitDescripter wait;
        LandDescripter land;
        TakeoffDescripter takeoff;
        CollectDescripter collect;
    };
}