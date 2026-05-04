#include "ClassicalRules.h"
#include "Logic.h"
#include <map>
#include <iostream>

std::vector<RuleResult> ClassicalRules::applyNonBranching(const Sequent &s)
{
    std::vector<RuleResult> results;
    Sequent out;

    //Step 2 - non-branching + fresh condition rules
    if (applyImpliesRight(s, out)) { results.push_back({"->R",  out}); return results; }
    if (applyAndLeft     (s, out)) { results.push_back({"&L",   out}); return results; }
    if (applyOrRight     (s, out)) { results.push_back({"|R",   out}); return results; }
    if (applyNotLeft     (s, out)) { results.push_back({"~L",   out}); return results; }
    if (applyNotRight    (s, out)) { results.push_back({"~R",   out}); return results; }
    if (applyForallRight (s, out)) { results.push_back({"∀R",   out}); return results; }
    if (applyExistsLeft  (s, out)) { results.push_back({"∃L",   out}); return results; } 
    return {};
}

std::vector<BranchResult> ClassicalRules::applyBranching(const Sequent &s)
{
    std::vector<BranchResult> results;
    Sequent l, r;

    if (applyAndRight   (s, l, r)) { results.push_back({"&R",  l, r}); return results; }
    if (applyOrLeft     (s, l, r)) { results.push_back({"|L",  l, r}); return results; }
    if (applyImpliesLeft(s, l, r)) { results.push_back({"->L", l, r}); return results; }

    return {};
}

std::vector<RuleResult> ClassicalRules::applyPatternMatch(const Sequent &s)
{
    Sequent out;
    if (applyForallLeft (s, out)) return {{"∀L-fresh", out}};
    if (applyExistsRight (s, out)) return {{"∀L-fresh", out}};
    return {};
}

std::vector<RuleResult> ClassicalRules::applyFresh(const Sequent &s)
{
    std::vector<RuleResult> results;
    Sequent out;

    if (applyForallLeftFresh (s, out)) { results.push_back({"∀L-fresh", out}); return results; }
    if (applyExistsRightFresh(s, out)) { results.push_back({"∃R-fresh", out}); return results; }

    return {};
}

std::vector<RuleResult> ClassicalRules::applyUnify(const Sequent &s)
{
    cout << "DEBUG: appluUnify called" << endl;
    Sequent out;
    if(applyForallLeftUnify(s, out))  return {{"∀L-unify", out}};
    if(applyExistsRightUnify(s, out)) return {{"∃R-unify", out}};
    return {};
}



bool ClassicalRules::applyImpliesRight(const Sequent &input, Sequent &output)
{
    //Look for A -> B on the RHS 
    for(auto i = 0; i < input.right.size(); i++)
    {
        const Formula &f = input.right[i];

        if(f.type == FormulaType::Implies)
        {
            output = input;

            //Remove the implication from the RHS
            output.right.erase(output.right.begin() + i);

            //Add A to the left
            output.left.push_back(*f.left);
            //Add B to the right
            output.right.push_back(*f.right);

            return true;
        }
    }

    return false;
}

bool ClassicalRules::applyAndLeft(const Sequent &input, Sequent &output)
{
    //Search left side 
    for(auto i = 0; i < input.left.size(); i++)
    {
        const Formula &f = input.left[i];

        if(f.type == FormulaType::And)
        {
            output = input;

            //Remove A & B 
            output.left.erase(output.left.begin() + i);
            //Add A
            output.left.push_back(*f.left);
            //Add B
            output.left.push_back(*f.right);

            return true;
        }
    }
    return false;
}

bool ClassicalRules::applyOrRight(const Sequent &input, Sequent &output)
{
    for(auto i = 0; i < input.right.size(); i++)
    {
        const Formula &f = input.right[i];

        if(f.type == FormulaType::Or)
        {
            output = input;

            //Remove A | B from the right 
            output.right.erase(output.right.begin() + i);

            //Add A and B separately to the right
            output.right.push_back(*f.left);
            output.right.push_back(*f.right);

            return true;
        }
    }
    return false;
}

bool ClassicalRules::applyNotLeft(const Sequent &input, Sequent &output)
{
    //Search LHS
    for(auto i = 0; i < input.left.size(); i++)
    {
        const Formula &f = input.left[i];
        if(f.type == FormulaType::Not)
        {
            output = input;

            //Remove ~A from LHS
            output.left.erase(output.left.begin() + i);
            //Add A back to RHS 
            output.right.push_back(*f.body);

            return true;
        }
    }
    return false;
}

bool ClassicalRules::applyNotRight(const Sequent &input, Sequent &output)
{
    //Search RHS
    for(auto i = 0; i < input.right.size(); i++)
    {
        const Formula &f = input.right[i];

        if(f.type == FormulaType::Not)
        {
            output = input;
            //Remove ~ A from RHS
            output.right.erase(output.right.begin() + i);
            //Add back A to LHS
            output.left.push_back(*f.body);
            return true;
        }
    }
    return false;
}

bool ClassicalRules::applyAndRight(const Sequent &input, Sequent &leftOutput, Sequent &rightOutput)
{
    for(auto i = 0; i < input.right.size(); i++)
    {
        const Formula &f = input.right[i];
        if(f.type == FormulaType::And)
        {
            leftOutput = input;
            rightOutput = input;

            //Remove A & B from both output branches
            leftOutput.right.erase(leftOutput.right.begin() + i);
            rightOutput.right.erase(rightOutput.right.begin() + i);

            //Branch 1: Prove A
            leftOutput.right.push_back(*f.left);

            //Branch 2: Prove B
            rightOutput.right.push_back(*f.right);

            return true;
        }
    }
    return false;
}

bool ClassicalRules::applyOrLeft(const Sequent &input, Sequent &leftOutput, Sequent &rightOutput)
{
    for(auto i = 0; i < input.left.size(); i++)
    {
        const Formula &f = input.left[i];
        if(f.type == FormulaType::Or)
        {
            leftOutput = input;
            rightOutput = input;

            //Remove A | B from both output branches
            leftOutput.left.erase(leftOutput.left.begin() + i);
            rightOutput.left.erase(rightOutput.left.begin() + i);

            //Branch 1: Prove A
            leftOutput.left.push_back(*f.left);

            //Branch 2: Prove B
            rightOutput.left.push_back(*f.right);

            return true;
        }
    }
    return false;
}


bool ClassicalRules::applyImpliesLeft(const Sequent &input, Sequent &leftOutput, Sequent &rightOutput)
{
    for(auto i = 0; i < input.left.size(); i++)
    {
        const Formula &f = input.left[i];
        if(f.type == FormulaType::Implies)
        {
            leftOutput = input;
            rightOutput = input;

            //Remove A -> B from both output branches
            leftOutput.left.erase(leftOutput.left.begin() + i);
            rightOutput.left.erase(rightOutput.left.begin() + i);

            //Branch 1: Γ ⊢ Δ, A
            leftOutput.right.push_back(*f.left);

            //Branch 2: Γ, B ⊢ Δ
            rightOutput.left.push_back(*f.right);

            return true;
        }
    }
    return false;
}

bool ClassicalRules::applyForallRight(const Sequent &input, Sequent &output)
{
    for(auto i = 0; i < input.right.size(); i++)
    {
        const Formula &f = input.right[i];
        if(f.type == FormulaType::Forall)
        {
            output = input;

            //Remove forall from RHS
            output.right.erase(output.right.begin() + i);
            
            //Generate fresh constant
            Term fresh = makeFreshTerm();

            //Sub x -> fresh term
            Formula instanitated = substituteFormula(*f.body,f.variable,fresh);
            
            //Add A(t1)
            output.right.push_back(instanitated);

            return true;
        }
    }
    return false;
}


Term ClassicalRules::substituteTerm(const Term &t, const std::string &var, const Term &replacement)
{
    //If term is exactly the variable we want to replace
    if(t.name == var && t.args.empty())
        return replacement;

    //Otherwise copy the term and recurisvely sub into its arguements
    Term result;
    result.name = t.name;

    for(const Term &arg : t.args)
        result.args.push_back(substituteTerm(arg, var, replacement));

    return result;
    
}

Formula ClassicalRules::substituteFormula(const Formula &f, const std::string &var, const Term &replacement)
{
    Formula result = f;

    switch(f.type)
    {
        case FormulaType::Predicate:
        {
            result.terms.clear();

            for(const Term &t : f.terms)
                result.terms.push_back(substituteTerm(t, var, replacement));
            
            break;
        }
        case FormulaType::Not:
        {
            result.body = std::make_shared<Formula>(
                substituteFormula(*f.body, var,replacement)
            );
            break;
        }

        case FormulaType::And:
        case FormulaType::Or:
        case FormulaType::Implies:
        {
            result.left = std::make_shared<Formula>(
                substituteFormula(*f.left, var, replacement)
            );
            result.right = std::make_shared<Formula>(
                substituteFormula(*f.right, var, replacement)
            );
            break;
        }
        case FormulaType::Forall:
        case FormulaType::Exists:
        {
            //if this quantifier binds the same variable
            //do not sub inside it
            if(f.variable == var)
                return f;

            result.body = std::make_shared<Formula>(
                substituteFormula(*f.body, var, replacement)
            );
            break;
        }
    }
    return result;
}

Term ClassicalRules::makeFreshTerm()
{
    freshCounter++;
    Term t;
    t.name = "c" + std::to_string(freshCounter);

    return t;
}

bool ClassicalRules::applyExistsLeft(const Sequent &input, Sequent &output)
{
    for(auto i = 0; i < input.left.size(); i++)
    {
        const Formula &f = input.left[i];
        if(f.type == FormulaType::Exists)
        {
            // Try existing terms first before generating fresh one
            vector<Term> existing = collectTermsFromSequent(input);
            for(const Term &t : existing)
            {
                if(t.name == f.variable && t.args.empty()) continue;
                Formula instantiated = substituteFormula(*f.body, f.variable, t);
                if(!containsFormula(input.left, instantiated))
                {
                    output = input;
                    output.left.erase(output.left.begin() + i);
                    output.left.push_back(instantiated);
                    return true;
                }
            }
            // Fall back to fresh term if no existing term works
            Term fresh = makeFreshTerm();
            Formula instantiated = substituteFormula(*f.body, f.variable, fresh);
            output = input;
            output.left.erase(output.left.begin() + i);
            output.left.push_back(instantiated);
            return true;
        }
    }
    return false;
}


bool ClassicalRules::applyForallLeft(const Sequent &input, Sequent &output)
{
    // First pass: try simple foralls (no implication in body) 
    for(auto i = 0; i < input.left.size(); i++)
    {
        const Formula &f = input.left[i];
        if(f.type != FormulaType::Forall) continue;
        if(f.body->type == FormulaType::Implies) continue; // skip for now

        vector<Term> terms = collectTermsFromSequent(input);
        for(const Term &t : terms)
        {
            if(t.name == f.variable && t.args.empty()) continue;
            Formula instantiated = substituteFormula(*f.body, f.variable, t);
            if(!containsFormula(input.left, instantiated))
            {
                output = input;
                output.left.push_back(instantiated);
                return true;
            }
        }
    }

    // Second pass: try foralls with implication body
    for(auto i = 0; i < input.left.size(); i++)
    {
        const Formula &f = input.left[i];
        if(f.type != FormulaType::Forall) continue;
        if(f.body->type != FormulaType::Implies) continue;

        vector<Term> terms = collectTermsFromSequent(input);
        for(const Term &t : terms)
        {
            if(t.name == f.variable && t.args.empty()) continue;
            Formula instantiated = substituteFormula(*f.body, f.variable, t);
            if(!containsFormula(input.left, instantiated))
            {
                output = input;
                output.left.push_back(instantiated);
                return true;
            }
        }
    }
    return false;
}

bool ClassicalRules::applyExistsRight(const Sequent &input, Sequent &output)
{
    for(auto i = 0; i < input.right.size(); i++)
    {
        const Formula &f = input.right[i];
        if(f.type == FormulaType::Exists)
        {
            vector<Term> terms = collectTermsFromSequent(input);
            for(const Term &t : terms)
            {
                // skip the bound variable itself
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
    }
    return false;
}

void ClassicalRules::collectTermsFromTerm(const Term &t, vector<Term> &terms)
{
    terms.push_back(t);

    for(const Term &arg : t.args)
        collectTermsFromTerm(arg, terms);
}


void ClassicalRules::collectTermsFromFormula(const Formula &f, std::vector<Term> &terms)
{
    switch(f.type)
    {
        case FormulaType::Predicate:
            for(const Term &t : f.terms)
                collectTermsFromTerm(t, terms);
            break;
        case FormulaType::Not:
            collectTermsFromFormula(*f.body, terms);
            break;
        case FormulaType::And:
        case FormulaType::Or:
        case FormulaType::Implies:
            collectTermsFromFormula(*f.left, terms);
            collectTermsFromFormula(*f.right, terms);
            break;
        case FormulaType::Forall:
        case FormulaType::Exists:
            // DO NOT recurse into quantifier bodies
            // bound variables inside are not valid ground terms
            break;
    }
}

vector<Term> ClassicalRules::collectTermsFromSequent(const Sequent& s)
{
    vector<Term> terms;

    for(const Formula& f : s.left)
        collectTermsFromFormula(f, terms);

    for(const Formula& f : s.right)
        collectTermsFromFormula(f, terms);

    if(terms.empty())
        terms.push_back(Term{"a", {}});

    return terms;
}

bool ClassicalRules::sameFormula(const Formula& a, const Formula& b)
{
    return formulaToString(a) == formulaToString(b);
}

bool ClassicalRules::containsFormula(const vector<Formula>& formulas, const Formula& f)
{
    for(const Formula& existing : formulas)
    {
        if(sameFormula(existing, f))
            return true;
    }

    return false;
}


bool ClassicalRules::applyForallLeftFresh(const Sequent &input, Sequent &output)
{
    for(auto i = 0; i < input.left.size(); i++)
    {
        const Formula &f = input.left[i];
        if(f.type == FormulaType::Forall)
        {
            Term fresh = makeFreshTerm();
            Formula instantiated = substituteFormula(*f.body, f.variable, fresh);
            if(!containsFormula(input.left, instantiated))
            {
                output = input;
                output.left.push_back(instantiated);
                return true;
            }
        }
    }
    return false;
}

bool ClassicalRules::applyExistsRightFresh(const Sequent &input, Sequent &output)
{
    for(auto i = 0; i < input.right.size(); i++)
    {
        const Formula &f = input.right[i];
        if(f.type == FormulaType::Exists)
        {
            Term fresh = makeFreshTerm();
            Formula instantiated = substituteFormula(*f.body, f.variable, fresh);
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



bool ClassicalRules::unifyTerms(const Term &t1, const Term &t2,
                                 std::map<std::string, Term> &subst)
{
    // Apply existing substitution first
    Term s1 = applySubstTerm(t1, subst);
    Term s2 = applySubstTerm(t2, subst);

    // Both are the same constant/ground term
    if(s1.name == s2.name && s1.args.empty() && s2.args.empty())
        return true;

    // s1 is a variable (lowercase, no args)
    if(s1.args.empty() && !s1.name.empty() && islower(s1.name[0]))
    {
        subst[s1.name] = s2;
        return true;
    }

    // s2 is a variable
    if(s2.args.empty() && !s2.name.empty() && islower(s2.name[0]))
    {
        subst[s2.name] = s1;
        return true;
    }

    // Both are function terms - must have same name and arity
    if(s1.name != s2.name) return false;
    if(s1.args.size() != s2.args.size()) return false;

    for(size_t i = 0; i < s1.args.size(); i++)
        if(!unifyTerms(s1.args[i], s2.args[i], subst))
            return false;

    return true;
}

bool ClassicalRules::unifyFormulas(const Formula &f1, const Formula &f2,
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

Term ClassicalRules::applySubstTerm(const Term &t,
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

Formula ClassicalRules::applySubstFormula(const Formula &f,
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

bool ClassicalRules::applyForallLeftUnify(const Sequent &input, Sequent &output)
{
    for(auto i = 0; i < input.left.size(); i++)
    {
        const Formula &f = input.left[i];
        if(f.type != FormulaType::Forall) continue;

        // Try to unify f.body with each formula on the right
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
        }

        // Also try unifying with left side formulas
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
    }
    return false;
}

bool ClassicalRules::applyExistsRightUnify(const Sequent &input, Sequent &output)
{
    for(auto i = 0; i < input.right.size(); i++)
    {
        const Formula &f = input.right[i];
        if(f.type != FormulaType::Exists) continue;

        // Try to unify f.body with each formula on the left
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
    }
    return false;
}