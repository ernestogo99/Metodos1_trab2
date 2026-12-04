
#ifndef IDENTITYMATRIX_H
#define IDENTITYMATRIX_H

#include "matrix.h"

class IdentityMatrix : public Matrix {
public:
    explicit IdentityMatrix(size_t dimension);
};

#endif
