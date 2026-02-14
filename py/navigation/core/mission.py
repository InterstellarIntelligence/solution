"""
Mission structures for the navigation module.
"""

from dataclasses import dataclass
from typing import Dict, Any

from .types import i32, u32, f64


@dataclass
class Mission:
    """
    Mission specification.
    
    Attributes:
        max_time: Maximum time allowed for the mission
        required_artifacts: Number of artifacts that must be collected
        target_planet: ID of the planet to reach at the end
    """
    max_time: f64 = 0.0
    required_artifacts: u32 = 0
    target_planet: i32 = 0
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "Mission":
        """Create from JSON dict."""
        return cls(
            max_time=data.get("max_time", 0.0),
            required_artifacts=data.get("required_artifacts", 0),
            target_planet=data.get("target_planet", 0)
        )
    
    def to_json(self) -> Dict[str, Any]:
        """Convert to JSON-serializable dict."""
        return {
            "max_time": self.max_time,
            "required_artifacts": self.required_artifacts,
            "target_planet": self.target_planet
        }
