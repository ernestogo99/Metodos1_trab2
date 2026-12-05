#ifndef JACOBIMETHOD_H
#define JACOBIMETHOD_H

#include "linearSystemMethod.h"

class JacobiMethod : public LinearSystemMethod {
public:
    LinearSystemResult solve(
        const Matrix& A,
        const vector<double>& b,
        double epsilon,
        size_t maxIterations = 1000,
        const vector<double>& initialGuess = {}
    ) const override;
};

#endif
