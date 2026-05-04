/**
 * @author Taylor Brown
 * @date 2-5-2025
 * @version 1.0
 * 
 */

#pragma once
#include <vector>
#include <string>
#include <memory>

using namespace std;

/**
 * Term represnts a first-order logic Term.
 * A term is either a varibale, a constant or a function application
 * e.g x (variable), c1(constant), f(x,y) (function application)
 */
struct Term {
    std::string name;
    // empty = variable or constant
    std::vector<Term> args;
};

//FormulaType enumerates all possible types of first-order logic formula
//Used to idenitfy which case of Formula struct is active

enum class FormulaType{
    Predicate, // Atomic formula - P(x), R(x,y)
    Not,
    And,
    Or,
    Implies,
    Forall,
    Exists
};

/**
 * represent a FOL formula
 * Active fields depend on the type field
 * Predicate: predicate, terms
 * Not: body
 * And/Or/Implies: left, right
 * Forall/Exists: variable, body
 * Shared pointers are used for recursive subformulas to allow
 * heap allocation and avoid circular reference issues 
 */
struct Formula {
    FormulaType type;

    //Fields when type == Predicate
    string predicate;
    vector<Term> terms;

    //Fields when type == Forall or Exists
    string variable;
    shared_ptr<Formula> body;

    //Fields used when type == And, Or, Implies
    shared_ptr<Formula> left;
    shared_ptr<Formula> right;
};

//Represnts a sequent in sequent calculus 
// sequent Gamma |- Delta
struct Sequent {
    // antecedent
    vector<Formula> left;
    // succedent
    vector<Formula> right;
};


//Functions for converting terms, formulas and sequents to 
//strings. used for debug output
string termToString(const Term &t);
string formulaToString(const Formula &f);
string sequentToString(const Sequent &s);