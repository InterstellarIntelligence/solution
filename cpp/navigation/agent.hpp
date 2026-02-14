#pragma once

#include <array>
#include <unordered_map>
#include "include/mission.hpp"
#include "include/observation.hpp"
#include "include/action_space.hpp"
#include "include/dryrun.hpp"

namespace nav {

    struct ArtifactMapper; // forward declaration

    struct S {
        i32 u; 
        std::array<f64, 2> x;
        std::array<f64, 2> v;
        f64 f;
        f64 t;
        u64 A;
        bool l;

        bool operator==(const S& other) const;
        size_t hash() const;
        
        static S construct(
            const Observation& obs,
            const ArtifactMapper& mapper,
            const Mission& mission
        );
    };

    struct Hasher { size_t operator()(const S& s) const { return s.hash(); } };

    struct ArtifactMapper {
        std::unordered_map<i32, u32> id_to_bit;
        std::vector<i32> bit_to_id;

        static ArtifactMapper build(const std::vector<i32>& artifact_ids);

        u64 map(i32 id) const;
        u64 map(const std::vector<i32>& ids) const;
    };

    using LookupTable = std::unordered_map<S, Action, Hasher>;

    class Agent {
    public:
        Agent() = default;
        virtual ~Agent() = default;

        void init_episode(
            const Mission& mission,
            const ActionSpace& action_space,
            const Observation& init_obs,
            const DryRunService& dryrun
        );

        Action act(
            const Observation& obs
        );

    private:
        const Mission* mission_ = nullptr;
        const DryRunService* dryrun_ = nullptr;
        const ActionSpace* action_space_ = nullptr;

        ArtifactMapper artifact_mapping;

        LookupTable lookup;
    };

}