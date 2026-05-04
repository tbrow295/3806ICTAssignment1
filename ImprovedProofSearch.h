#pragma once
#include "IruleEngine.h"
#include "ProofSearch.h"
#include <unordered_set>
class ImprovedProofSearch : public ProofSearch
{   
    private:
        bool expandImprovements(std::shared_ptr<ProofNode> node, int depth, std::unordered_set<string> &visited);
    public:
        explicit ImprovedProofSearch(IruleEngine &e, int depthLimit = 100) 
            : ProofSearch(e,depthLimit) {}
        bool prove(const Formula &target) override;
};