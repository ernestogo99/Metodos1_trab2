
#ifndef ITERATIONSTEP_H
#define ITERATIONSTEP_H

#include <vector>

using namespace std;

class IterationStep {
private:
    size_t iteration;
    vector<double> approximation;
    double error;

public:
    IterationStep(
        size_t iteration,
        const vector<double>& approximation,
        double error
    );

    size_t getIteration() const;
    const vector<double>& getApproximation() const;
    double getError() const;
};

#endif
