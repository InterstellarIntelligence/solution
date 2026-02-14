"""
Agent class for the navigation module.

Implement your agent logic by modifying the init_episode and act methods.
"""

from .core import (
    Mission,
    Observation,
    ActionSpace,
    Action,
    DryRunService,
)

from .core.types import *

from dataclasses import dataclass
from collections import deque
from typing import (Callable, Dict, Tuple, Optional, List)

@dataclass(frozen=True)
class S:
    u: i32
    x: Tuple[f64, f64]
    v: Tuple[f64, f64]
    f: f64
    t: f64
    A: u64
    l: bool

class ArtifactMapper:
    def __init__(M, artifact_ids: List[int]):
        M.id_to_bit = {id: i for i, id in enumerate(artifact_ids)}
        M.bit_to_id = {i: id for i, id in enumerate(artifact_ids)}
        
    def map(M, id: int | List[int]) -> int:
        if isinstance(id, int):
            return 1 << M.id_to_bit[id]
        else:
            bitmask = 0
            for i in id:
                bitmask |= 1 << M.id_to_bit[i]
            return bitmask
        

def create_state(
    obs: Observation, 
    mission: Mission, 
    artifact_mapper: ArtifactMapper
) -> S:
    u = obs.current_universe_id
    x = (obs.ship.x, obs.ship.y)
    v = (obs.ship.vx, obs.ship.vy)
    f = obs.ship.fuel
    t = obs.time
    A = artifact_mapper.map(obs.mission.artifacts_collected)
    l = obs.ship.mode == 0x02 and obs.ship.planet_id == mission.target_planet
    
    return S(u, x, v, f, t, A, l)

        
LookUpTable = Dict[S, Action]

def list_actions(action_space: ActionSpace) -> List[Action]:
    actions = []
    
    # 1. Wait
    actions.append(Action.wait())
    
    # 2. Thrust
    m, n = len(action_space.thrust.angles), len(action_space.thrust.magnitudes)
    for i in range(m):
        for j in range(n):
            actions.append(Action.thrust(i, j))
        
    # 3. Land
    m = len(action_space.land.landable_planets)
    for i in range(m):
        actions.append(Action.land(i))
        
    # 4. Takeoff
    actions.append(Action.takeoff())
    
    # 5. Collect
    m = len(action_space.collect.collectibles)
    for i in range(m):
        actions.append(Action.collect(i))
        
    return actions


P_Table = dict[S, tuple[S, Action]]

def bfs(
    o0: Observation,
    actions: List[Action],
    dryrun: DryRunService,
    mission: Mission,
    mapper: ArtifactMapper,
    is_goal: Callable[[S], bool]
) -> Tuple[P_Table, S | None]:
    
    q = deque([o0])
    parent = {}
    end_state = None
    
    while q:
        o = q[0]
        s = create_state(o, mission, mapper)
        
        if is_goal(s):
            end_state = s
            break
        
        for a in actions:
            next_o = dryrun.try_action(o, a)
            if next_o is None: continue
            
            next_s = create_state(next_o, mission, mapper)
            if next_s in parent: continue
            
            parent[next_s] = (s, a)
            q.append(next_o)
            
        q.popleft()
        
    return parent, end_state

def construct_lookup(parent: P_Table, end_state: S) -> LookUpTable:
    lookup = {}
    s = end_state
    
    while s in parent:
        prev_s, a = parent[s]
        lookup[prev_s] = a
        s = prev_s
        
    return lookup

class Agent:
    def __init__(A):
        """Initialize the agent (called once when the server starts)."""
        A._mission: Mission = None
        A._action_space: ActionSpace = None
        A._dryrun: DryRunService = None
        
    
    def init_episode(
        A,
        mission: Mission,
        action_space: ActionSpace,
        init_obs: Observation,
        dryrun: DryRunService
    ) -> None:
        
        A._mission = mission
        A._action_space = action_space
        A._dryrun = dryrun
        
        A._mapper = ArtifactMapper(action_space.collect.collectibles)
        A._actions = list_actions(action_space)
        
        is_goal = lambda s: s.l and s.A.bit_count() >= mission.required_artifacts
        
        parent, end = bfs(
            init_obs,
            A._actions,
            dryrun,
            mission,
            A._mapper,
            is_goal
        )
        
        if end is None:
            A._lookup = {}
            return
            
        A._lookup = construct_lookup(parent, end)
    
    def act(A, obs: Observation) -> Action:
        s = create_state(obs, A._mission, A._mapper)
        return A._lookup.get(s, Action.wait())
