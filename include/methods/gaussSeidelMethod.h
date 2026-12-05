#ifndef GAUSSSEIDELMETHOD_H
#define GAUSSSEIDELMETHOD_H

#include "linearSystemMethod.h"

class GaussSeidelMethod : public LinearSystemMethod {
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
