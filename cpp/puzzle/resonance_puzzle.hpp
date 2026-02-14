#pragma once

#include <vector>
#include <unordered_map>
#include <string>
#include <memory> 
#include <optional>

// -------------------------------------------
// YOU SHOULD NOT MODIFY ANYTHING IN THIS FILE
// -------------------------------------------

// ----------------------------------
// Alias definitions
// ----------------------------------

using Crystal = std::string;
using Assignment = std::unordered_map<Crystal, double>;
using ConstraintPtr = std::shared_ptr<class Constraint>;

// ----------------------------------
// Constraint base class
// ----------------------------------

class Constraint {
public:
    // Checks if the constraint can be evaluated under assignment A,
    // e.g. all involved crystals are assigned in A,
    // if not, return false
    virtual bool can_evaluate(const Assignment& A) const = 0;

    // Checks if the constraint is satisfied under assignment A
    // @pre: can_evaluate(A) == true
    virtual bool is_satisfied(const Assignment& A) const = 0;
    virtual ~Constraint() = default;
};

// ----------------------------------
// Constraint types
// ----------------------------------

/**
 * Given a set (c1, c2, ..., cn) of crystals,
 * for any assignment A, AllDifferent is satisfied
 * iff A[c1], A[c2], ..., A[cn] are all defined and distinct.
 */
class AllDifferent : public Constraint {
public:
    AllDifferent(const std::vector<Crystal>& crystals);
    bool is_satisfied(const Assignment& A) const override;
    bool can_evaluate(const Assignment& A) const override;

private:
    std::vector<Crystal> crystals;
};

/**
 * Given a set (c1, c2, ..., cn) of crystals and a value v,
 * for any assignment A, Equality is satisfied
 * iff A[c1] = A[c2] = ... = A[cn] = v.
 */
class Equality : public Constraint {
public:
    Equality(const std::vector<Crystal>& crystals, double value);
    bool is_satisfied(const Assignment& A) const override;
    bool can_evaluate(const Assignment& A) const override;

private:
    std::vector<Crystal> crystals;
    double value;
};

/**
 * Given two crystals a and b,
 * for any assignment A, Adjacent is satisfied
 * iff |A[a] - A[b]| = 1.0.
 */
class Adjacent : public Constraint {
public:
    Adjacent(const Crystal& a, const Crystal& b);
    bool is_satisfied(const Assignment& A) const override;
    bool can_evaluate(const Assignment& A) const override;

private:
    Crystal a;
    Crystal b;
};

/**
 * Given two crystals a and b,
 * for any assignment A, Greater is satisfied
 * iff A[a] > A[b].
 */
class Greater : public Constraint {
public:
    Greater(const Crystal& a, const Crystal& b);
    bool is_satisfied(const Assignment& A) const override;
    bool can_evaluate(const Assignment& A) const override;

private:
    Crystal a;
    Crystal b;
};

/**
 * Given a crystal c and a boolean is_even,
 * for any assignment A, Parity is satisfied
 * iff A[c] is even if is_even is true,
 * and A[c] is odd if is_even is false.
 */
class Parity : public Constraint {
public:
    Parity(const Crystal& c, bool is_even);
    bool is_satisfied(const Assignment& A) const override;
    bool can_evaluate(const Assignment& A) const override;

private:
    Crystal c;
    bool is_even;
};

// ----------------------------------
// Puzzle class
// ----------------------------------

class Puzzle {
public:
    const std::vector<Crystal> crystals;
    const std::vector<double> domain;
    const std::vector<ConstraintPtr> constraints;

    // If all crystals are assigned in A, return true
    bool is_complete(const Assignment& A) const;
    
    // For all c in constraints, 
    // if c.can_evaluate(A) is true, and c.is_satisfied(A) is true,
    bool is_consistent(const Assignment& A) const;
};

// ------------------------------------------------
// Solver function
// Implement this function in resonance_puzzle.cpp
// ------------------------------------------------

std::optional<Assignment> solve_puzzle(const Puzzle& puzzle);