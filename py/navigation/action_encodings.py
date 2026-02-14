from enum import Enum
from dataclasses import dataclass
from typing import List

# ----------------------------------------------------------------
# DO NOT MODIFY THE ENUMERATION OR DATACLASS DEFINITIONS BELOW
# ONLY IMPLEMENT THE "encode_action" AND "decode_action" FUNCTIONS
# ----------------------------------------------------------------

class ActionType(Enum):
    """Enumeration of possible action types."""
    Wait = "Wait"
    Thrust = "Thrust"
    Land = "Land"
    Takeoff = "Takeoff"


@dataclass
class Parameter:
    """Parameter dimension: number of discrete values for a single action parameter.
    
    Attributes:
        size: Cardinality of parameter domain, size ∈ ℕ⁺
    """
    size: int


@dataclass
class ActionDescrypter:
    """Action descriptor: defines an action type with its parameter structure.
    
    Attributes:
        type: Action type identifier
        params: Parameter descriptors; params[i].size defines range [0, params[i].size)
    """
    type: ActionType
    params: List[Parameter]


@dataclass
class ActionSpace:
    """Action space: collection of all possible action descriptors.
    
    Defines the entire discrete action space for the environment.
    """
    actions: List[ActionDescrypter]


@dataclass
class Action:
    """Concrete action instance with specific parameter values.
    
    Invariant:
        params[i] ∈ [0, descriptor.params[i].size) for corresponding descriptor
    """
    type: ActionType
    params: List[int]

# ----------------------------------------------------------------
# IMPLEMENT THE FUNCTIONS BELOW
# ----------------------------------------------------------------

def size(descr: ActionDescrypter) -> int:
    """Calculate the number of distinct actions for a given descriptor."""
    total = 1
    for param in descr.params:
        total *= param.size
    return total

def encode(act: Action, descr: ActionDescrypter) -> int:
    """Encode an action instance to a unique integer code based on its descriptor."""
    x = 0
    
    n = len(descr.params)
    for j in range(n - 1, -1, -1):
        x = x * descr.params[j].size + act.params[j]
        
    return x

def decode(x: int, descr: ActionDescrypter) -> Action:
    """Decode an integer code back to an action instance based on its descriptor."""
    params = []
    
    n = len(descr.params)
    for j in range(n):
        params.append(x % descr.params[j].size)
        x //= descr.params[j].size
    
    return Action(descr.type, params)

def off(i: int, space: ActionSpace) -> int:
    """Calculate the offset for the i-th action type in the action space."""
    offset = 0
    for j in range(i):
        offset += size(space.actions[j])
    return offset

def locate(act_or_code: Action | int, space: ActionSpace) -> int:
    """Locate the index of the descriptor"""
    if isinstance(act_or_code, Action):
        act: Action = act_or_code
        for i, descr in enumerate(space.actions):
            if act.type == descr.type: return i
    else:
        code: int = act_or_code
        offset = 0
        for i, descr in enumerate(space.actions):
            act_size = size(descr)
            if code < offset + act_size:
                return i
            offset += act_size
            
    return -1  # fallback, should not occur if input is valid

def encode_action(act: Action, space: ActionSpace) -> int:
    """Encode action to unique integer."""
    i = locate(act, space)
    descr = space.actions[i]
    
    return off(i, space) + encode(act, descr)


def decode_action(code: int, space: ActionSpace) -> Action:
    """Decode integer to action via inverse of encode_action."""
    i = locate(code, space)
    descr = space.actions[i]
    
    return decode(code - off(i, space), descr)