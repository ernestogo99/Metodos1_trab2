#include "linearSystemMethod.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

namespace {
bool hasZeroDiagonal(const Matrix& matrix) {
    size_t n = matrix.getRowCount();
    for (size_t i = 0; i < n; i++) {
        if (matrix.getElement(i, i) == 0.0) {
            return true;
        }
    }
    return false;
}

Matrix applyPermutations(
    const Matrix& A,
    const vector<size_t>& rowPerm,
    const vector<size_t>& colPerm
) {
    size_t n = A.getRowCount();
    Matrix result(n, n);
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < n; j++) {
            result.setElement(i, j, A.getElement(rowPerm[i], colPerm[j]));
        }
    }
    return result;
}

vector<double> applyRowPermutationToVector(
    const vector<double>& b,
    const vector<size_t>& rowPerm
) {
    vector<double> result(b.size(), 0.0);
    for (size_t i = 0; i < b.size(); i++) {
        result[i] = b[rowPerm[i]];
    }
    return result;
}

bool searchRowPermForRowCriterion(
    const Matrix& A,
    const vector<size_t>& colPerm,
    size_t rowPos,
    vector<bool>& usedRow,
    vector<size_t>& rowPerm
) {
    size_t n = A.getRowCount();
    if (rowPos == n) {
        return true;
    }

    for (size_t r = 0; r < n; r++) {
        if (usedRow[r]) {
            continue;
        }

        double diag = abs(A.getElement(r, colPerm[rowPos]));
        if (diag == 0.0) {
            continue;
        }

        double offDiagSum = 0.0;
        for (size_t j = 0; j < n; j++) {
            if (j != rowPos) {
                offDiagSum += abs(A.getElement(r, colPerm[j]));
            }
        }

        if ((offDiagSum / diag) < 1.0) {
            usedRow[r] = true;
            rowPerm[rowPos] = r;
            if (searchRowPermForRowCriterion(A, colPerm, rowPos + 1, usedRow, rowPerm)) {
                return true;
            }
            usedRow[r] = false;
        }
    }

    return false;
}

bool searchRowPermForSassenfeld(
    const Matrix& A,
    const vector<size_t>& colPerm,
    size_t rowPos,
    vector<bool>& usedRow,
    vector<size_t>& rowPerm,
    vector<double>& betas
) {
    size_t n = A.getRowCount();
    if (rowPos == n) {
        return true;
    }

    for (size_t r = 0; r < n; r++) {
        if (usedRow[r]) {
            continue;
        }

        double diag = abs(A.getElement(r, colPerm[rowPos]));
        if (diag == 0.0) {
            continue;
        }

        double sum = 0.0;
        for (size_t j = 0; j < n; j++) {
            if (j < rowPos) {
                sum += abs(A.getElement(r, colPerm[j])) * betas[j];
            } else if (j > rowPos) {
                sum += abs(A.getElement(r, colPerm[j]));
            }
        }

        double beta = sum / diag;
        if (beta < 1.0) {
            usedRow[r] = true;
            rowPerm[rowPos] = r;
            betas[rowPos] = beta;
            if (searchRowPermForSassenfeld(A, colPerm, rowPos + 1, usedRow, rowPerm, betas)) {
                return true;
            }
            usedRow[r] = false;
        }
    }

    return false;
}

bool findRowPermForCriteria(
    const Matrix& A,
    const vector<size_t>& colPerm,
    bool checkSassenfeld,
    vector<size_t>& rowPerm
) {
    size_t n = A.getRowCount();
    vector<bool> usedRow(n, false);
    rowPerm.assign(n, 0);

    if (searchRowPermForRowCriterion(A, colPerm, 0, usedRow, rowPerm)) {
        return true;
    }

    if (checkSassenfeld) {
        usedRow.assign(n, false);
        vector<double> betas(n, 1.0);
        if (searchRowPermForSassenfeld(A, colPerm, 0, usedRow, rowPerm, betas)) {
            return true;
        }
    }

    return false;
}

bool searchNonZeroDiagonalRowPerm(
    const Matrix& A,
    const vector<size_t>& colPerm,
    size_t rowPos,
    vector<bool>& usedRow,
    vector<size_t>& rowPerm
) {
    size_t n = A.getRowCount();
    if (rowPos == n) {
        return true;
    }

    for (size_t r = 0; r < n; r++) {
        if (!usedRow[r] && A.getElement(r, colPerm[rowPos]) != 0.0) {
            usedRow[r] = true;
            rowPerm[rowPos] = r;
            if (searchNonZeroDiagonalRowPerm(A, colPerm, rowPos + 1, usedRow, rowPerm)) {
                return true;
            }
            usedRow[r] = false;
        }
    }

    return false;
}
}

void LinearSystemMethod::validateInputs(
    const Matrix& A,
    const vector<double>& b,
    double epsilon,
    size_t maxIterations,
    const vector<double>& initialGuess
) {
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

    if (!initialGuess.empty()) {
        if (initialGuess.size() != n) {
            throw invalid_argument(
                "O vetor inicial x^0 deve possuir a mesma dimensao da matriz A."
            );
        }

        for (double value : initialGuess) {
            if (!isfinite(value)) {
                throw invalid_argument(
                    "O vetor inicial x^0 possui um valor nao finito."
                );
            }
        }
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
    }
}

bool LinearSystemMethod::satisfiesRowCriterion(const Matrix& A) {
    if (!A.isSquare()) {
        return false;
    }

    size_t n = A.getRowCount();
    for (size_t i = 0; i < n; i++) {
        double diag = abs(A.getElement(i, i));
        if (diag == 0.0) {
            return false;
        }

        double offDiagSum = 0.0;
        for (size_t j = 0; j < n; j++) {
            if (i != j) {
                offDiagSum += abs(A.getElement(i, j));
            }
        }

        if ((offDiagSum / diag) >= 1.0) {
            return false;
        }
    }

    return true;
}

bool LinearSystemMethod::satisfiesSassenfeldCriterion(const Matrix& A) {
    if (!A.isSquare()) {
        return false;
    }

    size_t n = A.getRowCount();
    vector<double> betas(n, 1.0);

    for (size_t i = 0; i < n; i++) {
        double diag = abs(A.getElement(i, i));
        if (diag == 0.0) {
            return false;
        }

        double sum = 0.0;
        for (size_t j = 0; j < n; j++) {
            if (j < i) {
                sum += abs(A.getElement(i, j)) * betas[j];
            } else if (j > i) {
                sum += abs(A.getElement(i, j));
            }
        }

        betas[i] = sum / diag;
        if (betas[i] >= 1.0) {
            return false;
        }
    }

    return true;
}

LinearSystemMethod::PermutedSystem LinearSystemMethod::prepareSystemByCriteria(
    const Matrix& A,
    const vector<double>& b,
    bool checkSassenfeld
) {
    size_t n = A.getRowCount();
    vector<size_t> identityPerm(n);
    iota(identityPerm.begin(), identityPerm.end(), 0);

    // Verifica se os criterios ja sao satisfeitos sem permutacao
    bool criteriaMet = checkSassenfeld
        ? (satisfiesRowCriterion(A) || satisfiesSassenfeldCriterion(A))
        : satisfiesRowCriterion(A);

    if (criteriaMet) {
        return {A, b, identityPerm};
    }

    // Tenta permutacao apenas de linhas para satisfazer o(s) criterio(s)
    vector<size_t> rowPerm(n, 0);
    if (findRowPermForCriteria(A, identityPerm, checkSassenfeld, rowPerm)) {
        return {
            applyPermutations(A, rowPerm, identityPerm),
            applyRowPermutationToVector(b, rowPerm),
            identityPerm
        };
    }

    // 3. Tenta permutacao de colunas (combinada com linhas) para satisfazer o(s) criterio(s)
    if (n <= 7) {
        vector<size_t> colPerm = identityPerm;
        while (next_permutation(colPerm.begin(), colPerm.end())) {
            if (findRowPermForCriteria(A, colPerm, checkSassenfeld, rowPerm)) {
                return {
                    applyPermutations(A, rowPerm, colPerm),
                    applyRowPermutationToVector(b, rowPerm),
                    colPerm
                };
            }
        }
    }

    // 4. Se nenhuma permutacao satisfaz os criterios, garante ao menos diagonal nao nula
    if (!hasZeroDiagonal(A)) {
        return {A, b, identityPerm};
    }

    vector<bool> usedRow(n, false);
    if (searchNonZeroDiagonalRowPerm(A, identityPerm, 0, usedRow, rowPerm)) {
        return {
            applyPermutations(A, rowPerm, identityPerm),
            applyRowPermutationToVector(b, rowPerm),
            identityPerm
        };
    }

    throw invalid_argument(
        "Nao foi possivel satisfazer os criterios ou eliminar os zeros da diagonal principal por permutacao."
    );
}

vector<double> LinearSystemMethod::permuteVector(
    const vector<double>& values,
    const vector<size_t>& columnPermutation
) {
    vector<double> result(values.size(), 0.0);
    for (size_t j = 0; j < values.size(); j++) {
        result[j] = values[columnPermutation[j]];
    }
    return result;
}

vector<double> LinearSystemMethod::unpermuteVector(
    const vector<double>& values,
    const vector<size_t>& columnPermutation
) {
    vector<double> result(values.size(), 0.0);
    for (size_t j = 0; j < values.size(); j++) {
        result[columnPermutation[j]] = values[j];
    }
    return result;
}
