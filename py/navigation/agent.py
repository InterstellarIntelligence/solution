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


class Agent:
    """
    Agent class for making decisions in the Interstellar Intelligence environment.
    
    Implement your navigation logic by modifying the init_episode and act methods.
    """
    
    def __init__(self):
        """Initialize the agent (called once when the server starts)."""
        self._mission: Mission = None
        self._action_space: ActionSpace = None
        self._dryrun: DryRunService = None
    
    def init_episode(
        self,
        mission: Mission,
        action_space: ActionSpace,
        init_obs: Observation,
        dryrun: DryRunService
    ) -> None:
        """
        Initialize the agent for a new episode.
        
        Called once at the start of each episode with the mission specification,
        action space, initial observation, and dry-run service.
        
        Args:
            mission: The mission specification (objectives)
            action_space: Description of all available actions
            init_obs: The initial observation at time step 0
            dryrun: Service for testing actions without affecting the episode
        """
        self._mission = mission
        self._action_space = action_space
        self._dryrun = dryrun
        
        # TODO: Implement your initialization logic here
        # Example: Parse mission objectives, build a plan, etc.
        pass
    
    def act(self, obs: Observation) -> Action:
        """
        Decide on an action given the current observation.
        
        Called once per environment step. Must return an action within the
        per-step time limit (180ms by default, including any dry-run calls).
        
        Args:
            obs: The current observation of the environment
            
        Returns:
            The action to take this step
        """
        # TODO: Implement your decision-making logic here
        # Example: Use obs and self._mission to decide what to do
        
        # Default: just wait
        return Action.wait()
