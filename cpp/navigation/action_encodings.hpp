#pragma once

#include <vector>

// -------------------------------------------
// YOU SHOULD NOT MODIFY ANYTHING IN THIS FILE
// -------------------------------------------

namespace encodings {

// -------------------------------------------
// Relevant structures and enumerations
// -------------------------------------------

enum class ActionType {
    Wait,
    Thrust,
    Land, 
    Takeoff
};

/// Parameter dimension: number of discrete values for a single action parameter.
/// Size ∈ ℕ⁺ represents the cardinality of the parameter's domain.
struct Parameter {
    size_t size;
};

/// Action descriptor: defines an action type with its parameter structure.
/// params[i].size defines the range [0, params[i].size) for the i-th parameter.
struct ActionDescrypter {
    ActionType type;
    std::vector<Parameter> params;
};

/// Action space: collection of all possible action descriptors.
/// Defines the entire discrete action space for the environment.
struct ActionSpace {
    std::vector<ActionDescrypter> actions;
};

/// Concrete action instance with specific parameter values.
/// Pre: params[i] ∈ [0, descriptor.params[i].size) for corresponding descriptor.
struct Action {
    ActionType type;
    std::vector<int> params;
};

// -------------------------------------------
// Encoding and decoding functions
// Implement these in action_encodings.cpp
// -------------------------------------------

/// Encodes action to unique integer.
/// 
/// Pre: act.type ∈ {d.type | d ∈ space.actions}
///      act.params[i] ∈ [0, d.params[i].size) where d is act's descriptor
/// 
/// Post: Returns unique code ∈ [0, N) where N = Σ ∏ d.params[j].size
///       Bijective mapping: distinct actions → distinct codes
int encode_action(const Action& act, const ActionSpace& space);

/// Decodes integer to action via inverse of encode_action.
/// 
/// Pre: code ∈ [0, N) where N = Σ ∏ d.params[j].size for d ∈ space.actions
/// 
/// Post: Returns Action a such that encode_action(a, space) = code
///       Inverse mapping: code → unique action
Action decode_action(int code, const ActionSpace& space);

} // namespace encodings
