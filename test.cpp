#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>


#include "Logic.h"
#include "ProofSearch.h"
#include "Parser.h"
#include "ClassicalRules.h"
#include "ImprovedProofSearch.h"
#include "ImprovedRules.h"

using namespace std;
using namespace std::chrono;


int main()
{
    //Timing variables
    long long baselineTime = 0;
    long long improvedTime = 0;

    ifstream file("converted_parser_formulas.txt");
    if(!file)
    {
        cout << "Error: could not open file." << endl;
        return 1;
    }
    
    string line;
    int count = 1;
    int baselineProved = 0;
    int improvedProved = 0;
    int baselineDepthFails = 0;
    int improvedDepthFails = 0;
    int baselineNoRule = 0;
    int improvedNoRule = 0;
    int depthLimit = 20;

   while(getline(file,line))
   {
        if(line.empty()) continue;

        cout << "\n ==================== \n";
        cout << "Formula " << count << ": " << line << endl;

        try
        {
            Parser parser;
            Formula f = parser.parse(line);
            
            //Baseline
            auto baselineStart = high_resolution_clock::now();
            ClassicalRules baselineRules;
            ProofSearch baseline(baselineRules,depthLimit);
            bool baselineResult = baseline.prove(f);
            auto baselineEnd = high_resolution_clock::now();
            auto baselineDuration = duration_cast<nanoseconds>(baselineEnd - baselineStart);

            if(baselineResult) baselineProved++;
            baselineDepthFails += baseline.getDepthFailCount();
            baselineNoRule += baseline.getNoRuleCount();
            baselineTime += baselineDuration.count();

            //Improved
            auto improvedStart = high_resolution_clock::now();
            ImprovedRules improvedRules;
            ImprovedProofSearch improved(improvedRules, 500);
            bool improvedResult = improved.prove(f);
            auto improvedEnd = high_resolution_clock::now();
            auto improvedDuration = duration_cast<nanoseconds>(improvedEnd - improvedStart);
            if(improvedResult) improvedProved++;
            improvedDepthFails += improved.getDepthFailCount();
            improvedNoRule += improved.getNoRuleCount();
            improvedTime += improvedDuration.count();
            
            if(!baselineResult)
                cout << "BASELINE FAILED: " << line << endl;
            if(!improvedResult)
                cout << "IMPROVED FAILED: " << line << endl;
            
        }
        catch(const std::exception &e)
        {
            cout << "Error: " << e.what() << endl;
        }
        count++;
   }

cout << "=== Baseline ===" << endl;
cout << "Proved: " << baselineProved << endl;
cout << "Depth limit hits: " << baselineDepthFails << endl;
cout << "No rule applies: " << baselineNoRule << endl;
cout << "Time (ns): " << baselineTime << endl;

cout << "=== Improved ===" << endl;
cout << "Proved: " << improvedProved << endl;
cout << "Depth limit hits: " << improvedDepthFails << endl;
cout << "No rule applies: " << improvedNoRule << endl;
cout << "Time (ns): " << improvedTime << endl;
    return 0;
};