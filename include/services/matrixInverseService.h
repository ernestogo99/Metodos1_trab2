
#ifndef MATRIXINVERSESERVICE_H
#define MATRIXINVERSESERVICE_H

#include "../matrices/matrix.h"
#include "../methods/linearsystemmethod.h"

class MatrixInverseService {
public:
    Matrix calculateInverse(
        const Matrix& A,
        const LinearSystemMethod& method,
        double epsilon,
        size_t maxIterations = 1000
    ) const;
};

#endif
