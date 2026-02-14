"""
Navigation module for the Interstellar Intelligence competition.

This module provides the agent framework for navigating a spaceship
through multiple universes, collecting artifacts, and visiting planets.
"""

# Re-export core types for convenience
from .core import (
    # Types
    u8, u16, u32, u64,
    i8, i16, i32, i64,
    f32, f64,
    byte, usize, isize,
    # Action
    Action,
    ActionType,
    # Action Space
    ActionSpace,
    ThrustDescriptor,
    ThrustDetails,
    WaitDescriptor,
    LandDescriptor,
    LandDetails,
    TakeoffDescriptor,
    TakeoffDetails,
    CollectDescriptor,
    CollectDetails,
    # Observation
    Observation,
    Spaceship,
    SpaceshipMode,
    MissionState,
    Universe,
    CelestialBody,
    Artifact,
    Wormhole,
    # Mission
    Mission,
    # Dry-run
    DryRunService,
    # Server
    AgentServer,
    TcpConnection,
    RemoteDryRunService,
)

# Import Agent from local module
from .agent import Agent


__all__ = [
    # Types
    "u8", "u16", "u32", "u64",
    "i8", "i16", "i32", "i64",
    "f32", "f64",
    "byte", "usize", "isize",
    # Action
    "Action",
    "ActionType",
    # Action Space
    "ActionSpace",
    "ThrustDescriptor",
    "ThrustDetails",
    "WaitDescriptor",
    "LandDescriptor",
    "LandDetails",
    "TakeoffDescriptor",
    "TakeoffDetails",
    "CollectDescriptor",
    "CollectDetails",
    # Observation
    "Observation",
    "Spaceship",
    "SpaceshipMode",
    "MissionState",
    "Universe",
    "CelestialBody",
    "Artifact",
    "Wormhole",
    # Mission
    "Mission",
    # Dry-run
    "DryRunService",
    # Agent
    "Agent",
    # Server
    "AgentServer",
    "TcpConnection",
    "RemoteDryRunService",
]
