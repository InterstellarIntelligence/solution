#!/usr/bin/env python3
"""
Main entry point for the remote agent.

Run this script to start the agent server that communicates with the engine.
"""

import os
import sys
import signal
from pathlib import Path

# Script is in .internal/, project root is parent
INTERNAL_DIR = Path(__file__).resolve().parent
PROJECT_ROOT = INTERNAL_DIR.parent

# Ensure we're running from .internal directory
os.chdir(INTERNAL_DIR)

# Add the project root to the path so we can import navigation
sys.path.insert(0, str(PROJECT_ROOT))

from navigation.core import AgentServer
from navigation.agent import Agent


def main():
    """Main entry point for the agent server."""
    # Parse optional port argument
    port = AgentServer.DEFAULT_PORT
    
    if len(sys.argv) >= 2:
        try:
            port = int(sys.argv[1])
            if port < 1 or port > 65535:
                print(f"Invalid port number: {port}", file=sys.stderr)
                sys.exit(1)
        except ValueError:
            print(f"Invalid port argument: {sys.argv[1]}", file=sys.stderr)
            sys.exit(1)
    
    # Create server and agent
    server = AgentServer(port)
    agent = Agent()
    
    # Set up signal handlers for graceful shutdown
    def signal_handler(signum, frame):
        print(f"\n[Agent] Received signal {signum}, shutting down...")
        server.stop()
        sys.exit(0)
    
    signal.signal(signal.SIGINT, signal_handler)
    signal.signal(signal.SIGTERM, signal_handler)
    
    # Run the server
    try:
        server.run(agent)
    except Exception as e:
        print(f"[Agent] Fatal error: {e}", file=sys.stderr)
        sys.exit(1)


if __name__ == "__main__":
    main()
