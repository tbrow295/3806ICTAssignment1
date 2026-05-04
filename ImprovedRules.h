#pragma once
#include "ClassicalRules.h"
#include <map>

class ImprovedRules : public ClassicalRules {
public:
    std::vector<RuleResult> applyPatternMatch(const Sequent &s) override;
    std::vector<RuleResult> applyFresh(const Sequent &s) override;

private:
    bool unifyTerms(const Term &t1, const Term &t2,
                    std::map<std::string, Term> &subst);
    bool unifyFormulas(const Formula &f1, const Formula &f2,
                       std::map<std::string, Term> &subst);
    Term applySubstTerm(const Term &t,
                        const std::map<std::string, Term> &subst);
    Formula applySubstFormula(const Formula &f,
                              const std::map<std::string, Term> &subst);
    bool applyForallLeftUnify(const Sequent &s, Sequent &out);
    bool applyExistsRightUnify(const Sequent &s, Sequent &out);
};