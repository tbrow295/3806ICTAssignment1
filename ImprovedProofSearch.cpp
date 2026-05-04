#include "ImprovedProofSearch.h"
#include <iostream>
#include <algorithm>

static std::string indent(int depth) {return std::string(depth * 2, ' ');}

bool ImprovedProofSearch::prove(const Formula &target)
{
    Sequent start;
    start.right.push_back(target);
    auto root = std::make_shared<ProofNode>();
    root->Sequent = start;
    std::unordered_set<std::string> visited;
    return expandImprovements(root, 0, visited);
}

bool ImprovedProofSearch::expandImprovements(std::shared_ptr<ProofNode> node, int depth, std::unordered_set<std::string> &visited)
{
    if(depth > depthLimit)
    {
        depthFailCount++;
        return false;
    }

    auto dedup = [](std::vector<Formula> &v) {
        std::vector<std::string> seen;
        std::vector<Formula> result;
        for (auto &f : v) {
            std::string s = formulaToString(f);
            if (std::find(seen.begin(), seen.end(), s) == seen.end()) {
                seen.push_back(s);
                result.push_back(f);
            }
        }
        v = result;
    };

    // Actually deduplicate before doing anything else
    dedup(node->Sequent.left);
    dedup(node->Sequent.right);

    std::string key = sequentToString(node->Sequent);
    if(visited.count(key))
    {
        noRuleCount++;
        return false;
    }
    visited.insert(key);

    // std::cout << indent(depth) << "Sequent: "
    //           << sequentToString(node->Sequent) << std::endl;

    // Step 1: id-rule
    if(isClosed(node->Sequent))
    {
        //std::cout << "Branch closed with id rule." << std::endl;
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
        return expandImprovements(child, depth + 1, visited);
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
        std::unordered_set<std::string> leftVisited = visited;
        // std::cout << indent(depth) << "Split into branches:" << endl;
        // std::cout << indent(depth) << "Branch 1:" << endl;
        bool leftOk = expandImprovements(lc, depth + 1,leftVisited);
        if(!leftOk) return false;
        // std::cout << indent(depth) << "Branch 2:" << endl;
        std::unordered_set<std::string> rightVisited = visited;
        bool rightOk = expandImprovements(rc, depth + 1, rightVisited);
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
        return expandImprovements(child, depth + 1, visited);
    }

    // Step 4.5: unification-based instantiation
    auto unify = engine.applyUnify(node->Sequent);
    if(!unify.empty())
    {
        auto child = std::make_shared<ProofNode>();
        child->Sequent = unify[0].output;
        child->ruleApplied = unify[0].ruleName;
        node->children.push_back(child);
        return expandImprovements(child, depth + 1, visited);
    }

    //Step 5: Fresh term fallback
    auto fresh = engine.applyFresh(node->Sequent);
    if(!fresh.empty())
    {
        auto child = std::make_shared<ProofNode>();
        child->Sequent = fresh[0].output;
        child->ruleApplied = fresh[0].ruleName;
        node->children.push_back(child);
        return expandImprovements(child, depth + 1, visited);
    }
    noRuleCount++;
    return false;

}