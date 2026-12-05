#ifndef DISPLACEMENTSERVICE_H
#define DISPLACEMENTSERVICE_H

#include "../matrices/matrix.h"

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

struct DisplacementAnalysisItem {
    size_t index;
    double value;
    double absoluteValue;
    bool exceedsLimit;
};

struct DisplacementResult {
    std::vector<double> displacements;
    std::vector<DisplacementAnalysisItem> items;
    double safetyLimit;
    bool hasPhysicalDamage;
    size_t criticalCount;
};

class DisplacementService {
public:
    static constexpr double DEFAULT_SAFETY_LIMIT = 0.4;

    DisplacementResult calculateAndAnalyze(
        const Matrix& inverseMatrix,
        const std::vector<double>& b,
        double safetyLimit = DEFAULT_SAFETY_LIMIT
    ) const;

    void printReport(
        const DisplacementResult& result,
        const std::string& methodName = "",
        std::ostream& out = std::cout
    ) const;
};

#endif
