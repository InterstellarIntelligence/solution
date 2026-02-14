#include "agent.hpp"
#include "include/action_space.hpp"
#include "include/dryrun.hpp"
#include "include/observation.hpp"
#include <memory>
#include <optional>
#include <queue>
#include <functional>
#include <stdexcept>
#include <bit>


namespace nav {
namespace {

std::vector<Action> list_actions(const ActionSpace& space) {
    std::vector<Action> acts;
    
    // 1. Wait
    acts.push_back({ 
        .type = ActionType::Wait, 
        .p0 = 0, 
        .p1 = 0, 
        .p2 = 0 });

    // 2. Thrust
    for (u8 a = 0; a < space.thrust.angles.size(); ++a) {
        for (u8 m = 0; m < space.thrust.magnitudes.size(); ++m) {
            acts.push_back({ 
                .type = ActionType::Thrust, 
                .p0 = a, 
                .p1 = m, 
                .p2 = 0 
            });
        }
    }

    // 3. Land
    for (u8 i = 0; i < space.land.landable_planets.size(); ++i) {
        acts.push_back({ 
            .type = ActionType::Land, 
            .p0 = i, 
            .p1 = 0, 
            .p2 = 0 
        });
    }

    // 4. Takeoff
    acts.push_back({ 
        .type = ActionType::Takeoff, 
        .p0 = 0, 
        .p1 = 0, 
        .p2 = 0 
    });

    // 5. Collect
    for (u8 i = 0; i < space.collect.collectibles.size(); ++i) {
        acts.push_back({ 
            .type = ActionType::Collect, 
            .p0 = i, 
            .p1 = 0, 
            .p2 = 0 
        });
    }

    return acts;
}

using P_Table = std::unordered_map<S, std::pair<S, Action>, Hasher>;

std::pair<P_Table, std::optional<S>> bfs(
    const Observation& o0,
    const std::vector<Action>& actions,
    const DryRunService& dryrun,
    const Mission& mission,
    const ArtifactMapper& mapper,
    std::function<bool(const S&)> is_goal
) {
    std::queue<Observation> q;
    P_Table parent;
    std::optional<S> end_state = std::nullopt;

    q.push(o0);

    while (!q.empty()) {
        Observation o = q.front();

        S s = S::construct(o, mapper, mission);
        if (is_goal(s)) {
            end_state = s;
            break;
        }

        for (const auto& a : actions) {
            auto next_o = dryrun.try_action(o, a);
            if (!next_o.has_value()) { continue; }

            S next_s = S::construct(next_o.value(), mapper, mission);
            if (parent.contains(next_s)) { continue; }
            parent[next_s] = {s, a};
            q.push(next_o.value());
        }

        q.pop();
    }

    return { parent, end_state };
}

LookupTable construct(const P_Table& parent,const S& end_state) {
    LookupTable lookup;
    S curr = end_state;

    while (parent.contains(curr)) {
        auto [p, a] = parent.at(curr);
        lookup[p] = a;
        curr = p;
    }

    return lookup;
}

} // namespace
    
bool S::operator==(const S& other) const {
    return u == other.u &&
            x == other.x &&
            v == other.v &&
            f == other.f &&
            t == other.t &&
            A == other.A &&
            l == other.l;
}

size_t S::hash() const {
    auto mix = [](size_t a, size_t b) {
        return a ^ (b + 0x9e3779b9 + (a << 6) + (a >> 2));
    };

    size_t h = 0;
    h = mix(h, std::hash<i32>()(u));
    
    h = mix(h, std::hash<f64>()(x[0]));
    h = mix(h, std::hash<f64>()(x[1]));
    
    h = mix(h, std::hash<f64>()(v[0]));
    h = mix(h, std::hash<f64>()(v[1]));

    h = mix(h, std::hash<f64>()(f));
    h = mix(h, std::hash<f64>()(t));
    h = mix(h, std::hash<u64>()(A));
    h = mix(h, std::hash<bool>()(l));

    return h;
};

S S::construct(
    const Observation &obs, 
    const ArtifactMapper &mapper, 
    const Mission &mission
) {
    S s;
    s.u = obs.current_universe_id;
    s.x = {obs.ship.x, obs.ship.y};
    s.v = {obs.ship.vx, obs.ship.vy};
    s.f = obs.ship.fuel;
    s.t = obs.time;
    s.A = mapper.map(obs.mission.artifacts_collected);
    s.l = obs.ship.mode == 0x02 && obs.ship.planet_id == mission.target_planet;
    return s;
}

ArtifactMapper ArtifactMapper::build(const std::vector<i32>& artifact_ids) {
    ArtifactMapper mapper;
    mapper.id_to_bit.clear();
    mapper.bit_to_id.clear();

    for (size_t i = 0; i < artifact_ids.size(); ++i) {
        mapper.id_to_bit[artifact_ids[i]] = i;
        mapper.bit_to_id.push_back(artifact_ids[i]);
    }

    return mapper;
}

u64 ArtifactMapper::map(i32 id) const {
    auto it = id_to_bit.find(id);
    if (it == id_to_bit.end()) {
        throw std::invalid_argument("Artifact ID not found");
    }
    return 1llu << it->second;
}

u64 ArtifactMapper::map(const std::vector<i32>& ids) const {
    u64 mask = 0;
    for (i32 id : ids) {
        mask |= map(id);
    }
    return mask;
}

void Agent::init_episode(
    const Mission& mission,
    const ActionSpace& action_space,
    const Observation& init_obs,
    const DryRunService& dryrun
) {
    this->mission_ = std::addressof(mission);
    this->action_space_ = std::addressof(action_space);
    this->dryrun_ = std::addressof(dryrun);

    auto mapper = ArtifactMapper::build(action_space.collect.collectibles);
    auto actions = list_actions(action_space);

    auto is_goal = [this](const S& s) {
        return s.l && std::popcount(s.A) >= mission_->required_artifacts;
    };

    auto [parent, end] = bfs(
        init_obs, 
        actions, 
        *dryrun_, 
        *mission_, 
        mapper, 
        is_goal
    );

    if (end.has_value()) {
        this->lookup = construct(parent, end.value());
    } else {
        this->lookup.clear();
    }

    this->artifact_mapping = std::move(mapper);
}

Action Agent::act(
    const Observation& obs
) {
    S s = S::construct(obs, artifact_mapping, *mission_);
    if (lookup.contains(s)) {
        return lookup[s];
    } else {
        return { ActionType::Wait, 0, 0, 0 };
    }
}

} // namespace nav