
#ifndef LINEARSYSTEMRESULT_H
#define LINEARSYSTEMRESULT_H

#include "IterationStep.h"

#include <vector>

using namespace std;

class LinearSystemResult {
private:
    vector<double> solution;
    vector<IterationStep> history;
    size_t totalIterations;
    double finalError;
    bool converged;

public:
    LinearSystemResult(
        const vector<double>& solution,
        const vector<IterationStep>& history,
        size_t totalIterations,
        double finalError,
        bool converged
    );

    const vector<double>& getSolution() const;
    const vector<IterationStep>& getHistory() const;
    size_t getTotalIterations() const;
    double getFinalError() const;
    bool hasConverged() const;
};

#endif
