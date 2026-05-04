#pragma once
#include <memory>
#include <vector>
#include <string>
#include "Logic.h"
#include "IruleEngine.h"


struct ProofNode {
    Sequent Sequent;
    std::string ruleApplied;
    vector<shared_ptr<ProofNode>> children;
    bool closed = false;
};

class ProofSearch
{
protected:
    IruleEngine &engine;
    virtual bool expand(std::shared_ptr<ProofNode> node, int depth = 0);
    bool isClosed(const Sequent &s);
    int depthLimit;
    int depthFailCount = 0;
    int noRuleCount = 0;
public:
    explicit ProofSearch(IruleEngine &e, int dl=100) : engine(e), depthLimit(dl) {}
    virtual bool prove(const Formula &target);
    virtual ~ProofSearch() = default;
    int getDepthFailCount() const {return depthFailCount;}
    int getNoRuleCount() const {return noRuleCount;}
};

