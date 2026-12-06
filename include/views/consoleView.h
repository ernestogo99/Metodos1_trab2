#ifndef CONSOLEVIEW_H
#define CONSOLEVIEW_H

#include "../factory/factory.h"
#include "../matrices/matrix.h"
#include "../services/comparisonService.h"
#include "../services/displacementService.h"

#include <iostream>
#include <string>
#include <vector>

class ConsoleView {
public:
    explicit ConsoleView(std::ostream& out = std::cout);

    void showMainMenu() const;
    void showMethodsMenu() const;
    void showExitMessage() const;
    void showError(const std::string& message) const;

    void printSystemSummary(
        const Matrix& A,
        const std::vector<double>& b,
        double epsilon,
        const std::vector<double>& initialGuess = {}
    ) const;

    void printComparisonResults(
        const std::vector<MethodComparisonItem>& results
    ) const;

    void printMethodHistory(
        const std::string& methodName,
        const Matrix& A,
        const std::vector<double>& b,
        const LinearSystemResult& result
    ) const;

private:
    std::ostream& out;
};

#endif
