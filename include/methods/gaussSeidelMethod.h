
#ifndef GAUSSSEIDELMETHOD_H
#define GAUSSSEIDELMETHOD_H

#include "linearsystemmethod.h"

class GaussSeidelMethod : public LinearSystemMethod {
public:
    LinearSystemResult solve(
        const Matrix& A,
        const vector<double>& b,
        double epsilon,
        size_t maxIterations = 1000
    ) const override;
};

#endif
