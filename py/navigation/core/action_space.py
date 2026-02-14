"""
Action space structures for the navigation module.
"""

from dataclasses import dataclass, field
from typing import List, Dict, Any

from .types import f64, i32


@dataclass
class ThrustDetails:
    """Details for thrust action fuel costs."""
    fuel_costs: List[f64] = field(default_factory=list)


@dataclass
class ThrustDescriptor:
    """
    Descriptor for thrust actions.
    
    Attributes:
        angles: List of available thrust angles (radians)
        magnitudes: List of available thrust magnitudes
        details: Fuel cost details for each magnitude
    """
    angles: List[f64] = field(default_factory=list)
    magnitudes: List[f64] = field(default_factory=list)
    details: ThrustDetails = field(default_factory=ThrustDetails)
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "ThrustDescriptor":
        """Create from JSON dict."""
        return cls(
            angles=data.get("angles", []),
            magnitudes=data.get("magnitudes", []),
            details=ThrustDetails(
                fuel_costs=data.get("details", {}).get("fuel_costs", [])
            )
        )


@dataclass
class WaitDescriptor:
    """Descriptor for wait actions (no parameters needed)."""
    pass
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "WaitDescriptor":
        """Create from JSON dict."""
        return cls()


@dataclass
class LandDetails:
    """Details for land action constraints."""
    max_distance: f64 = 0.0
    max_velocity: f64 = 0.0
    fuel_cost: f64 = 0.0


@dataclass
class LandDescriptor:
    """
    Descriptor for land actions.
    
    Attributes:
        landable_planets: List of planet IDs that can be landed on
        details: Constraints for landing (max distance, velocity, fuel cost)
    """
    landable_planets: List[i32] = field(default_factory=list)
    details: LandDetails = field(default_factory=LandDetails)
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "LandDescriptor":
        """Create from JSON dict."""
        details_data = data.get("details", {})
        return cls(
            landable_planets=data.get("landable_planets", []),
            details=LandDetails(
                max_distance=details_data.get("max_distance", 0.0),
                max_velocity=details_data.get("max_velocity", 0.0),
                fuel_cost=details_data.get("fuel_cost", 0.0)
            )
        )


@dataclass
class TakeoffDetails:
    """Details for takeoff action."""
    detach_diff: List[f64] = field(default_factory=lambda: [0.0, 0.0])
    fuel_cost: f64 = 0.0


@dataclass
class TakeoffDescriptor:
    """
    Descriptor for takeoff actions.
    
    Attributes:
        details: Takeoff parameters (detach position diff, fuel cost)
    """
    details: TakeoffDetails = field(default_factory=TakeoffDetails)
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "TakeoffDescriptor":
        """Create from JSON dict."""
        details_data = data.get("details", {})
        return cls(
            details=TakeoffDetails(
                detach_diff=details_data.get("detach_diff", [0.0, 0.0]),
                fuel_cost=details_data.get("fuel_cost", 0.0)
            )
        )


@dataclass
class CollectDetails:
    """Details for collect action constraints."""
    max_distance: f64 = 0.0


@dataclass
class CollectDescriptor:
    """
    Descriptor for collect actions.
    
    Attributes:
        collectibles: List of artifact IDs that can be collected
        details: Constraints for collection (max distance)
    """
    collectibles: List[i32] = field(default_factory=list)
    details: CollectDetails = field(default_factory=CollectDetails)
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "CollectDescriptor":
        """Create from JSON dict."""
        details_data = data.get("details", {})
        return cls(
            collectibles=data.get("collectibles", []),
            details=CollectDetails(
                max_distance=details_data.get("max_distance", 0.0)
            )
        )


@dataclass
class ActionSpace:
    """
    Action space: describes all legal actions and how to interpret action parameters.
    
    Attributes:
        tick_duration: Duration of one simulation tick
        thrust: Thrust action descriptor
        wait: Wait action descriptor
        land: Land action descriptor
        takeoff: Takeoff action descriptor
        collect: Collect action descriptor
    """
    tick_duration: f64 = 1.0
    thrust: ThrustDescriptor = field(default_factory=ThrustDescriptor)
    wait: WaitDescriptor = field(default_factory=WaitDescriptor)
    land: LandDescriptor = field(default_factory=LandDescriptor)
    takeoff: TakeoffDescriptor = field(default_factory=TakeoffDescriptor)
    collect: CollectDescriptor = field(default_factory=CollectDescriptor)
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "ActionSpace":
        """Create from JSON dict."""
        return cls(
            tick_duration=data.get("tick_duration", 1.0),
            thrust=ThrustDescriptor.from_json(data.get("thrust", {})),
            wait=WaitDescriptor.from_json(data.get("wait", {})),
            land=LandDescriptor.from_json(data.get("land", {})),
            takeoff=TakeoffDescriptor.from_json(data.get("takeoff", {})),
            collect=CollectDescriptor.from_json(data.get("collect", {}))
        )
