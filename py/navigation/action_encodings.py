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

def encode_action(act: Action, space: ActionSpace) -> int:
    """Encode action to unique integer.
    
    Pre:
        act.type ∈ {d.type | d ∈ space.actions}
        act.params[i] ∈ [0, d.params[i].size) where d is act's descriptor
    
    Post:
        Returns unique code ∈ [0, N) where N = Σ ∏ d.params[j].size
        Bijective mapping: distinct actions → distinct codes
    
    Args:
        act: The action to encode (guaranteed valid)
        space: The action space specification
        
    Returns:
        Unique integer encoding of the action
    """


def decode_action(code: int, space: ActionSpace) -> Action:
    """Decode integer to action via inverse of encode_action.
    
    Pre:
        code ∈ [0, N) where N = Σ ∏ d.params[j].size for d ∈ space.actions
    
    Post:
        Returns Action a such that encode_action(a, space) = code
        Inverse mapping: code → unique action
    
    Args:
        code: The encoded action code (guaranteed valid)
        space: The action space specification
        
    Returns:
        The decoded Action object
    """