/**
 * @author Taylor Brown
 * @date 2/5/2026
 * @version 1.0
 * Description: Converts input string into a list of tokens
 * //Handles: Whitespace, alphanumeric words, '->' operator
 * and single character symbols
 */

#include "Parser.h"
#include <cctype>
#include <vector>
#include <iostream>

using namespace std;

vector<string> Parser::tokenize(const string &input)
{
    vector<string> tokens;

    for(auto i = 0; i < input.size();)
    {
        //Skip whitespace
        if(isspace(input[i]))
            i++;
        //Read alphanumeric words(predicates, variables, quantifiers like 'forall')
        else if(isalpha(input[i]))
        {
            string word;
            while(i < input.size() && isalnum(input[i]))
                word += input[i++];
            
                tokens.push_back(word);
        }
        //Reads the implication operator ->
        else if(input[i] == '-' && i+1 < input.size() && input[i+1] == '>')
        {
            tokens.push_back("->");
            i += 2;
        }
        //Reads single character symbols: '(', ')' '&' '|' '~' '.' ','
        else
        {
            tokens.push_back(string(1,input[i]));
            i++;
        }

    }
    return tokens;
}
// Entry point for parsing - tokenizes the input string then begins recursive descent parsing
Formula Parser::parse(const string &input)
{
    tokens = tokenize(input);
    pos = 0;
    return parseFormula();
}
//Top level formula parser - delegates to implication parser
Formula Parser::parseFormula()
{
    return parseImplication();
}

Formula Parser::parseImplication()
{
    Formula left = parseOr();

    if(pos < tokens.size() && tokens[pos] == "->")
    {
        pos++;
        Formula right = parseImplication();

        Formula f;
        f.type = FormulaType::Implies;
        f.left = make_shared<Formula>(left);
        f.right = make_shared<Formula>(right);

        return f;
    }

    return left;
}


Formula Parser::parseOr()
{
     Formula left = parseAnd();

    if(pos < tokens.size() && tokens[pos] == "|")
    {
        pos++;
        Formula right = parseAnd();

        Formula f;
        f.type = FormulaType::Or;
        f.left = make_shared<Formula>(left);
        f.right = make_shared<Formula>(right);

        return f;
    }

    return left;
}

Formula Parser::parseAnd()
{
     Formula left = parseNot();

    if(pos < tokens.size() && tokens[pos] == "&")
    {
        pos++;
        Formula right = parseAnd();

        Formula f;
        f.type = FormulaType::And;
        f.left = make_shared<Formula>(left);
        f.right = make_shared<Formula>(right);

        return f;
    }

    return left;
}



Formula Parser::parseNot()
{
    if(tokens[pos] == "~")
    {
        pos++;
        Formula body = parseNot();

        Formula f;
        f.type = FormulaType::Not;
        f.body = make_shared<Formula>(body);

        return f;
    }

    return parseItems();
}
//Parses items: quantifiers, predicates and parenthesised expressions
Formula Parser::parseItems()
{
    //Quanitfiers
    if(tokens[pos] == "forall" || tokens[pos] == "exists")
    {
        //Handle quantifiers: 'forall x. body' or 'exists x. body'
        string quant = tokens[pos++];
        string var = tokens[pos++]; // X
        pos++; // skip '.'

        Formula body = parseAnd();

        Formula f;
        f.type = (quant == "forall") ? FormulaType::Forall : FormulaType::Exists;
        f.variable = var;
        f.body = make_shared<Formula>(body);

        return f;
    }

    //Handles parenthesised subformulas
    if(tokens[pos] == "(")
    {
        //Skip '('
        pos++; 
        Formula inside = parseFormula();
        //skip ')'
        pos++; 
        return inside;
    }

    //Handle predicate items
    string name = tokens[pos++];

    Formula f;
    f.type = FormulaType::Predicate;
    f.predicate = name;

    if(pos < tokens.size() && tokens[pos] == "(")
    {
        //Skip opening '('
        pos++;
        while(tokens[pos] != ")")
        {
            Term t;
            //Read term name
            t.name = tokens[pos++];
            f.terms.push_back(t);
            //Skip comma
            if(tokens[pos] == ",") pos++;
        }
        pos++; // skip closing ')'
    }
    return f;
}