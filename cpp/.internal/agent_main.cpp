#include <nlohmann/json.hpp>
#include <csignal>
#include <iostream>

#include "include/action.hpp"
#include "include/action_space.hpp"
#include "include/mission.hpp"
#include "include/observation.hpp"
#include "include/types.hpp"
#include "server.hpp"

namespace nav::JsonConverter {
    nlohmann::json to_json(const Action& action) {
        return {
            {"type", static_cast<u8>(action.type)},
            {"p0", action.p0},
            {"p1", action.p1},
            {"p2", action.p2}
        };
    }
    Action action_from_json(const nlohmann::json& j) {
        return Action{
            .type = static_cast<ActionType>(j.at("type").get<u8>()),
            .p0 = j.at("p0").get<u8>(),
            .p1 = j.at("p1").get<u8>(),
            .p2 = j.at("p2").get<u8>()
        };
    }

    nlohmann::json to_json(const ThrustDescripter& d) {
        auto j_angles = nlohmann::json::array();
        auto j_magnitudes = nlohmann::json::array();
        auto j_fuel_costs = nlohmann::json::array();

        for (const auto& angle : d.angles) j_angles.push_back(angle);
        for (const auto& magnitude : d.magnitudes) j_magnitudes.push_back(magnitude);
        for (const auto& fuel_cost : d.details.fuel_costs) j_fuel_costs.push_back(fuel_cost);

        return {
            {"angles", j_angles},
            {"magnitudes", j_magnitudes},
            {"details", {{"fuel_costs", j_fuel_costs}}}
        };
    }

    nlohmann::json to_json(const WaitDescripter& d) { return nlohmann::json{}; }

    nlohmann::json to_json(const LandDescripter& d) {
        auto j_planets = nlohmann::json::array();
        for (const auto& pid : d.landable_planets) j_planets.push_back(pid);

        return {
            {"landable_planets", j_planets},
            {"details", {
                {"max_distance", d.details.max_distance},
                {"max_velocity", d.details.max_velocity},
                {"fuel_cost", d.details.fuel_cost}
            }}
        };
    }

    nlohmann::json to_json(const TakeoffDescripter& d) {
        return {
            {"details", {
                {"detach_diff", nlohmann::json::array({d.details.detach_diff[0], d.details.detach_diff[1]})},
                {"fuel_cost", d.details.fuel_cost}
            }}
        };
    }

    nlohmann::json to_json(const CollectDescripter& d) {
        auto j_coll = nlohmann::json::array();
        for (const auto& id : d.collectibles) j_coll.push_back(id);

        return {
            {"collectibles", j_coll},
            {"details", {{"max_distance", d.details.max_distance}}}
        };
    }

    nlohmann::json to_json(const ActionSpace& space) {
        return {
            {"tick_duration", space.tick_duration},
            {"thrust", to_json(space.thrust)},
            {"wait", to_json(space.wait)},
            {"land", to_json(space.land)},
            {"takeoff", to_json(space.takeoff)},
            {"collect", to_json(space.collect)}
        };
    }

    ThrustDescripter thrust_desc_from_json(const nlohmann::json& j) {
        std::vector<f64> angles;
        std::vector<f64> magnitudes;
        std::vector<f64> fuel_costs;

        for (const auto& ja : j.at("angles")) angles.push_back(ja.get<double>());
        for (const auto& jm : j.at("magnitudes")) magnitudes.push_back(jm.get<double>());
        for (const auto& jf : j.at("details").at("fuel_costs")) fuel_costs.push_back(jf.get<double>());

        return {
            .angles = angles,
            .magnitudes = magnitudes,
            .details = {.fuel_costs = fuel_costs}
        };
    }

    LandDescripter land_desc_from_json(const nlohmann::json& j) {
        std::vector<i32> planets;
        for (const auto& jp : j.at("landable_planets")) planets.push_back(jp.get<i32>());
        const auto& jd = j.at("details");

        return {
            .landable_planets = planets,
            .details = {
                .max_distance = jd.at("max_distance").get<double>(),
                .max_velocity = jd.at("max_velocity").get<double>(),
                .fuel_cost = jd.at("fuel_cost").get<double>()
            }
        };
    }

    TakeoffDescripter takeoff_desc_from_json(const nlohmann::json& j) {
        const auto& jd = j.at("details");
        const auto& dd = jd.at("detach_diff");
        return {
            .details = {
                .detach_diff = {dd[0].get<f64>(), dd[1].get<f64>()},
                .fuel_cost = jd.at("fuel_cost").get<double>()
            }
        };
    }

    CollectDescripter collect_desc_from_json(const nlohmann::json& j) {
        std::vector<i32> colls;
        for (const auto& jc : j.at("collectibles")) colls.push_back(jc.get<i32>());
        const auto& jd = j.at("details");

        return {
            .collectibles = colls,
            .details = { .max_distance = jd.at("max_distance").get<double>() }
        };
    }

    ActionSpace action_space_from_json(const nlohmann::json& j) {
        return ActionSpace{
            .tick_duration = j.at("tick_duration").get<double>(),
            .thrust = thrust_desc_from_json(j.at("thrust")),
            .wait = WaitDescripter{},
            .land = land_desc_from_json(j.at("land")),
            .takeoff = takeoff_desc_from_json(j.at("takeoff")),
            .collect = collect_desc_from_json(j.at("collect"))
        };
    }

    nlohmann::json to_json(const Observation& obs) {
        auto universes_j = nlohmann::json::array();
        for (const auto& uni : obs.universes) {
            auto bodies_j = nlohmann::json::array();
            for (const auto& b : uni.celestial_bodies) {
                bodies_j.push_back({
                    {"id", b.id}, {"x", b.x}, {"y", b.y}, 
                    {"vx", b.vx}, {"vy", b.vy}, 
                    {"mass", b.mass}, {"radius", b.radius}
                });
            }
            auto arts_j = nlohmann::json::array();
            for (const auto& a : uni.artifacts) {
                arts_j.push_back({{"id", a.id}, {"x", a.x}, {"y", a.y}});
            }
            universes_j.push_back({
                {"universe_id", uni.universe_id},
                {"celestial_bodies", bodies_j},
                {"artifacts", arts_j}
            });
        }

        auto wormholes_j = nlohmann::json::array();
        for (const auto& w : obs.wormholes) {
            wormholes_j.push_back({
                {"id", w.id}, {"uniA", w.uniA}, {"uniB", w.uniB}, {"r", w.r},
                {"x1", w.x1}, {"y1", w.y1}, {"x2", w.x2}, {"y2", w.y2},
                {"t1", w.t1}, {"t2", w.t2}
            });
        }

        return {
            {"time", obs.time},
            {"current_universe_id", obs.current_universe_id},
            {"spaceship", {
                {"mode", static_cast<i32>(obs.ship.mode)}, {"fuel", obs.ship.fuel},
                {"x", obs.ship.x}, {"y", obs.ship.y},
                {"vx", obs.ship.vx}, {"vy", obs.ship.vy},
                {"planet_id", obs.ship.planet_id}
            }},
            {"mission", {
                {"artifacts_collected", obs.mission.artifacts_collected},
                {"planets_visited", obs.mission.planets_visited}
            }},
            {"universes", universes_j},
            {"wormholes", wormholes_j}
        };
    }

    Observation observation_from_json(const nlohmann::json& j) {
        Observation obs;
        obs.time = j.at("time").get<f64>();
        obs.current_universe_id = j.at("current_universe_id").get<i32>();
        
        const auto& s = j.at("spaceship");
        obs.ship = {
            .mode = s.at("mode").get<u8>(),
            .x = s.at("x").get<f64>(), .y = s.at("y").get<f64>(),
            .vx = s.at("vx").get<f64>(), .vy = s.at("vy").get<f64>(),
            .planet_id = s.at("planet_id").get<i32>(),
            .fuel = s.at("fuel").get<f64>()
        };

        const auto& m = j.at("mission");
        obs.mission = {
            .artifacts_collected = m.at("artifacts_collected").get<std::vector<i32>>(),
            .planets_visited = m.at("planets_visited").get<std::vector<i32>>()
        };

        for (const auto& u : j.at("universes")) {
            UniverseObservation uni_obs;
            uni_obs.universe_id = u.at("universe_id").get<i32>();
            for (const auto& b : u.at("celestial_bodies")) {
                uni_obs.celestial_bodies.push_back({
                    .id = b.at("id").get<i32>(), .x = b.at("x").get<f64>(), .y = b.at("y").get<f64>(),
                    .vx = b.at("vx").get<f64>(), .vy = b.at("vy").get<f64>(),
                    .mass = b.at("mass").get<f64>(), .radius = b.at("radius").get<f64>()
                });
            }
            for (const auto& a : u.at("artifacts")) {
                uni_obs.artifacts.push_back({
                    .id = a.at("id").get<i32>(), .x = a.at("x").get<f64>(), .y = a.at("y").get<f64>()
                });
            }
            obs.universes.push_back(std::move(uni_obs));
        }

        for (const auto& w : j.at("wormholes")) {
            obs.wormholes.push_back({
                .id = w.at("id").get<i32>(), .uniA = w.at("uniA").get<i32>(), .uniB = w.at("uniB").get<i32>(),
                .r = w.at("r").get<f64>(), .x1 = w.at("x1").get<f64>(), .y1 = w.at("y1").get<f64>(),
                .x2 = w.at("x2").get<f64>(), .y2 = w.at("y2").get<f64>(),
                .t1 = w.at("t1").get<f64>(), .t2 = w.at("t2").get<f64>()
            });
        }

        return obs;
    }

    nlohmann::json to_json(const Mission& mission) {
        return nlohmann::json{
            {"max_time", mission.max_time},
            {"required_artifacts", mission.required_artifacts},
            {"target_planet", mission.target_planet}
        };
    }

    Mission mission_from_json(const nlohmann::json& j) {
        Mission m{
            .max_time = j.at("max_time").get<double>(),
            .required_artifacts = j.at("required_artifacts").get<u32>(),
            .target_planet = j.at("target_planet").get<i32>()
        };
        if (m.target_planet < 0) {
            throw std::runtime_error("Mission target_planet must be non-negative.");
        }
        return m;
    }
}

// Global server pointer for signal handling
static nav::AgentServer* g_server = nullptr;

void signal_handler(int signal) {
    std::cout << "\n[Agent] Received signal " << signal << ", shutting down..." << std::endl;
    if (g_server) {
        g_server->stop();
    }
}

int main(int argc, char* argv[]) {
    // Parse optional port argument
    uint16_t port = nav::AgentServer::DEFAULT_PORT;
    
    if (argc >= 2) {
        try {
            int p = std::stoi(argv[1]);
            if (p < 1 || p > 65535) {
                std::cerr << "Port must be between 1 and 65535" << std::endl;
                return 1;
            }
            port = static_cast<uint16_t>(p);
        } catch (const std::exception& e) {
            std::cerr << "Invalid port: " << argv[1] << std::endl;
            return 1;
        }
    }
    
    // Set up signal handlers for graceful shutdown
    std::signal(SIGINT, signal_handler);
    std::signal(SIGTERM, signal_handler);
    
    try {
        nav::AgentServer server(port);
        g_server = &server;
        
        std::cout << "[Agent] Starting agent server..." << std::endl;
        std::cout << "[Agent] Press Ctrl+C to stop" << std::endl;
        
        server.run();
        
        std::cout << "[Agent] Server stopped" << std::endl;
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "[Agent] Fatal error: " << e.what() << std::endl;
        return 1;
    }
}

