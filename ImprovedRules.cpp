#include "ImprovedRules.h"
#include <map>
using namespace std;

std::vector<RuleResult> ImprovedRules::applyPatternMatch(const Sequent &s)
{
    Sequent out;

    // Try simple forall first (no implication body)
    if(applyForallLeft(s, out))  return {{"∀L", out}};
    if(applyExistsRight(s, out)) return {{"∃R", out}};

    // Then try unification
    if(applyForallLeftUnify(s, out))  return {{"∀L-unify", out}};
    if(applyExistsRightUnify(s, out)) return {{"∃R-unify", out}};

    return {};
}

std::vector<RuleResult> ImprovedRules::applyFresh(const Sequent &s)
{
    Sequent out;
    if(applyForallLeftFresh(s, out))  return {{"∀L-fresh", out}};
    if(applyExistsRightFresh(s, out)) return {{"∃R-fresh", out}};
    return {};
}

bool ImprovedRules::unifyTerms(const Term &t1, const Term &t2,
                                std::map<std::string, Term> &subst)
{
    Term s1 = applySubstTerm(t1, subst);
    Term s2 = applySubstTerm(t2, subst);

    if(s1.name == s2.name && s1.args.empty() && s2.args.empty())
        return true;

    if(s1.args.empty() && !s1.name.empty() && islower(s1.name[0]))
    {
        subst[s1.name] = s2;
        return true;
    }

    if(s2.args.empty() && !s2.name.empty() && islower(s2.name[0]))
    {
        subst[s2.name] = s1;
        return true;
    }

    if(s1.name != s2.name) return false;
    if(s1.args.size() != s2.args.size()) return false;

    for(size_t i = 0; i < s1.args.size(); i++)
        if(!unifyTerms(s1.args[i], s2.args[i], subst))
            return false;

    return true;
}

bool ImprovedRules::unifyFormulas(const Formula &f1, const Formula &f2,
                                   std::map<std::string, Term> &subst)
{
    if(f1.type != f2.type) return false;

    switch(f1.type)
    {
        case FormulaType::Predicate:
        {
            if(f1.predicate != f2.predicate) return false;
            if(f1.terms.size() != f2.terms.size()) return false;
            for(size_t i = 0; i < f1.terms.size(); i++)
                if(!unifyTerms(f1.terms[i], f2.terms[i], subst))
                    return false;
            return true;
        }
        case FormulaType::Not:
            return unifyFormulas(*f1.body, *f2.body, subst);
        case FormulaType::And:
        case FormulaType::Or:
        case FormulaType::Implies:
            return unifyFormulas(*f1.left, *f2.left, subst) &&
                   unifyFormulas(*f1.right, *f2.right, subst);
        default:
            return false;
    }
}

Term ImprovedRules::applySubstTerm(const Term &t,
                                    const std::map<std::string, Term> &subst)
{
    if(t.args.empty())
    {
        auto it = subst.find(t.name);
        if(it != subst.end())
            return it->second;
        return t;
    }
    Term result;
    result.name = t.name;
    for(const Term &arg : t.args)
        result.args.push_back(applySubstTerm(arg, subst));
    return result;
}

Formula ImprovedRules::applySubstFormula(const Formula &f,
                                          const std::map<std::string, Term> &subst)
{
    Formula result = f;
    switch(f.type)
    {
        case FormulaType::Predicate:
        {
            result.terms.clear();
            for(const Term &t : f.terms)
                result.terms.push_back(applySubstTerm(t, subst));
            break;
        }
        case FormulaType::Not:
            result.body = std::make_shared<Formula>(
                applySubstFormula(*f.body, subst));
            break;
        case FormulaType::And:
        case FormulaType::Or:
        case FormulaType::Implies:
            result.left = std::make_shared<Formula>(
                applySubstFormula(*f.left, subst));
            result.right = std::make_shared<Formula>(
                applySubstFormula(*f.right, subst));
            break;
        case FormulaType::Forall:
        case FormulaType::Exists:
            result.body = std::make_shared<Formula>(
                applySubstFormula(*f.body, subst));
            break;
    }
    return result;
}

bool ImprovedRules::applyForallLeftUnify(const Sequent &input, Sequent &output)
{
    for(auto i = 0; i < input.left.size(); i++)
    {
        const Formula &f = input.left[i];
        if(f.type != FormulaType::Forall) continue;

        // Try right side FIRST - match body with goals
        for(const Formula &goal : input.right)
        {
            std::map<std::string, Term> subst;
            if(unifyFormulas(*f.body, goal, subst))
            {
                Formula instantiated = applySubstFormula(*f.body, subst);
                if(!containsFormula(input.left, instantiated))
                {
                    output = input;
                    output.left.push_back(instantiated);
                    return true;
                }
            }
            // Also try unifying just the consequent of implication body with goal
            if(f.body->type == FormulaType::Implies)
            {
                std::map<std::string, Term> subst2;
                if(unifyFormulas(*f.body->right, goal, subst2))
                {
                    Formula instantiated = applySubstFormula(*f.body, subst2);
                    if(!containsFormula(input.left, instantiated))
                    {
                        output = input;
                        output.left.push_back(instantiated);
                        return true;
                    }
                }
            }
        }

        // Try left side second
        for(const Formula &hyp : input.left)
        {
            std::map<std::string, Term> subst;
            if(unifyFormulas(*f.body, hyp, subst))
            {
                Formula instantiated = applySubstFormula(*f.body, subst);
                if(!containsFormula(input.left, instantiated))
                {
                    output = input;
                    output.left.push_back(instantiated);
                    return true;
                }
            }
        }

        // Also try antecedent of implication body with left hypotheses
        if(f.body->type == FormulaType::Implies)
        {
            for(const Formula &hyp : input.left)
            {
                std::map<std::string, Term> subst;
                if(unifyFormulas(*f.body->left, hyp, subst))
                {
                    Formula instantiated = applySubstFormula(*f.body, subst);
                    if(!containsFormula(input.left, instantiated))
                    {
                        output = input;
                        output.left.push_back(instantiated);
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool ImprovedRules::applyExistsRightUnify(const Sequent &input, Sequent &output)
{
    for(auto i = 0; i < input.right.size(); i++)
    {
        const Formula &f = input.right[i];
        if(f.type != FormulaType::Exists) continue;

        // Try to unify body with left side formulas
        for(const Formula &hyp : input.left)
        {
            std::map<std::string, Term> subst;
            if(unifyFormulas(*f.body, hyp, subst))
            {
                Formula instantiated = applySubstFormula(*f.body, subst);
                if(!containsFormula(input.right, instantiated))
                {
                    output = input;
                    output.right.push_back(instantiated);
                    return true;
                }
            }
        }

        // Try all terms in sequent
        vector<Term> terms = collectTermsFromSequent(input);
        for(const Term &t : terms)
        {
            if(t.name == f.variable && t.args.empty()) continue;
            Formula instantiated = substituteFormula(*f.body, f.variable, t);
            if(!containsFormula(input.right, instantiated))
            {
                output = input;
                output.right.push_back(instantiated);
                return true;
            }
        }
    }
    return false;
}