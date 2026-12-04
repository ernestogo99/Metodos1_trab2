
#include "iterationstep.h"

using namespace std;

IterationStep::IterationStep(
    size_t iteration,
    const vector<double>& approximation,
    double error
) : iteration(iteration),
    approximation(approximation),
    error(error) {
}

size_t IterationStep::getIteration() const {
    return iteration;
}

const vector<double>& IterationStep::getApproximation() const {
    return approximation;
}

double IterationStep::getError() const {
    return error;
}
