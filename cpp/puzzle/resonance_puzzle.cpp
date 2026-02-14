#include "resonance_puzzle.hpp"
#include <ranges>

// ----------------------------------
// Alias definitions
// ----------------------------------

using Crystal = std::string;
using Assignment = std::unordered_map<Crystal, double>;

// -----------------------------------------
// Anonymous namespace for helper functions
// DON'T EXPOSE ANYTHING OUTSIDE THIS
// -----------------------------------------

namespace {
    bool backtrack(Assignment& A, const Puzzle& puzzle) {
        if (puzzle.is_complete(A)) { return true; }

        auto unassigned = puzzle.crystals 
            | std::views::filter([&A](const Crystal& c) {
                 return A.find(c) == A.end(); 
            }); 

        auto c = unassigned.front();
        for (auto v : puzzle.domain) {
            A[c] = v;
            
            if (puzzle.is_consistent(A)) {
                if (backtrack(A, puzzle)) { return true; }
            }

            A.erase(c);
        }

        return false;
    }
}

// ---------------------------------------
// READ THE HEADER FILE FOR SPECIFICATIONS
// Implement the solver function below
// ---------------------------------------

std::optional<Assignment> solve_puzzle(const Puzzle& puzzle) {
    Assignment A;
    if (backtrack(A, puzzle)) {
        return A;
    }
    return std::nullopt;
}

// Do not add any code below this line
// --------------------------------------------------