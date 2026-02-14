#include "server.hpp"
#include "agent.hpp"

#include <iostream>
#include <stdexcept>
#include <cstring>

namespace nav {

// Forward declarations for JSON converters (defined in agent_main.cpp)
namespace JsonConverter {
    nlohmann::json to_json(const Action& action);
    nlohmann::json to_json(const Observation& obs);
    Action action_from_json(const nlohmann::json& j);
    ActionSpace action_space_from_json(const nlohmann::json& j);
    Observation observation_from_json(const nlohmann::json& j);
    Mission mission_from_json(const nlohmann::json& j);
}

// ============================================================================
// TcpConnection implementation
// ============================================================================

TcpConnection::TcpConnection(boost::asio::ip::tcp::socket socket)
    : socket_(std::move(socket))
{}

void TcpConnection::read_exact(void* buffer, std::size_t n) {
    std::size_t bytes_read = 0;
    auto* ptr = static_cast<char*>(buffer);
    
    while (bytes_read < n) {
        boost::system::error_code ec;
        std::size_t len = socket_.read_some(
            boost::asio::buffer(ptr + bytes_read, n - bytes_read), ec
        );
        
        if (ec) {
            if (ec == boost::asio::error::eof) {
                throw std::runtime_error("Connection closed by peer");
            }
            throw boost::system::system_error(ec);
        }
        bytes_read += len;
    }
}

void TcpConnection::write_exact(const void* buffer, std::size_t n) {
    std::size_t bytes_written = 0;
    const auto* ptr = static_cast<const char*>(buffer);
    
    while (bytes_written < n) {
        boost::system::error_code ec;
        std::size_t len = socket_.write_some(
            boost::asio::buffer(ptr + bytes_written, n - bytes_written), ec
        );
        
        if (ec) {
            throw boost::system::system_error(ec);
        }
        bytes_written += len;
    }
}

nlohmann::json TcpConnection::read_message() {
    // Read 4-byte big-endian length prefix
    uint8_t length_bytes[4];
    read_exact(length_bytes, 4);
    
    uint32_t length = 
        (static_cast<uint32_t>(length_bytes[0]) << 24) |
        (static_cast<uint32_t>(length_bytes[1]) << 16) |
        (static_cast<uint32_t>(length_bytes[2]) << 8) |
        (static_cast<uint32_t>(length_bytes[3]));
    
    // Read JSON payload
    std::vector<char> payload(length);
    read_exact(payload.data(), length);
    
    // Parse JSON
    return nlohmann::json::parse(payload.begin(), payload.end());
}

void TcpConnection::write_message(const nlohmann::json& msg) {
    std::string payload = msg.dump();
    uint32_t length = static_cast<uint32_t>(payload.size());
    
    // Write 4-byte big-endian length prefix
    uint8_t length_bytes[4] = {
        static_cast<uint8_t>((length >> 24) & 0xFF),
        static_cast<uint8_t>((length >> 16) & 0xFF),
        static_cast<uint8_t>((length >> 8) & 0xFF),
        static_cast<uint8_t>(length & 0xFF)
    };
    
    write_exact(length_bytes, 4);
    write_exact(payload.data(), payload.size());
}

bool TcpConnection::is_open() const {
    return socket_.is_open();
}

void TcpConnection::close() {
    if (socket_.is_open()) {
        boost::system::error_code ec;
        (void)socket_.shutdown(boost::asio::ip::tcp::socket::shutdown_both, ec);
        (void)socket_.close(ec);
    }
}

// ============================================================================
// RemoteDryRunService implementation
// ============================================================================

RemoteDryRunService::RemoteDryRunService(TcpConnection& conn)
    : conn_(conn)
{}

auto RemoteDryRunService::try_action(
    const Observation& obs,
    const Action& action
) const -> std::optional<Observation> {
    // Build dryrun_request message
    nlohmann::json request = {
        {"type", "dryrun_request"},
        {"observation", JsonConverter::to_json(obs)},
        {"action", JsonConverter::to_json(action)}
    };
    
    // Send request
    conn_.write_message(request);
    
    // Wait for response (blocking)
    nlohmann::json response = conn_.read_message();
    
    if (response.at("type").get<std::string>() != "dryrun_response") {
        throw std::runtime_error("Expected dryrun_response, got: " + response.at("type").get<std::string>());
    }
    
    // Parse response
    const auto& obs_json = response.at("observation");
    if (obs_json.is_null()) {
        return std::nullopt;
    }
    
    return JsonConverter::observation_from_json(obs_json);
}

// ============================================================================
// AgentServer implementation
// ============================================================================

AgentServer::AgentServer(uint16_t port)
    : io_context_()
    , acceptor_(io_context_, boost::asio::ip::tcp::endpoint(
          boost::asio::ip::make_address("127.0.0.1"), port))
{
    std::cout << "[Agent] Server listening on 127.0.0.1:" << port << std::endl;
}

void AgentServer::run() {
    running_ = true;
    
    while (running_) {
        try {
            // Accept a connection (blocking)
            boost::asio::ip::tcp::socket socket(io_context_);
            acceptor_.accept(socket);
            
            std::cout << "[Agent] Engine connected" << std::endl;
            
            // Handle the connection (one episode per connection)
            handle_connection(std::move(socket));
            
            std::cout << "[Agent] Episode ended, waiting for next connection..." << std::endl;
            
        } catch (const boost::system::system_error& e) {
            if (e.code() == boost::asio::error::operation_aborted) {
                // Server was stopped
                break;
            }
            std::cerr << "[Agent] Accept error: " << e.what() << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "[Agent] Error: " << e.what() << std::endl;
        }
    }
}

void AgentServer::stop() {
    running_ = false;
    boost::system::error_code ec;
    (void)acceptor_.close(ec);
}

void AgentServer::handle_connection(boost::asio::ip::tcp::socket socket) {
    TcpConnection conn(std::move(socket));
    RemoteDryRunService dryrun(conn);
    Agent agent;
    
    try {
        while (conn.is_open()) {
            nlohmann::json msg = conn.read_message();
            const std::string msg_type = msg.at("type").get<std::string>();
            
            if (msg_type == "init_episode") {
                // Parse init_episode message
                Mission mission = JsonConverter::mission_from_json(msg.at("mission"));
                ActionSpace action_space = JsonConverter::action_space_from_json(msg.at("action_space"));
                Observation init_obs = JsonConverter::observation_from_json(msg.at("observation"));
                
                std::cout << "[Agent] Received init_episode, initializing..." << std::endl;
                
                // Initialize the agent
                agent.init_episode(mission, action_space, init_obs, dryrun);
                
                // Send init_success
                conn.write_message({{"type", "init_success"}});
                
                std::cout << "[Agent] Initialization complete, ready to act" << std::endl;
                
            } else if (msg_type == "observation") {
                // Parse observation
                Observation obs = JsonConverter::observation_from_json(msg.at("observation"));
                
                // Get action from agent
                Action action = agent.act(obs);
                
                // Send action response
                nlohmann::json action_msg = {
                    {"type", "action"},
                    {"action", JsonConverter::to_json(action)}
                };
                conn.write_message(action_msg);
                
            } else {
                std::cerr << "[Agent] Unknown message type: " << msg_type << std::endl;
                break;
            }
        }
    } catch (const std::runtime_error& e) {
        // Connection closed or other error
        std::cout << "[Agent] Connection ended: " << e.what() << std::endl;
    }
    
    // Reset agent state for next episode
    conn.close();
}

} // namespace nav
