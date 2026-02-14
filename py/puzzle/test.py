import pytest
import json
import os
import glob
from resonance_puzzle import (
    Puzzle, AllDifferent, Equality, Adjacent, Greater, Parity, solve_puzzle
)

def create_constraint(j):
    ctype = j["type"]
    if ctype == "AllDifferent":
        return AllDifferent(j["crystals"])
    elif ctype == "Equality":
        return Equality(j["crystals"], float(j["value"]))
    elif ctype == "Adjacent":
        return Adjacent(j["a"], j["b"])
    elif ctype == "Greater":
        return Greater(j["a"], j["b"])
    elif ctype == "Parity":
        return Parity(j["c"], j["is_even"])
    raise ValueError(f"Unknown constraint type: {ctype}")

def load_puzzle_data(filepath):
    with open(filepath, 'r') as f:
        data = json.load(f)
    
    constraints = [create_constraint(c) for c in data["constraints"]]
    puzzle = Puzzle(
        crystals=data["crystals"],
        domain=[float(d) for d in data["domain"]],
        constraints=constraints
    )
    expected_solution = data.get("expected_solution", True)
    return puzzle, expected_solution

# Discover all test files in the shared tests directory
def get_test_files():
    files = []
    # Search in multiple possible locations (similar to C++ version)
    search_paths = [
        "test_puzzle", "../test_puzzle", "../../test_puzzle",
        "tests", "../tests", "../../tests"
    ]
    
    # First, try searching from current working directory
    cwd = os.getcwd()
    for path in search_paths:
        test_dir = os.path.join(cwd, path)
        if os.path.exists(test_dir) and os.path.isdir(test_dir):
            json_files = glob.glob(os.path.join(test_dir, "*.json"))
            files.extend(json_files)
            if files:  # Return first non-empty directory found
                return files
    
    # Fallback: search relative to test file location
    for path in search_paths:
        test_dir = os.path.join(os.path.dirname(__file__), path)
        if os.path.exists(test_dir) and os.path.isdir(test_dir):
            json_files = glob.glob(os.path.join(test_dir, "*.json"))
            files.extend(json_files)
            if files:  # Return first non-empty directory found
                return files
    
    return files

test_files = get_test_files()

@pytest.mark.parametrize("filepath", test_files, ids=lambda x: os.path.basename(x))
def test_solve_and_verify(filepath):
    puzzle, expected_solution = load_puzzle_data(filepath)
    result = solve_puzzle(puzzle)
    
    solved = result is not None
    
    assert solved == expected_solution, (
        f"Puzzle {os.path.basename(filepath)} failure!\n"
        f"Expected Solvable: {expected_solution}, Actual Solved: {solved}"
    )
    
    if solved:
        assert puzzle.is_complete(result), "Result is incomplete!"
        assert puzzle.is_consistent(result), "Result is inconsistent with constraints!"
