
#include "linearsystemresult.h"

using namespace std;

LinearSystemResult::LinearSystemResult(
    const vector<double>& solution,
    const vector<IterationStep>& history,
    size_t totalIterations,
    double finalError,
    bool converged
) : solution(solution),
    history(history),
    totalIterations(totalIterations),
    finalError(finalError),
    converged(converged) {
}

const vector<double>& LinearSystemResult::getSolution() const {
    return solution;
}

const vector<IterationStep>& LinearSystemResult::getHistory() const {
    return history;
}

size_t LinearSystemResult::getTotalIterations() const {
    return totalIterations;
}

double LinearSystemResult::getFinalError() const {
    return finalError;
}

bool LinearSystemResult::hasConverged() const {
    return converged;
}
