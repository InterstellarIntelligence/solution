#pragma once

#include <boost/asio.hpp>
#include <nlohmann/json.hpp>
#include <optional>
#include <cstdint>

#include "include/observation.hpp"
#include "include/action.hpp"
#include "include/dryrun.hpp"

namespace nav {

    /**
     * TCP connection wrapper for the remote agent protocol.
     * 
     * The protocol uses length-prefixed JSON messages:
     * - 4-byte big-endian unsigned length L
     * - L bytes of UTF-8 JSON text
     */
    class TcpConnection {
    public:
        explicit TcpConnection(boost::asio::ip::tcp::socket socket);
        
        /// Read a length-prefixed JSON message from the socket.
        nlohmann::json read_message();
        
        /// Write a length-prefixed JSON message to the socket.
        void write_message(const nlohmann::json& msg);
        
        /// Check if the connection is still open.
        bool is_open() const;
        
        /// Close the connection.
        void close();

    private:
        boost::asio::ip::tcp::socket socket_;
        
        /// Read exactly n bytes from the socket.
        void read_exact(void* buffer, std::size_t n);
        
        /// Write exactly n bytes to the socket.
        void write_exact(const void* buffer, std::size_t n);
    };

    /**
     * DryRunService implementation that uses the TCP connection
     * to forward dry-run requests to the engine.
     */
    class RemoteDryRunService : public DryRunService {
    public:
        explicit RemoteDryRunService(TcpConnection& conn);
        
        auto try_action(
            const Observation& obs,
            const Action& action
        ) const -> std::optional<Observation> override;

    private:
        TcpConnection& conn_;
    };

    /**
     * TCP server for the remote agent.
     * Listens on a port and handles connections from the engine.
     */
    class AgentServer {
    public:
        static constexpr uint16_t DEFAULT_PORT = 54321;
        
        explicit AgentServer(uint16_t port = DEFAULT_PORT);
        
        /// Run the server. Blocks until the server is stopped or an error occurs.
        void run();
        
        /// Stop the server.
        void stop();

    private:
        boost::asio::io_context io_context_;
        boost::asio::ip::tcp::acceptor acceptor_;
        bool running_ = false;
        
        /// Handle a single client connection (one episode).
        void handle_connection(boost::asio::ip::tcp::socket socket);
    };

}
