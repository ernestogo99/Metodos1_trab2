#include "gaussSeidelMethod.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

using namespace std;

LinearSystemResult GaussSeidelMethod::solve(
    const Matrix& A,
    const vector<double>& b,
    double epsilon,
    size_t maxIterations,
    const vector<double>& initialGuess
) const {
    validateInputs(A, b, epsilon, maxIterations, initialGuess);

    PermutedSystem permuted = prepareSystemByCriteria(A, b, true);
    const Matrix& workA = permuted.A;
    const vector<double>& workB = permuted.b;
    const vector<size_t>& colPerm = permuted.columnPermutation;

    size_t n = workA.getRowCount();

    vector<double> current(n, 0.0);
    if (initialGuess.empty()) {
        // Isolamento automatico: x_i^(0) = b_i / a_ii
        for (size_t i = 0; i < n; i++) {
            current[i] = workB[i] / workA.getElement(i, i);
        }
    } else {
        current = permuteVector(initialGuess, colPerm);
    }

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
                    sum += workA.getElement(i, j) * current[j];
                }
            }

            current[i] = (workB[i] - sum) / workA.getElement(i, i);

            if (!isfinite(current[i])) {
                throw runtime_error(
                    "O metodo de Gauss-Seidel gerou uma aproximacao nao finita."
                );
            }
        }

        error = 0.0;
        for (size_t i = 0; i < n; i++) {
            error = max(error, abs(current[i] - previous[i]));
        }

        history.emplace_back(iteration, unpermuteVector(current, colPerm), error);

        if (error <= epsilon) {
            converged = true;
            break;
        }
    }

    return LinearSystemResult(
        unpermuteVector(current, colPerm),
        history,
        iteration,
        error,
        converged
    );
}
