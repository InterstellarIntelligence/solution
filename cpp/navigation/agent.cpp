#include "agent.hpp"
#include <memory>

namespace nav {
    
    void Agent::init_episode(
        const Mission& mission,
        const ActionSpace& action_space,
        const Observation& init_obs,
        const DryRunService& dryrun
    ) {
        this->mission_ = std::addressof(mission);
        this->action_space_ = std::addressof(action_space);
        this->dryrun_ = std::addressof(dryrun);

        // You can add any additional initialization logic here
    }

    Action Agent::act(
        const Observation& obs
    ) {
        // Implement your decision-making logic here 
        // to return an Action based on the current observation

        // Placeholder: return a default action 
        // (you should replace this with actual logic)
        return Action{ActionType::Wait, {}};
    }
}