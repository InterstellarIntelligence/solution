"""
TCP server for the remote agent protocol.

The protocol uses length-prefixed JSON messages:
- 4-byte big-endian unsigned length L
- L bytes of UTF-8 JSON text
"""

import json
import socket
import struct
from typing import Optional, Dict, Any, TYPE_CHECKING

from .observation import Observation
from .action import Action
from .action_space import ActionSpace
from .mission import Mission
from .dryrun import DryRunService

if TYPE_CHECKING:
    from ..agent import Agent


class TcpConnection:
    """
    TCP connection wrapper for the remote agent protocol.
    
    The protocol uses length-prefixed JSON messages:
    - 4-byte big-endian unsigned length L
    - L bytes of UTF-8 JSON text
    """
    
    def __init__(self, sock: socket.socket):
        self._socket = sock
        self._socket.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
    
    def read_exact(self, n: int) -> bytes:
        """Read exactly n bytes from the socket."""
        data = b""
        while len(data) < n:
            chunk = self._socket.recv(n - len(data))
            if not chunk:
                raise ConnectionError("Connection closed by peer")
            data += chunk
        return data
    
    def write_exact(self, data: bytes) -> None:
        """Write all bytes to the socket."""
        self._socket.sendall(data)
    
    def read_message(self) -> Dict[str, Any]:
        """Read a length-prefixed JSON message from the socket."""
        # Read 4-byte big-endian length prefix
        length_bytes = self.read_exact(4)
        length = struct.unpack(">I", length_bytes)[0]
        
        # Read JSON payload
        payload = self.read_exact(length)
        
        # Parse JSON
        return json.loads(payload.decode("utf-8"))
    
    def write_message(self, msg: Dict[str, Any]) -> None:
        """Write a length-prefixed JSON message to the socket."""
        payload = json.dumps(msg).encode("utf-8")
        length = len(payload)
        
        # Write 4-byte big-endian length prefix
        length_bytes = struct.pack(">I", length)
        
        self.write_exact(length_bytes)
        self.write_exact(payload)
    
    def is_open(self) -> bool:
        """Check if the connection is still open."""
        return self._socket.fileno() != -1
    
    def close(self) -> None:
        """Close the connection."""
        try:
            self._socket.shutdown(socket.SHUT_RDWR)
        except OSError:
            pass
        self._socket.close()


class RemoteDryRunService(DryRunService):
    """
    DryRunService implementation that uses the TCP connection
    to forward dry-run requests to the engine.
    """
    
    def __init__(self, conn: TcpConnection):
        self._conn = conn
    
    def try_action(self, obs: Observation, action: Action) -> Optional[Observation]:
        """
        Simulate taking an action from a given observation.
        
        Sends a dryrun_request to the engine and waits for dryrun_response.
        """
        # Build dryrun_request message
        request = {
            "type": "dryrun_request",
            "observation": obs.to_json(),
            "action": action.to_json()
        }
        
        # Send request
        self._conn.write_message(request)
        
        # Wait for response (blocking)
        response = self._conn.read_message()
        
        if response.get("type") != "dryrun_response":
            raise RuntimeError(f"Expected dryrun_response, got: {response.get('type')}")
        
        # Parse response
        obs_json = response.get("observation")
        if obs_json is None:
            return None
        
        return Observation.from_json(obs_json)


class AgentServer:
    """
    TCP server for the remote agent.
    Listens on a port and handles connections from the engine.
    """
    
    DEFAULT_PORT = 54321
    
    def __init__(self, port: int = DEFAULT_PORT):
        self._port = port
        self._running = False
        self._server_socket: Optional[socket.socket] = None
    
    def run(self, agent: "Agent") -> None:
        """
        Run the server. Blocks until the server is stopped or an error occurs.
        
        Args:
            agent: The agent instance to use for decision-making
        """
        self._server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self._server_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        self._server_socket.bind(("127.0.0.1", self._port))
        self._server_socket.listen(1)
        
        print(f"[Agent] Server listening on 127.0.0.1:{self._port}")
        
        self._running = True
        
        while self._running:
            try:
                # Accept a connection (blocking)
                client_socket, addr = self._server_socket.accept()
                print("[Agent] Engine connected")
                
                # Handle the connection (one episode per connection)
                self._handle_connection(client_socket, agent)
                
                print("[Agent] Episode ended, waiting for next connection...")
                
            except OSError as e:
                if self._running:
                    print(f"[Agent] Accept error: {e}")
                break
            except Exception as e:
                print(f"[Agent] Error: {e}")
    
    def stop(self) -> None:
        """Stop the server."""
        self._running = False
        if self._server_socket:
            try:
                self._server_socket.close()
            except OSError:
                pass
    
    def _handle_connection(self, client_socket: socket.socket, agent: "Agent") -> None:
        """Handle a single client connection (one episode)."""
        conn = TcpConnection(client_socket)
        dryrun = RemoteDryRunService(conn)
        
        try:
            while conn.is_open():
                msg = conn.read_message()
                msg_type = msg.get("type")
                
                if msg_type == "init_episode":
                    # Parse init_episode message
                    mission = Mission.from_json(msg["mission"])
                    action_space = ActionSpace.from_json(msg["action_space"])
                    init_obs = Observation.from_json(msg["observation"])
                    
                    print("[Agent] Received init_episode, initializing...")
                    
                    # Initialize the agent
                    agent.init_episode(mission, action_space, init_obs, dryrun)
                    
                    # Send init_success
                    conn.write_message({"type": "init_success"})
                    
                    print("[Agent] Initialization complete, ready to act")
                
                elif msg_type == "observation":
                    # Parse observation
                    obs = Observation.from_json(msg["observation"])
                    
                    # Get action from agent
                    action = agent.act(obs)
                    
                    # Send action
                    conn.write_message({
                        "type": "action",
                        "action": action.to_json()
                    })
                
                else:
                    print(f"[Agent] Unknown message type: {msg_type}")
        
        except ConnectionError as e:
            print(f"[Agent] Connection ended: {e}")
        except Exception as e:
            print(f"[Agent] Error during handling: {e}")
        finally:
            conn.close()
