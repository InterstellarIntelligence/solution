#pragma once

#include <optional>
#include "observation.hpp"
#include "action.hpp"

namespace nav {

    /**
     * Abstract base class for dry-run simulation service.
     * 
     * The dry-run service allows the agent to simulate actions
     * without affecting the actual episode state.
     */
    class DryRunService {
    public:
        virtual ~DryRunService() = default;

        /**
         * Try an action from a given observation.
         * 
         * @param obs The current observation state
         * @param action The action to simulate
         * @return The resulting observation 
            * if the action is valid (shape and applicable to the current state),
            * if resulting observation is valid (within bounds, fuel >= 0, mission not failing etc.),
            * if no simulation error occurs (collision, out of bounds, etc.)
            * otherwise std::nullopt
         */
        virtual auto try_action(
            const Observation& obs,
            const Action& action
        ) const -> std::optional<Observation> = 0;
    };

}