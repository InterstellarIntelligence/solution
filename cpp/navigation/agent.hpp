#pragma once

#include "include/mission.hpp"
#include "include/observation.hpp"
#include "include/action_space.hpp"
#include "include/dryrun.hpp"

namespace nav {

    class Agent {
    public:
        Agent() = default;
        virtual ~Agent() = default;

        /**
         * Initializes the agent for a new episode.
         *
         * Called once at the start of each episode with the mission specification,
         * action space, initial observation, and dry-run service.
         *
         * @param mission The mission specification (objectives).
         * @param action_space Description of all available actions.
         * @param init_obs The initial observation at time step 0.
         * @param dryrun Service for testing actions without affecting the episode.
         */
        void init_episode(
            const Mission& mission,
            const ActionSpace& action_space,
            const Observation& init_obs,
            const DryRunService& dryrun
        );

        /**
         * @brief Decide on an action given the current observation.
         *
         * Called once per environment step. Must return an action within the
         * per-step time limit (e.g., 180ms by default, including any dry-run calls).
         *
         * @param obs The current observation of the environment.
         * @return The action to take this step.
         */
        Action act(
            const Observation& obs
        );

    private:
        const Mission* mission_ = nullptr;
        const DryRunService* dryrun_ = nullptr;
        const ActionSpace* action_space_ = nullptr;

        // You can add private members and helper functions as needed
    };

}