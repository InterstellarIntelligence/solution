#pragma once 

#include "types.hpp"

namespace nav {

struct Mission {
    f64 max_time;
    u32 required_artifacts;
    i32 target_planet;
};

}