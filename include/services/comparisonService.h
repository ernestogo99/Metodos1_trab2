#ifndef COMPARISONSERVICE_H
#define COMPARISONSERVICE_H

#include "../factory/factory.h"
#include "../matrices/matrix.h"
#include "../results/linearSystemResult.h"
#include "displacementService.h"

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

struct MethodComparisonItem {
    std::string methodName;
    LinearSystemResult systemResult;
    Matrix inverseMatrix;
    DisplacementResult displacementResult;
    double systemResidual;
    double inverseResidual;
    double displacementResidual;
    bool inverseCalculated;
    std::string errorMessage;
};

class ComparisonService {
public:
    std::vector<MethodComparisonItem> compare(
        const Matrix& A,
        const std::vector<double>& b,
        const std::vector<MethodEntry>& methods,
        double epsilon = 1e-6,
        size_t maxIterations = 1000,
        double safetyLimit = DisplacementService::DEFAULT_SAFETY_LIMIT,
        const std::vector<double>& initialGuess = {}
    ) const;

    std::vector<MethodComparisonItem> compare(
        const Matrix& A,
        const std::vector<double>& b,
        double epsilon = 1e-6,
        size_t maxIterations = 1000,
        double safetyLimit = DisplacementService::DEFAULT_SAFETY_LIMIT,
        const std::vector<double>& initialGuess = {}
    ) const;

    void printSummaryTable(
        const std::vector<MethodComparisonItem>& results,
        std::ostream& out = std::cout
    ) const;

    void printInverseMatrices(
        const std::vector<MethodComparisonItem>& results,
        std::ostream& out = std::cout
    ) const;

    void printDisplacementComparison(
        const std::vector<MethodComparisonItem>& results,
        std::ostream& out = std::cout
    ) const;

    void printDetailedReport(
        const std::vector<MethodComparisonItem>& results,
        std::ostream& out = std::cout
    ) const;

private:
    static double calculateVectorResidual(
        const Matrix& A,
        const std::vector<double>& x,
        const std::vector<double>& b
    );

    static double calculateInverseResidual(
        const Matrix& A,
        const Matrix& inverse
    );

    static std::string formatNumber(
        double value,
        int precision = 8,
        bool forceScientific = false
    );

    static std::string fitColumn(
        const std::string& text,
        size_t width
    );
};

#endif
