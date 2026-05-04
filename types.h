#pragma once
#include "Logic.h"
#include <string>

/**
 * //RuleResult represnts the outcome of applying a non-ranching rule
 * Non-branching rules produce a single new sequent as output.
 * e.g ->R, &L, |R, ~L, forallR existsL
 * The rulename field records which rule was applied
 * output field contains the resulting sequent after rule is applied
 */

struct RuleResult {
    std::string ruleName;
    Sequent output;
};

/**
 * BranchResult represents the outcome of applying the branching rule to a sequent
 * Branching rules split the proof into two subformulas that must be proved
 * e.g &R, |L, ->L
 * The left and right fields contain the two resulting sequents
 */

struct BranchResult {
    std::string ruleName;
    Sequent left;
    Sequent right;
};