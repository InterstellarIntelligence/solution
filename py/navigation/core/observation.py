"""
Observation structures for the navigation module.
"""

from dataclasses import dataclass, field
from typing import List, Dict, Any

from .types import f64, i32, u8


class SpaceshipMode:
    """Spaceship mode constants."""
    FreeFlight = 1
    Landed = 2


@dataclass
class Spaceship:
    """
    Spaceship state.
    
    Attributes:
        mode: 1 = FreeFlight, 2 = Landed
        x, y: Position in current universe
        vx, vy: Velocity in current universe
        planet_id: ID of landed planet (valid when mode == Landed)
        fuel: Current fuel level
    """
    mode: u8 = SpaceshipMode.FreeFlight
    x: f64 = 0.0
    y: f64 = 0.0
    vx: f64 = 0.0
    vy: f64 = 0.0
    planet_id: i32 = -1
    fuel: f64 = 0.0
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "Spaceship":
        """Create from JSON dict."""
        return cls(
            mode=data.get("mode", SpaceshipMode.FreeFlight),
            x=data.get("x", 0.0),
            y=data.get("y", 0.0),
            vx=data.get("vx", 0.0),
            vy=data.get("vy", 0.0),
            planet_id=data.get("planet_id", -1),
            fuel=data.get("fuel", 0.0)
        )
    
    def to_json(self) -> Dict[str, Any]:
        """Convert to JSON-serializable dict."""
        return {
            "mode": self.mode,
            "x": self.x,
            "y": self.y,
            "vx": self.vx,
            "vy": self.vy,
            "planet_id": self.planet_id,
            "fuel": self.fuel
        }


@dataclass
class MissionState:
    """
    Current mission progress state.
    
    Attributes:
        artifacts_collected: List of collected artifact IDs
        planets_visited: List of visited planet IDs
    """
    artifacts_collected: List[i32] = field(default_factory=list)
    planets_visited: List[i32] = field(default_factory=list)
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "MissionState":
        """Create from JSON dict."""
        return cls(
            artifacts_collected=data.get("artifacts_collected", []),
            planets_visited=data.get("planets_visited", [])
        )
    
    def to_json(self) -> Dict[str, Any]:
        """Convert to JSON-serializable dict."""
        return {
            "artifacts_collected": self.artifacts_collected,
            "planets_visited": self.planets_visited
        }


@dataclass
class Artifact:
    """
    An artifact in the universe.
    
    Attributes:
        id: Unique artifact identifier
        x, y: Position in the universe
    """
    id: i32 = 0
    x: f64 = 0.0
    y: f64 = 0.0
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "Artifact":
        """Create from JSON dict."""
        return cls(
            id=data.get("id", 0),
            x=data.get("x", 0.0),
            y=data.get("y", 0.0)
        )
    
    def to_json(self) -> Dict[str, Any]:
        """Convert to JSON-serializable dict."""
        return {
            "id": self.id,
            "x": self.x,
            "y": self.y
        }


@dataclass
class CelestialBody:
    """
    A celestial body (planet/star) in the universe.
    
    Attributes:
        id: Unique identifier
        x, y: Position in the universe
        vx, vy: Velocity in the universe
        mass: Mass (affects gravity)
        radius: Radius
    """
    id: i32 = 0
    x: f64 = 0.0
    y: f64 = 0.0
    vx: f64 = 0.0
    vy: f64 = 0.0
    mass: f64 = 0.0
    radius: f64 = 0.0
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "CelestialBody":
        """Create from JSON dict."""
        return cls(
            id=data.get("id", 0),
            x=data.get("x", 0.0),
            y=data.get("y", 0.0),
            vx=data.get("vx", 0.0),
            vy=data.get("vy", 0.0),
            mass=data.get("mass", 0.0),
            radius=data.get("radius", 0.0)
        )
    
    def to_json(self) -> Dict[str, Any]:
        """Convert to JSON-serializable dict."""
        return {
            "id": self.id,
            "x": self.x,
            "y": self.y,
            "vx": self.vx,
            "vy": self.vy,
            "mass": self.mass,
            "radius": self.radius
        }


@dataclass
class Universe:
    """
    A universe containing celestial bodies and artifacts.
    
    Attributes:
        universe_id: Universe identifier
        celestial_bodies: List of celestial bodies in this universe
        artifacts: List of artifacts in this universe
    """
    universe_id: i32 = 0
    celestial_bodies: List[CelestialBody] = field(default_factory=list)
    artifacts: List[Artifact] = field(default_factory=list)
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "Universe":
        """Create from JSON dict."""
        return cls(
            universe_id=data.get("universe_id", 0),
            celestial_bodies=[CelestialBody.from_json(p) for p in data.get("celestial_bodies", [])],
            artifacts=[Artifact.from_json(a) for a in data.get("artifacts", [])]
        )
    
    def to_json(self) -> Dict[str, Any]:
        """Convert to JSON-serializable dict."""
        return {
            "universe_id": self.universe_id,
            "celestial_bodies": [p.to_json() for p in self.celestial_bodies],
            "artifacts": [a.to_json() for a in self.artifacts]
        }


@dataclass
class Wormhole:
    """
    A wormhole connecting two universes.
    
    Attributes:
        id: Wormhole identifier
        uniA, uniB: Connected universe IDs
        r: Wormhole radius
        x1, y1: Position in universe A
        x2, y2: Position in universe B
        t1, t2: Time bounds (active from t1 to t2)
    """
    id: i32 = 0
    uniA: i32 = 0
    uniB: i32 = 0
    r: f64 = 0.0
    x1: f64 = 0.0
    y1: f64 = 0.0
    x2: f64 = 0.0
    y2: f64 = 0.0
    t1: f64 = 0.0
    t2: f64 = 0.0
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "Wormhole":
        """Create from JSON dict."""
        return cls(
            id=data.get("id", 0),
            uniA=data.get("uniA", 0),
            uniB=data.get("uniB", 0),
            r=data.get("r", 0.0),
            x1=data.get("x1", 0.0),
            y1=data.get("y1", 0.0),
            x2=data.get("x2", 0.0),
            y2=data.get("y2", 0.0),
            t1=data.get("t1", 0.0),
            t2=data.get("t2", 0.0)
        )
    
    def to_json(self) -> Dict[str, Any]:
        """Convert to JSON-serializable dict."""
        return {
            "id": self.id,
            "uniA": self.uniA,
            "uniB": self.uniB,
            "r": self.r,
            "x1": self.x1,
            "y1": self.y1,
            "x2": self.x2,
            "y2": self.y2,
            "t1": self.t1,
            "t2": self.t2
        }


@dataclass
class Observation:
    """
    Complete observation of the environment state.
    
    Attributes:
        time: Current simulation time
        current_universe_id: ID of the universe the spaceship is in
        ship: Spaceship state
        mission: Current mission progress
        universes: List of all universes
        wormholes: List of all wormholes
    """
    time: f64 = 0.0
    current_universe_id: i32 = 0
    ship: Spaceship = field(default_factory=Spaceship)
    mission: MissionState = field(default_factory=MissionState)
    universes: List[Universe] = field(default_factory=list)
    wormholes: List[Wormhole] = field(default_factory=list)
    
    @classmethod
    def from_json(cls, data: Dict[str, Any]) -> "Observation":
        """Create from JSON dict."""
        return cls(
            time=data.get("time", 0.0),
            current_universe_id=data.get("current_universe_id", 0),
            ship=Spaceship.from_json(data.get("spaceship", {})),
            mission=MissionState.from_json(data.get("mission", {})),
            universes=[Universe.from_json(u) for u in data.get("universes", [])],
            wormholes=[Wormhole.from_json(w) for w in data.get("wormholes", [])]
        )
    
    def to_json(self) -> Dict[str, Any]:
        """Convert to JSON-serializable dict."""
        return {
            "time": self.time,
            "current_universe_id": self.current_universe_id,
            "spaceship": self.ship.to_json(),
            "mission": self.mission.to_json(),
            "universes": [u.to_json() for u in self.universes],
            "wormholes": [w.to_json() for w in self.wormholes]
        }
