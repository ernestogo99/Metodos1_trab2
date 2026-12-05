#ifndef LINEARSYSTEMMETHOD_H
#define LINEARSYSTEMMETHOD_H

#include "../matrices/matrix.h"
#include "../results/linearSystemResult.h"

#include <cstddef>
#include <vector>

using namespace std;

class LinearSystemMethod {
protected:
    struct PermutedSystem {
        Matrix A;
        vector<double> b;
        vector<size_t> columnPermutation;
    };

    static void validateInputs(
        const Matrix& A,
        const vector<double>& b,
        double epsilon,
        size_t maxIterations,
        const vector<double>& initialGuess
    );

    static PermutedSystem prepareSystemByCriteria(
        const Matrix& A,
        const vector<double>& b,
        bool checkSassenfeld = false
    );

    static vector<double> permuteVector(
        const vector<double>& values,
        const vector<size_t>& columnPermutation
    );

    static vector<double> unpermuteVector(
        const vector<double>& values,
        const vector<size_t>& columnPermutation
    );

public:
    virtual ~LinearSystemMethod() = default;

    static bool satisfiesRowCriterion(const Matrix& A);
    static bool satisfiesSassenfeldCriterion(const Matrix& A);

    virtual LinearSystemResult solve(
        const Matrix& A,
        const vector<double>& b,
        double epsilon,
        size_t maxIterations = 1000,
        const vector<double>& initialGuess = {}
    ) const = 0;
};

#endif
