"""
Dry-run service for testing actions without affecting the real episode.
"""

from abc import ABC, abstractmethod
from typing import Optional, TYPE_CHECKING

if TYPE_CHECKING:
    from .observation import Observation
    from .action import Action


class DryRunService(ABC):
    """
    Abstract base class for dry-run services.
    
    A dry-run service allows the agent to test actions without
    affecting the actual episode state. This is useful for planning
    and lookahead search.
    """
    
    @abstractmethod
    def try_action(self, obs: "Observation", action: "Action") -> Optional["Observation"]:
        """
        Simulate taking an action from a given observation.
        
        Args:
            obs: The observation to simulate from (usually the last received observation)
            action: The action to simulate
            
        Returns:
            The resulting observation if the action is valid, None if invalid/impossible.
            
        Note:
            Multiple dry-runs count against the per-step time budget (180ms by default).
        """
        pass
