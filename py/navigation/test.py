"""
Tests for the encodings module using pytest.
"""

import json
import pytest
from pathlib import Path
from .action_encodings import (
    ActionType, Parameter, ActionDescrypter, ActionSpace, Action,
    encode_action, decode_action
)


def string_to_action_type(type_str: str) -> ActionType:
    """Convert a string to an ActionType enum."""
    return ActionType(type_str)


def find_test_dir() -> Path:
    """Find the test directory by searching up the directory tree."""
    current = Path.cwd()
    
    for _ in range(4):
        if (current / "test").is_dir():
            return current / "test"
        if (current / "test_encodings").is_dir():
            return current / "test_encodings"
        if current.parent != current:
            current = current.parent
        else:
            break
    
    raise FileNotFoundError("Could not find test directory!")


def get_test_files():
    """Get all JSON test files from the test directory."""
    test_dir = find_test_dir()
    return sorted(test_dir.glob("*.json"))


@pytest.fixture
def test_files():
    """Fixture to provide test files."""
    return get_test_files()


def test_json_files_exist(test_files):
    """Verify that test files were found."""
    assert len(test_files) > 0, "No test files found!"


def load_test_data(test_file: Path):
    """Load and parse a test JSON file."""
    with open(test_file, 'r') as f:
        data = json.load(f)
    
    # Parse action space
    space = ActionSpace(actions=[])
    for desc_data in data["action_space"]:
        desc = ActionDescrypter(
            type=string_to_action_type(desc_data["type"]),
            params=[Parameter(size=p["size"]) for p in desc_data["params"]]
        )
        space.actions.append(desc)
    
    return data, space


@pytest.mark.parametrize("test_file", get_test_files())
def test_encoding_decoding(test_file):
    """Test encoding and decoding for each test file."""
    data, space = load_test_data(test_file)
    
    for test_case in data["test_cases"]:
        # Parse input action
        input_action = Action(
            type=string_to_action_type(test_case["action"]["type"]),
            params=test_case["action"]["params"]
        )
        
        expected_code = test_case["expected_id"]
        
        # Test encoding
        actual_code = encode_action(input_action, space)
        assert actual_code == expected_code, (
            f"Failed encoding in {test_file.name} for action type {test_case['action']['type']}"
        )
        
        # Test decoding
        decoded = decode_action(expected_code, space)
        assert decoded.type == input_action.type, (
            f"Type mismatch in {test_file.name}: expected {input_action.type}, got {decoded.type}"
        )
        assert len(decoded.params) == len(input_action.params), (
            f"Param count mismatch in {test_file.name}"
        )
        for i, (decoded_param, expected_param) in enumerate(zip(decoded.params, input_action.params)):
            assert decoded_param == expected_param, (
                f"Param mismatch at index {i} in {test_file.name}"
            )
