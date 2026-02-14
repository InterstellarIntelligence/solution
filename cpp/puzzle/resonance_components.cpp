#include "resonance_puzzle.hpp"
#include <algorithm>
#include <cmath>
#include <ranges>
#include <set>

// -------------------------------------------
// YOU SHOULD NOT MODIFY ANYTHING IN THIS FILE
// -------------------------------------------

AllDifferent::AllDifferent(const std::vector<Crystal>& crystals)
    : crystals(crystals) {}

bool AllDifferent::can_evaluate(const Assignment& A) const {
    return std::all_of(crystals.begin(), crystals.end(), [&](const Crystal& c) {
        return A.find(c) != A.end();
    });
}

bool AllDifferent::is_satisfied(const Assignment& A) const {
    auto view = crystals | std::views::transform([&](const Crystal& c) {
        return A.at(c);
    });

    std::vector<double> values(view.begin(), view.end());
    std::set<double> unique_values(values.begin(), values.end());
    return unique_values.size() == values.size();
}

Equality::Equality(const std::vector<Crystal>& crystals, double value)
    : crystals(crystals), value(value) {}

bool Equality::can_evaluate(const Assignment& A) const {
    return std::all_of(crystals.begin(), crystals.end(), [&](const Crystal& c) {
        return A.find(c) != A.end();
    });
}

bool Equality::is_satisfied(const Assignment& A) const {
    return std::all_of(crystals.begin(), crystals.end(), [&](const Crystal& c) {
        return A.at(c) == value;
    });
}

Adjacent::Adjacent(const Crystal& a, const Crystal& b)
    : a(a), b(b) {}

bool Adjacent::can_evaluate(const Assignment& A) const {
    return A.find(a) != A.end() && A.find(b) != A.end();
}

bool Adjacent::is_satisfied(const Assignment& A) const {
    return std::abs(A.at(a) - A.at(b)) == 1.0;
}

Greater::Greater(const Crystal& a, const Crystal& b)
    : a(a), b(b) {}

bool Greater::can_evaluate(const Assignment& A) const {
    return A.find(a) != A.end() && A.find(b) != A.end();
}

bool Greater::is_satisfied(const Assignment& A) const {
    return A.at(a) > A.at(b);
}

Parity::Parity(const Crystal& c, bool is_even)
    : c(c), is_even(is_even) {}

bool Parity::can_evaluate(const Assignment& A) const {
    return A.find(c) != A.end();
}

bool Parity::is_satisfied(const Assignment& A) const {
    double val = A.at(c);
    if (std::floor(val) != val) {
        return false;
    }

    if (is_even) {
        return static_cast<int>(val) % 2 == 0;
    } else {
        return static_cast<int>(val) % 2 != 0;
    }
}

bool Puzzle::is_complete(const Assignment& A) const {
    return std::all_of(crystals.begin(), crystals.end(), [&](const Crystal& c) {
        return A.find(c) != A.end();
    });
}

bool Puzzle::is_consistent(const Assignment& A) const {
    return std::all_of(constraints.begin(), constraints.end(), [&](const ConstraintPtr& constraint) {
        return !constraint->can_evaluate(A) || constraint->is_satisfied(A);
    });
}
