"""
Core module for the Interstellar Intelligence navigation framework.

This module provides the infrastructure for communicating with the engine.
"""

from .types import u8, u16, u32, u64, i8, i16, i32, i64, f32, f64, byte, usize, isize
from .action import Action, ActionType
from .action_space import (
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
)
from .observation import (
    Observation,
    Spaceship,
    SpaceshipMode,
    MissionState,
    Universe,
    CelestialBody,
    Artifact,
    Wormhole,
)
from .mission import Mission
from .dryrun import DryRunService
from .server import AgentServer, TcpConnection, RemoteDryRunService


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
    # Server
    "AgentServer",
    "TcpConnection",
    "RemoteDryRunService",
]
