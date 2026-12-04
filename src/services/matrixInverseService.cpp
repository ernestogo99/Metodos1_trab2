
#include "matrixinverseservice.h"

#include "identitymatrix.h"

#include <stdexcept>

using namespace std;

Matrix MatrixInverseService::calculateInverse(
    const Matrix& A,
    const LinearSystemMethod& method,
    double epsilon,
    size_t maxIterations
) const {


    if (!A.isSquare()) {
        throw invalid_argument(
            "Nao e possivel calcular a inversa de uma matriz nao quadrada."
        );
    }

    size_t n = A.getRowCount();


    IdentityMatrix identity(n);

    Matrix inverse(n, n);


    for (size_t column = 0; column < n; column++) {

        vector<double> b(n, 0.0);

        for (size_t row = 0; row < n; row++) {
            b[row] = identity.getElement(row, column);
        }

        LinearSystemResult result = method.solve(
            A,
            b,
            epsilon,
            maxIterations
        );

  
        if (!result.hasConverged()) {
            throw runtime_error(
                "Nao foi possivel calcular a inversa: "
                "um dos sistemas nao convergiu."
            );
        }

        const vector<double>& solution = result.getSolution();

        for (size_t row = 0; row < n; row++) {
            inverse.setElement(row, column, solution[row]);
        }
    }

    return inverse;
}
