#include "ProofSearch.h"
#include <iostream>
#include <algorithm>

static std::string indent(int depth){return std::string(depth * 2, ' ');}

bool ProofSearch::prove(const Formula &target)
{
    Sequent start;
    start.right.push_back(target);
    auto root = make_shared<ProofNode>();
    root->Sequent = start;
    return expand(root);
}
//ID-rule
bool ProofSearch::isClosed(const Sequent &s)
{   
    //For each formula on left 
    for(auto i = 0; i < s.left.size(); i++)
    {
        //for each formula on the right
        for(auto j = 0; j < s.right.size(); j++){
            if(formulaToString(s.left[i]) == formulaToString(s.right[j]))
                return true;
        }
    }
    return false;
}

bool ProofSearch::expand(shared_ptr<ProofNode> node, int depth)
{
    //End Proof search if early id depth=20 is hit to prevent infinite loop
    if(depth > depthLimit){
        depthFailCount++;
       // std::cout << indent(depth) << "Depth limit reached." << endl;
        return false; 
    }


//    std::cout << indent(depth) << "Sequent: "
//        << sequentToString(node->Sequent) << endl;
    
    // Step 1: id-rule
    if(isClosed(node->Sequent))
    {
        //std::cout << "Branch closed with id rule." << endl;
        node->closed = true;
        return true;
    }

    //Step 2: non-branching + fresh conditions
    auto nonBranching = engine.applyNonBranching(node->Sequent);
    if(!nonBranching.empty())
    {
        auto child = std::make_shared<ProofNode>();
        child->Sequent = nonBranching[0].output;
        child->ruleApplied = nonBranching[0].ruleName;
        node->children.push_back(child);
        return expand(child, depth + 1);
    }

    //Step 3: branching
    auto branching = engine.applyBranching(node->Sequent);
    if(!branching.empty())
    {
        auto lc = std::make_shared<ProofNode>();
        lc->Sequent = branching[0].left;
        lc->ruleApplied = branching[0].ruleName + "-left";

        auto rc = std::make_shared<ProofNode>();
        rc->Sequent = branching[0].right;
        rc->ruleApplied = branching[0].ruleName + "-right";

        node->children.push_back(lc);
        node->children.push_back(rc);

        // std::cout << indent(depth) << "Split into branches:" << endl;
        // std::cout << indent(depth) << "Branch 1:" << endl;
        bool leftOk = expand(lc, depth + 1);
        // std::cout << indent(depth) << "Branch 2:" << endl;
        bool rightOk = expand(rc, depth + 1);
        return leftOk && rightOk;
    }

    //Step 4: Pattern match
    auto pattern = engine.applyPatternMatch(node->Sequent);
    if(!pattern.empty())
    {
        auto child = std::make_shared<ProofNode>();
        child->Sequent = pattern[0].output;
        child->ruleApplied = pattern[0].ruleName;
        node->children.push_back(child);
        return expand(child, depth + 1);
    }

    //Step 5: Fresh term fallback
    auto fresh = engine.applyFresh(node->Sequent);
    if(!fresh.empty())
    {
        auto child = std::make_shared<ProofNode>();
        child->Sequent = fresh[0].output;
        child->ruleApplied = fresh[0].ruleName;
        node->children.push_back(child);
        return expand(child, depth + 1);
    }
    noRuleCount++;
    return false;

}

    




