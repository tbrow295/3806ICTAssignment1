#pragma once
#include "IruleEngine.h"
#include <map>


class ClassicalRules : public IruleEngine
{
    public:
        std::vector<RuleResult> applyNonBranching(const Sequent &s) override;
        std::vector<BranchResult> applyBranching(const Sequent &s) override;
        std::vector<RuleResult> applyPatternMatch(const Sequent &s) override;
        std::vector<RuleResult> applyFresh(const Sequent &s) override;
        std::vector<RuleResult> applyUnify(const Sequent &s) override;
        int freshCounter = 0;

        Term makeFreshTerm();
        Term substituteTerm(const Term &t, const std::string &var, const Term &replacement);
        Formula substituteFormula(const Formula &f, const std::string &var, const Term &replacement);
        bool containsFormula(const std::vector<Formula> &formulas, const Formula &f);
        bool sameFormula(const Formula &a, const Formula &b);
        std::vector<Term> collectTermsFromSequent(const Sequent &s);
        void collectTermsFromFormula(const Formula &f, std::vector<Term> &terms);
        void collectTermsFromTerm(const Term &t, std::vector<Term> &terms);

        bool applyImpliesRight(const Sequent &s, Sequent &out);
        bool applyAndLeft    (const Sequent &s, Sequent &out);
        bool applyOrRight    (const Sequent &s, Sequent &out);
        bool applyNotLeft    (const Sequent &s, Sequent &out);
        bool applyNotRight   (const Sequent &s, Sequent &out);
        bool applyForallRight(const Sequent &s, Sequent &out);
        bool applyExistsLeft (const Sequent &s, Sequent &out);
        bool applyForallLeft (const Sequent &s, Sequent &out);
        bool applyExistsRight(const Sequent &s, Sequent &out);

        //Fresh term fallbacks
        bool applyForallLeftFresh(const Sequent &s, Sequent &out);
        bool applyExistsRightFresh(const Sequent &s, Sequent &out);

        //Branching rules
        bool applyAndRight    (const Sequent &s, Sequent &l, Sequent &r);
        bool applyOrLeft      (const Sequent &s, Sequent &l, Sequent &r);
        bool applyImpliesLeft (const Sequent &s, Sequent &l, Sequent &r);

    // Unification
    bool unifyTerms(const Term &t1, const Term &t2, 
                    std::map<std::string, Term> &subst);
    bool unifyFormulas(const Formula &f1, const Formula &f2,
                    std::map<std::string, Term> &subst);
    Term applySubstTerm(const Term &t, 
                        const std::map<std::string, Term> &subst);
    Formula applySubstFormula(const Formula &f,
                            const std::map<std::string, Term> &subst);

    // Unification-based instantiation
    bool applyForallLeftUnify(const Sequent &s, Sequent &out);
    bool applyExistsRightUnify(const Sequent &s, Sequent &out);

};