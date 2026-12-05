#include "comparisonService.h"

#include "../matrices/identitymatrix.h"
#include "matrixInverseService.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>

double ComparisonService::calculateVectorResidual(
    const Matrix& A,
    const std::vector<double>& x,
    const std::vector<double>& b
) {
    std::vector<double> ax = A.multiply(x);
    double maxResidual = 0.0;
    for (size_t i = 0; i < b.size(); i++) {
        maxResidual = std::max(maxResidual, std::abs(ax[i] - b[i]));
    }
    return maxResidual;
}

double ComparisonService::calculateInverseResidual(
    const Matrix& A,
    const Matrix& inverse
) {
    Matrix product = A.multiply(inverse);
    IdentityMatrix identity(A.getRowCount());
    double maxResidual = 0.0;

    for (size_t i = 0; i < A.getRowCount(); i++) {
        for (size_t j = 0; j < A.getColumnCount(); j++) {
            double diff = std::abs(
                product.getElement(i, j) - identity.getElement(i, j)
            );
            maxResidual = std::max(maxResidual, diff);
        }
    }

    return maxResidual;
}

std::string ComparisonService::formatNumber(
    double value,
    int precision,
    bool forceScientific
) {
    if (std::isnan(value)) {
        return "NaN";
    }
    if (std::isinf(value)) {
        return (value < 0.0) ? "-Inf" : "Inf";
    }

    std::ostringstream oss;
    double absVal = std::abs(value);
    if (forceScientific || absVal >= 1e4 || (absVal > 0.0 && absVal < 1e-6)) {
        int sciPrecision = std::min(precision, 3);
        oss << std::scientific << std::setprecision(sciPrecision) << value;
    } else {
        oss << std::fixed << std::setprecision(precision) << value;
    }

    return oss.str();
}

std::string ComparisonService::fitColumn(
    const std::string& text,
    size_t width
) {
    if (width <= 1) {
        return text;
    }
    size_t maxContent = width - 1;
    if (text.length() > maxContent) {
        return text.substr(0, maxContent - 2) + "..";
    }
    return text;
}

std::vector<MethodComparisonItem> ComparisonService::compare(
    const Matrix& A,
    const std::vector<double>& b,
    const std::vector<MethodEntry>& methods,
    double epsilon,
    size_t maxIterations,
    double safetyLimit,
    const std::vector<double>& initialGuess
) const {
    if (!A.isSquare()) {
        throw std::invalid_argument(
            "A matriz A deve ser quadrada para comparacao dos metodos."
        );
    }

    MatrixInverseService inverseService;
    DisplacementService displacementService;
    std::vector<MethodComparisonItem> items;
    items.reserve(methods.size());

    size_t n = A.getRowCount();

    for (const auto& entry : methods) {
        if (!entry.method) {
            continue;
        }

        LinearSystemResult sysResult = entry.method->solve(
            A,
            b,
            epsilon,
            maxIterations,
            initialGuess
        );

        double sysResidual = calculateVectorResidual(A, sysResult.getSolution(), b);

        Matrix inverse(n, n);
        DisplacementResult dispResult{
            {},
            {},
            safetyLimit,
            false,
            0
        };
        double invResidual = std::numeric_limits<double>::quiet_NaN();
        double dispResidual = std::numeric_limits<double>::quiet_NaN();
        bool inverseOk = false;
        std::string errMsg;

        try {
            inverse = inverseService.calculateInverse(
                A,
                *entry.method,
                epsilon,
                maxIterations
            );
            invResidual = calculateInverseResidual(A, inverse);
            dispResult = displacementService.calculateAndAnalyze(
                inverse,
                b,
                safetyLimit
            );
            dispResidual = calculateVectorResidual(A, dispResult.displacements, b);
            inverseOk = true;
        } catch (const std::exception& error) {
            errMsg = error.what();
        }

        items.push_back({
            entry.name,
            std::move(sysResult),
            std::move(inverse),
            std::move(dispResult),
            sysResidual,
            invResidual,
            dispResidual,
            inverseOk,
            errMsg
        });
    }

    return items;
}

std::vector<MethodComparisonItem> ComparisonService::compare(
    const Matrix& A,
    const std::vector<double>& b,
    double epsilon,
    size_t maxIterations,
    double safetyLimit,
    const std::vector<double>& initialGuess
) const {
    std::vector<MethodEntry> methods = Factory::createDefaultMethods();
    return compare(A, b, methods, epsilon, maxIterations, safetyLimit, initialGuess);
}

void ComparisonService::printSummaryTable(
    const std::vector<MethodComparisonItem>& results,
    std::ostream& out
) const {
    const std::string separator(116, '=');

    out << '\n' << separator << '\n';
    out << "RESUMO COMPARATIVO DOS METODOS (ETAPA 7)\n";
    out << separator << '\n';
    out << std::left
        << std::setw(18) << "Metodo"
        << std::setw(12) << "Iteracoes"
        << std::setw(14) << "Erro Final"
        << std::setw(16) << "Residuo ||Ax-b||"
        << std::setw(18) << "Residuo ||AA^-1-I||"
        << std::setw(14) << "Convergencia"
        << "Danos Fisicos\n";
    out << std::string(116, '-') << '\n';

    for (const auto& item : results) {
        std::string convText = item.systemResult.hasConverged() ? "Convergiu" : "Nao convergiu";
        std::string damageText = "N/A";
        if (item.inverseCalculated) {
            damageText = item.displacementResult.hasPhysicalDamage
                ? ("CRITICO (" + std::to_string(item.displacementResult.criticalCount) + ")")
                : "SEGURO";
        } else if (!item.errorMessage.empty()) {
            damageText = "Falha inversa";
        }

        out << std::left
            << std::setw(18) << fitColumn(item.methodName, 18)
            << std::setw(12) << item.systemResult.getTotalIterations()
            << std::setw(14) << fitColumn(formatNumber(item.systemResult.getFinalError(), 3, true), 14)
            << std::setw(16) << fitColumn(formatNumber(item.systemResidual, 3, true), 16)
            << std::setw(18) << fitColumn(formatNumber(item.inverseResidual, 3, true), 18)
            << std::setw(14) << fitColumn(convText, 14)
            << damageText << '\n';
    }

    out << separator << '\n';
}

void ComparisonService::printInverseMatrices(
    const std::vector<MethodComparisonItem>& results,
    std::ostream& out
) const {
    std::ios_base::fmtflags originalFlags = out.flags();
    std::streamsize originalPrecision = out.precision();
    out << std::fixed << std::setprecision(8);

    out << "\n=== COMPARACAO DAS MATRIZES INVERSAS ===\n";

    for (const auto& item : results) {
        out << "\nMetodo: " << item.methodName << '\n';
        if (!item.inverseCalculated) {
            out << "Nao foi possivel calcular a inversa: " << item.errorMessage << '\n';
            continue;
        }

        for (size_t i = 0; i < item.inverseMatrix.getRowCount(); i++) {
            for (size_t j = 0; j < item.inverseMatrix.getColumnCount(); j++) {
                out << std::setw(14) << item.inverseMatrix.getElement(i, j);
            }
            out << '\n';
        }
    }

    out.flags(originalFlags);
    out.precision(originalPrecision);
}

void ComparisonService::printDisplacementComparison(
    const std::vector<MethodComparisonItem>& results,
    std::ostream& out
) const {
    DisplacementService displacementService;
    out << "\n=== COMPARACAO DOS DESLOCAMENTOS (d = A^-1 b) ===\n";

    for (const auto& item : results) {
        out << '\n';
        if (!item.inverseCalculated) {
            out << "Metodo: " << item.methodName
                << " | Deslocamentos indisponiveis (" << item.errorMessage << ")\n";
            continue;
        }

        displacementService.printReport(item.displacementResult, item.methodName, out);
        out << "Residuo ||Ad - b||_inf: "
            << formatNumber(item.displacementResidual, 3, true) << '\n';
    }
}

void ComparisonService::printDetailedReport(
    const std::vector<MethodComparisonItem>& results,
    std::ostream& out
) const {
    printSummaryTable(results, out);
    printInverseMatrices(results, out);
    printDisplacementComparison(results, out);
}
