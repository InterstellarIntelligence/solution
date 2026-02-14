"""
Action types and structures for the navigation module.
"""

from dataclasses import dataclass
from enum import IntEnum
from typing import Dict, Any

from .types import u8


class ActionType(IntEnum):
    """Enumeration of possible action types."""
    Wait = 0
    Thrust = 1
    Land = 2
    Takeoff = 3
    Collect = 4


@dataclass
class Action:
    """
    Concrete action instance with specific parameter values.
    
    Actions are sent to the engine in this compact format:
    - type: integer encoding the action type (0-4)
    - p0, p1, p2: small integer parameters whose meaning depends on type
    
    Parameter meanings by action type:
    - Wait:    p0=0, p1=0, p2=0
    - Thrust:  p0=angle_index, p1=magnitude_index, p2=0
    - Land:    p0=landable_planet_index, p1=0, p2=0
    - Takeoff: p0=0, p1=0, p2=0
    - Collect: p0=collectible_index, p1=0, p2=0
    """
    type: ActionType
    p0: u8 = 0
    p1: u8 = 0
    p2: u8 = 0
    
    def to_json(self) -> Dict[str, Any]:
        """Convert action to JSON-serializable dict."""
        return {
            "type": int(self.type),
            "p0": self.p0,
            "p1": self.p1,
            "p2": self.p2
        }
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "Action":
        """Create action from JSON dict."""
        return cls(
            type=ActionType(data["type"]),
            p0=data["p0"],
            p1=data["p1"],
            p2=data["p2"]
        )
    
    @classmethod
    def wait(cls) -> "Action":
        """Create a Wait action."""
        return cls(type=ActionType.Wait)
    
    @classmethod
    def thrust(cls, angle_index: int, magnitude_index: int) -> "Action":
        """Create a Thrust action with given angle and magnitude indices."""
        return cls(type=ActionType.Thrust, p0=angle_index, p1=magnitude_index)
    
    @classmethod
    def land(cls, planet_index: int) -> "Action":
        """Create a Land action for the given landable planet index."""
        return cls(type=ActionType.Land, p0=planet_index)
    
    @classmethod
    def takeoff(cls) -> "Action":
        """Create a Takeoff action."""
        return cls(type=ActionType.Takeoff)
    
    @classmethod
    def collect(cls, collectible_index: int) -> "Action":
        """Create a Collect action for the given collectible index."""
        return cls(type=ActionType.Collect, p0=collectible_index)
