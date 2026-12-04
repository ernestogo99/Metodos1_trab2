
#ifndef LINEARSYSTEMMETHOD_H
#define LINEARSYSTEMMETHOD_H

#include "../matrices/matrix.h"
#include "../results/linearsystemresult.h"

#include <cstddef>
#include <vector>

using namespace std;

class LinearSystemMethod {
public:
    virtual ~LinearSystemMethod() = default;

    virtual LinearSystemResult solve(
        const Matrix& A,
        const vector<double>& b,
        double epsilon,
        size_t maxIterations = 1000
    ) const = 0;
};

#endif
