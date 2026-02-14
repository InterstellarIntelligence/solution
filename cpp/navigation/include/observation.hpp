#pragma once

#pragma once

#include <vector>
#include "types.hpp"

namespace nav {
    struct SpaceshipObservation {
        u8 mode; // 0x01 = FreeFlight, 0x02 = Landed

        // position and velocity in the current universe
        f64 x, y;
        f64 vx, vy;

        // planet id if landed, -1 otherwise
        i32 planet_id; 
        
        // fuel remaining
        f64 fuel;
    };

    struct MissionObservation {
        std::vector<i32> artifacts_collected; // ids of collected artifacts
        std::vector<i32> planets_visited; // ids of planets
    };

    struct CelestialBodyObservation {
        i32 id;
        f64 x, y;
        f64 vx, vy;
        f64 mass;
        f64 radius;
    };

    struct WormholeObservation {
        i32 id;
        i32 uniA;
        i32 uniB;
        f64 r;
        f64 x1, y1; // entry in uniA
        f64 x2, y2; // exit in uniB
        f64 t1, t2; // time window
    };

    struct ArtifactObservation {
        i32 id;
        f64 x, y;
    };

    struct UniverseObservation {
        i32 universe_id;
        std::vector<CelestialBodyObservation> celestial_bodies;
        std::vector<ArtifactObservation> artifacts;
    };

    struct Observation {
        f64 time;
        i32 current_universe_id;

        SpaceshipObservation ship;
        MissionObservation mission;

        std::vector<UniverseObservation> universes;
        std::vector<WormholeObservation> wormholes;
    };
}