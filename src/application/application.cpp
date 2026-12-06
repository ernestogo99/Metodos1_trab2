#include "application.h"

#include "../factory/factory.h"
#include "../matrices/identitymatrix.h"
#include "../services/comparisonService.h"
#include "../services/displacementService.h"
#include "../services/matrixInverseService.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {
double computeSystemResidual(
    const Matrix& A,
    const std::vector<double>& x,
    const std::vector<double>& b
) {
    std::vector<double> ax = A.multiply(x);
    double maxRes = 0.0;
    for (size_t i = 0; i < b.size(); i++) {
        maxRes = std::max(maxRes, std::abs(ax[i] - b[i]));
    }
    return maxRes;
}

double computeInverseResidual(
    const Matrix& A,
    const Matrix& inverse
) {
    Matrix prod = A.multiply(inverse);
    IdentityMatrix identity(A.getRowCount());
    double maxRes = 0.0;
    for (size_t i = 0; i < A.getRowCount(); i++) {
        for (size_t j = 0; j < A.getColumnCount(); j++) {
            maxRes = std::max(
                maxRes,
                std::abs(prod.getElement(i, j) - identity.getElement(i, j))
            );
        }
    }
    return maxRes;
}
}

Application::Application(std::istream& in, std::ostream& out)
    : in(in), out(out), view(out) {}

int Application::run() {
    while (true) {
        view.showMainMenu();
        int option = SimulationInput::readMenuOption(in, out, 0, 2);

        if (option == 0) {
            view.showExitMessage();
            return 0;
        }

        try {
            if (option == 1) {
                handleDefaultFlow();
            } else if (option == 2) {
                handleCustomFlow();
            }
        } catch (const std::exception& ex) {
            view.showError(ex.what());
        }
    }
}

void Application::handleDefaultFlow() {
    SimulationConfig config = SimulationInput::readDefaultConfig(in, out);
    view.printSystemSummary(config.A, config.b, config.epsilon);

    while (true) {
        view.showMethodsMenu();
        int choice = SimulationInput::readMenuOption(in, out, 0, 3);

        if (choice == 0) {
            return;
        }

        if (choice == 1) {
            executeMethodFlow(MethodType::Jacobi, config);
        } else if (choice == 2) {
            executeMethodFlow(MethodType::GaussSeidel, config);
        } else if (choice == 3) {
            executeComparisonFlow(config);
        }
    }
}

void Application::handleCustomFlow() {
    SimulationConfig config = SimulationInput::readCustomConfig(in, out);
    view.printSystemSummary(config.A, config.b, config.epsilon);

    while (true) {
        view.showMethodsMenu();
        int choice = SimulationInput::readMenuOption(in, out, 0, 3);

        if (choice == 0) {
            return;
        }

        if (choice == 1) {
            executeMethodFlow(MethodType::Jacobi, config);
        } else if (choice == 2) {
            executeMethodFlow(MethodType::GaussSeidel, config);
        } else if (choice == 3) {
            executeComparisonFlow(config);
        }
    }
}

void Application::executeComparisonFlow(
    const SimulationConfig& config
) const {
    ComparisonService comparisonService;
    std::vector<MethodComparisonItem> results = comparisonService.compare(
        config.A,
        config.b,
        config.epsilon,
        config.maxIterations,
        config.safetyLimit,
        config.initialGuess
    );
    view.printComparisonResults(results);
}

void Application::executeMethodFlow(
    MethodType methodType,
    const SimulationConfig& config
) const {
    if (!config.A.isSquare()) {
        throw std::invalid_argument(
            "A matriz A deve ser quadrada para calcular a inversa e os deslocamentos."
        );
    }

    std::string methodName = Factory::getMethodName(methodType);
    std::unique_ptr<LinearSystemMethod> method = Factory::createMethod(methodType);

    size_t n = config.A.getRowCount();
    IdentityMatrix identity(n);
    Matrix inverse(n, n, 0.0);
    std::vector<std::vector<double>> columnRhsVectors;
    columnRhsVectors.reserve(n);
    std::vector<LinearSystemResult> columnResults;
    columnResults.reserve(n);

    for (size_t col = 0; col < n; col++) {
        std::vector<double> ek(n, 0.0);
        for (size_t row = 0; row < n; row++) {
            ek[row] = identity.getElement(row, col);
        }

        LinearSystemResult colResult = method->solve(
            config.A,
            ek,
            config.epsilon,
            config.maxIterations,
            config.initialGuess
        );

        if (!colResult.hasConverged()) {
            throw std::runtime_error(
                "O metodo " + methodName + " nao convergiu na coluna " +
                std::to_string(col + 1) + "."
            );
        }

        const std::vector<double>& sol = colResult.getSolution();
        for (size_t row = 0; row < n; row++) {
            inverse.setElement(row, col, sol[row]);
        }

        columnRhsVectors.push_back(std::move(ek));
        columnResults.push_back(std::move(colResult));
    }

    DisplacementService displacementService;
    DisplacementResult dispResult = displacementService.calculateAndAnalyze(
        inverse,
        config.b,
        config.safetyLimit
    );

    double invResidual = computeInverseResidual(config.A, inverse);
    double dispResidual = computeSystemResidual(config.A, dispResult.displacements, config.b);

    view.printSingleMethodResult(
        methodName,
        columnResults.back(),
        inverse,
        invResidual,
        dispResult,
        dispResidual
    );

    view.printColumnHistories(methodName, config.A, columnRhsVectors, columnResults);
}