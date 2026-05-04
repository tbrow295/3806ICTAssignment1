#include "Logic.h"
#include <sstream>

using namespace std;
//Converts term into string
string termToString(const Term &t)
{   
    //no args mean its a constant/variable return name
    if(t.args.empty())
        return t.name;
    
    //Recurisve case: function term with args
    stringstream ss;
    ss << t.name << "(";

    for(auto i = 0; i < t.args.size(); i++)
    {
        ss << termToString(t.args[i]);

        if(i + 1 < t.args.size())
            ss << ", ";
    }

    ss << ")";
    return ss.str();
}

string formulaToString(const Formula &f)
{
    stringstream ss;

    switch(f.type)
    {
        case FormulaType::Predicate:
            ss << f.predicate;

            if(!f.terms.empty())
            {
                ss << "(";

                for(auto i = 0; i < f.terms.size(); i++)
                {
                    ss << termToString(f.terms[i]);

                    if(i + 1 < f.terms.size())
                        ss << ", ";
                }

                ss << ")";
            }
            break;
        case FormulaType::Not:
            ss << "~" << formulaToString(*f.body);
            break;
        case FormulaType::And:
            ss << "(" << formulaToString(*f.left)
                << "&" 
                << formulaToString(*f.right) << ")";
            break;
        case FormulaType::Or:
            ss << "(" << formulaToString(*f.left)
                << " | "
                << formulaToString(*f.right) << ")";
            break;
        case FormulaType::Implies:
            ss << "(" << formulaToString(*f.left)
            << " -> "
            << formulaToString(*f.right) << ")";
            break;
        case FormulaType::Forall:
            ss << "forall" << f.variable << ". "
                << formulaToString(*f.body);
            break;
        case FormulaType::Exists:
            ss << "exists " << f.variable << ". "
                << formulaToString(*f.body);
            break;
    }
    return ss.str();
}

//Converts a sequent to string in form 'formula 1', 'formula 2' ... |- formula1, formula2 
string sequentToString(const Sequent &s)
{
    stringstream ss;
    //print LHS formulas 
    for(auto i = 0; i < s.left.size(); i++)
    {
        ss << formulaToString(s.left[i]);

        if(i + 1 < s.left.size())
            ss << ", ";
    }
    //print turnstile
    ss << "|- ";
    //Print RHS formulas 
    for(auto i = 0; i < s.right.size(); i++)
    {
        ss << formulaToString(s.right[i]);

        if(i + 1 < s.right.size())
            ss << ", ";
    }

    return ss.str();
}
