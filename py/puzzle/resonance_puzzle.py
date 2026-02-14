from abc import ABC, abstractmethod
from typing import Dict, List, Optional, Union, Set
import math

# --------------------------------------------
# DO NOT MODIFY THE CLASS DEFINITIONS BELOW
# ONLY IMPLEMENT THE "solve_puzzle" FUNCTION
# --------------------------------------------

Crystal = str
Assignment = Dict[Crystal, float]

class Constraint(ABC):
    """
    Constraint base class.
    """
    @abstractmethod
    def can_evaluate(self, assignment: Assignment) -> bool:
        """Checks if the constraint can be evaluated under the assignment."""
        pass

    @abstractmethod
    def is_satisfied(self, assignment: Assignment) -> bool:
        """Checks if the constraint is satisfied under the assignment.
        Precondition: can_evaluate(assignment) is True.
        """
        pass

class AllDifferent(Constraint):
    """
    Given a set (c1, c2, ..., cn) of crystals,
    for any assignment A, AllDifferent is satisfied
    iff A[c1], A[c2], ..., A[cn] are all defined and distinct.
    """
    def __init__(self, crystals: List[Crystal]):
        self.crystals = crystals

    def can_evaluate(self, assignment: Assignment) -> bool:
        return all(c in assignment for c in self.crystals)

    def is_satisfied(self, assignment: Assignment) -> bool:
        values = [assignment[c] for c in self.crystals]
        return len(set(values)) == len(values)

class Equality(Constraint):
    """
    Given a set (c1, c2, ..., cn) of crystals and a value v,
    for any assignment A, Equality is satisfied
    iff A[c1] = A[c2] = ... = A[cn] = v.
    """
    def __init__(self, crystals: List[Crystal], value: float):
        self.crystals = crystals
        self.value = value

    def can_evaluate(self, assignment: Assignment) -> bool:
        return all(c in assignment for c in self.crystals)

    def is_satisfied(self, assignment: Assignment) -> bool:
        return all(assignment[c] == self.value for c in self.crystals)

class Adjacent(Constraint):
    """
    Given two crystals a and b,
    for any assignment A, Adjacent is satisfied
    iff |A[a] - A[b]| = 1.0.
    """
    def __init__(self, a: Crystal, b: Crystal):
        self.a = a
        self.b = b

    def can_evaluate(self, assignment: Assignment) -> bool:
        return self.a in assignment and self.b in assignment

    def is_satisfied(self, assignment: Assignment) -> bool:
        return abs(assignment[self.a] - assignment[self.b]) == 1.0

class Greater(Constraint):
    """
    Given two crystals a and b,
    for any assignment A, Greater is satisfied
    iff A[a] > A[b].
    """
    def __init__(self, a: Crystal, b: Crystal):
        self.a = a
        self.b = b

    def can_evaluate(self, assignment: Assignment) -> bool:
        return self.a in assignment and self.b in assignment

    def is_satisfied(self, assignment: Assignment) -> bool:
        return assignment[self.a] > assignment[self.b]

class Parity(Constraint):
    """
    Given a crystal c and a boolean is_even,
    for any assignment A, Parity is satisfied
    iff A[c] is even if is_even is true,
    and A[c] is odd if is_even is false.
    """
    def __init__(self, c: Crystal, is_even: bool):
        self.c = c
        self.is_even = is_even

    def can_evaluate(self, assignment: Assignment) -> bool:
        return self.c in assignment

    def is_satisfied(self, assignment: Assignment) -> bool:
        val = assignment[self.c]
        if math.floor(val) != val:
            return False
        if self.is_even:
            return int(val) % 2 == 0
        else:
            return int(val) % 2 != 0

class Puzzle:
    """
    Puzzle class.
    """
    def __init__(self, crystals: List[Crystal], domain: List[float], constraints: List[Constraint]):
        self.crystals = crystals
        self.domain = domain
        self.constraints = constraints

    def is_complete(self, assignment: Assignment) -> bool:
        """If all crystals are assigned in assignment, return true."""
        return all(c in assignment for c in self.crystals)

    def is_consistent(self, assignment: Assignment) -> bool:
        """For all c in constraints,
        if c.can_evaluate(assignment) is true, then c.is_satisfied(assignment) is true."""
        for constraint in self.constraints:
            if constraint.can_evaluate(assignment):
                if not constraint.is_satisfied(assignment):
                    return False
        return True
    
# --------------------------------------------
# IMPLEMENT THE FUNCTION BELOW
# --------------------------------------------

def backtrack(A: Assignment, puzzle: Puzzle) -> Optional[Assignment]:
    """Backtracking search algorithm."""
    if puzzle.is_complete(A):
        return A

    unassigned = [c for c in puzzle.crystals if c not in A]
    c = unassigned[0]

    for value in puzzle.domain:
        A[c] = value
        
        if puzzle.is_consistent(A):
            result = backtrack(A, puzzle)
            if result is not None: return result
            
        del A[c]
        
    return None

def solve_puzzle(puzzle: Puzzle) -> Optional[Assignment]:
    """
    Solver function.
    """
    return backtrack({}, puzzle)
