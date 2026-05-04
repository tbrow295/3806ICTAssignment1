#pragma once
#include <vector>
#include "types.h"

//Pure virtual interface that defines the contract for 
//applying sequent calculus rules to a sequent

//This interface sperates the rule application logic from proof search
// This allows different rule implementations (baseline vs improved) to be
// swapped into the same proof search algorithm without changing the serach code.

//Two implementations exist:
//- ClassicalRules: Implements Algorithm 2 baseline rule application
// - ImprovedRules: extends Classical rules with unfication based instantiation

/***
 * 
 */

class IruleEngine {
    public:
        virtual ~IruleEngine() = default;
        virtual std::vector<RuleResult> applyNonBranching(const Sequent &s) = 0;
        virtual std::vector<BranchResult> applyBranching(const Sequent &s) = 0;
        virtual std::vector<RuleResult> applyPatternMatch(const Sequent &s) = 0;
        virtual std::vector<RuleResult> applyFresh(const Sequent &s) = 0;
        virtual std::vector<RuleResult> applyUnify(const Sequent &s) = 0;
};