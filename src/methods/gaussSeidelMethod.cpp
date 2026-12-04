
#include "gaussSeidelMethod.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

using namespace std;

LinearSystemResult GaussSeidelMethod::solve(
    const Matrix& A,
    const vector<double>& b,
    double epsilon,
    size_t maxIterations
) const {


    if (!A.isSquare()) {
        throw invalid_argument(
            "A matriz dos coeficientes deve ser quadrada."
        );
    }

    size_t n = A.getRowCount();

    if (b.size() != n) {
        throw invalid_argument(
            "O vetor b deve possuir a mesma dimensao da matriz A."
        );
    }


    if (!isfinite(epsilon) || epsilon <= 0.0) {
        throw invalid_argument(
            "A precisao deve ser um numero positivo e finito."
        );
    }

    if (maxIterations == 0) {
        throw invalid_argument(
            "O limite de iteracoes deve ser maior que zero."
        );
    }


    for (size_t i = 0; i < n; i++) {
        if (!isfinite(b[i])) {
            throw invalid_argument(
                "O vetor b possui um valor nao finito."
            );
        }

        for (size_t j = 0; j < n; j++) {
            if (!isfinite(A.getElement(i, j))) {
                throw invalid_argument(
                    "A matriz A possui um valor nao finito."
                );
            }
        }

        if (A.getElement(i, i) == 0.0) {
            throw invalid_argument(
                "A diagonal principal nao pode possuir elementos iguais a zero."
            );
        }
    }


    vector<double> current(n, 0.0);

    vector<IterationStep> history;

    double error = 0.0;
    bool converged = false;
    size_t iteration = 0;


    for (iteration = 1; iteration <= maxIterations; iteration++) {

        vector<double> previous = current;

   
        for (size_t i = 0; i < n; i++) {

            double sum = 0.0;

            for (size_t j = 0; j < n; j++) {
                if (i != j) {
                    sum += A.getElement(i, j) * current[j];
                }
            }

            current[i] = (
                b[i] - sum
            ) / A.getElement(i, i);

            if (!isfinite(current[i])) {
                throw runtime_error(
                    "O metodo de Gauss-Seidel gerou uma aproximacao nao finita."
                );
            }
        }

        error = 0.0;

        for (size_t i = 0; i < n; i++) {
            error = max(
                error,
                abs(current[i] - previous[i])
            );
        }

  
        history.emplace_back(iteration, current, error);

   
        if (error <= epsilon) {
            converged = true;
            break;
        }
    }


    return LinearSystemResult(
        current,
        history,
        iteration,
        error,
        converged
    );
}
