
#include "identitymatrix.h"

#include <stdexcept>

using namespace std;

IdentityMatrix::IdentityMatrix(size_t dimension)
    : Matrix(dimension, dimension, 0.0) {

    if (dimension == 0) {
        throw invalid_argument(
            "A dimensao da matriz identidade deve ser maior que zero."
        );
    }

    for (size_t i = 0; i < dimension; i++) {
        setElement(i, i, 1.0);
    }
}
