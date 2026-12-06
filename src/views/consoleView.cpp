#include "consoleView.h"

#include <iomanip>
#include <string>
#include <algorithm>
#include <cmath>

ConsoleView::ConsoleView(std::ostream& out) : out(out) {}

void ConsoleView::showMainMenu() const {
    const std::string line(44, '=');
    out << '\n' << line << '\n'
        << "        METODOS NUMERICOS - TEMA 2\n"
        << line << '\n'
        << "1. Testes com valores padrao\n"
        << "2. Executar com entradas personalizadas\n"
        << "0. Sair\n"
        << line << '\n';
}

void ConsoleView::showMethodsMenu() const {
    const std::string line(44, '=');
    out << '\n' << line << '\n'
        << "            MENU DE METODOS\n"
        << line << '\n'
        << "1. Gauss-Jacobi\n"
        << "2. Gauss-Seidel\n"
        << "3. Comparar todos os metodos\n"
        << "0. Voltar\n"
        << line << '\n';
}

void ConsoleView::showExitMessage() const {
    out << "\nEncerrando aplicacao. Ate logo!\n";
}

void ConsoleView::showError(const std::string& message) const {
    out << "\n[ERRO] " << message << '\n';
}

void ConsoleView::printSystemSummary(
    const Matrix& A,
    const std::vector<double>& b,
    double epsilon
) const {
    std::ios_base::fmtflags flags = out.flags();
    std::streamsize prec = out.precision();

    out << "\n--- Sistema configurado ---\n";
    out << "Dimensao n = " << A.getRowCount()
        << " | Precisao (epsilon) = " << std::scientific << std::setprecision(2) << epsilon << '\n';
    out.flags(flags);
    out.precision(prec);

    out << std::fixed << std::setprecision(6);
    out << "Matriz A:\n";
    for (size_t i = 0; i < A.getRowCount(); i++) {
        for (size_t j = 0; j < A.getColumnCount(); j++) {
            out << std::setw(12) << A.getElement(i, j);
        }
        out << '\n';
    }

    out << "Vetor b:\n";
    for (size_t i = 0; i < b.size(); i++) {
        out << "  b[" << (i + 1) << "] = " << b[i] << '\n';
    }

    out.flags(flags);
    out.precision(prec);
}

void ConsoleView::printSingleMethodResult(
    const std::string& methodName,
    const LinearSystemResult& sysResult,
    const Matrix& inverseMatrix,
    double inverseResidual,
    const DisplacementResult& dispResult,
    double displacementResidual
) const {
    std::ios_base::fmtflags flags = out.flags();
    std::streamsize prec = out.precision();

    out << "\n============================================\n"
        << "RESULTADO - " << methodName << "\n"
        << "============================================\n"
        << "Convergiu: " << (sysResult.hasConverged() ? "Sim" : "Nao") << '\n'
        << "Iteracoes (ultimo sistema): " << sysResult.getTotalIterations() << '\n'
        << std::scientific << std::setprecision(3)
        << "Erro final (ultimo sistema): " << sysResult.getFinalError() << '\n'
        << "Residuo ||A * A^-1 - I||_inf: " << inverseResidual << '\n'
        << "Residuo ||A * d - b||_inf: " << displacementResidual << '\n';

    out.flags(flags);
    out.precision(prec);
    out << std::fixed << std::setprecision(8);

    out << "\nMatriz Inversa (A^-1):\n";
    for (size_t i = 0; i < inverseMatrix.getRowCount(); i++) {
        for (size_t j = 0; j < inverseMatrix.getColumnCount(); j++) {
            out << std::setw(14) << inverseMatrix.getElement(i, j);
        }
        out << '\n';
    }

    out << '\n';
    DisplacementService displacementService;
    displacementService.printReport(dispResult, methodName, out);

    out.flags(flags);
    out.precision(prec);
}

void ConsoleView::printComparisonResults(
    const std::vector<MethodComparisonItem>& results
) const {
    ComparisonService comparisonService;
    comparisonService.printDetailedReport(results, out);
}

namespace {
double computeStepResidual(
    const Matrix& A,
    const std::vector<double>& x,
    const std::vector<double>& rhs
) {
    std::vector<double> ax = A.multiply(x);
    double maxRes = 0.0;
    for (size_t i = 0; i < rhs.size(); i++) {
        maxRes = std::max(maxRes, std::abs(ax[i] - rhs[i]));
    }
    return maxRes;
}
}

void ConsoleView::printColumnHistories(
    const std::string& methodName,
    const Matrix& A,
    const std::vector<std::vector<double>>& columnRhsVectors,
    const std::vector<LinearSystemResult>& columnResults
) const {
    if (columnResults.empty()) {
        return;
    }

    std::ios_base::fmtflags flags = out.flags();
    std::streamsize prec = out.precision();

    size_t n = A.getRowCount();
    const size_t iterColWidth = 8;
    const size_t valColWidth = 14;
    const size_t metricColWidth = 16;
    const size_t totalWidth = iterColWidth + (n * valColWidth) + (2 * metricColWidth);

    const std::string doubleLine(totalWidth, '=');
    const std::string dashLine(totalWidth, '-');

    for (size_t col = 0; col < columnResults.size(); col++) {
        const LinearSystemResult& res = columnResults[col];
        const std::vector<double>& rhs = (col < columnRhsVectors.size())
            ? columnRhsVectors[col]
            : std::vector<double>(n, 0.0);

        out << '\n' << doubleLine << '\n'
            << "HISTORICO DE ITERACOES - " << methodName
            << " | COLUNA " << (col + 1)
            << " (" << (res.hasConverged() ? "Convergiu" : "Nao convergiu") << ")\n"
            << doubleLine << '\n';

        out << std::left << std::setw(iterColWidth) << "Iter.";
        for (size_t i = 0; i < n; i++) {
            out << std::setw(valColWidth) << ("x" + std::to_string(i + 1));
        }
        out << std::setw(metricColWidth) << "Erro"
            << "Residuo ||Ax-e||\n";
        out << dashLine << '\n';

        for (const IterationStep& step : res.getHistory()) {
            const std::vector<double>& currApprox = step.getApproximation();
            double stepRes = computeStepResidual(A, currApprox, rhs);

            out << std::left << std::setw(iterColWidth) << step.getIteration();
            out << std::fixed << std::setprecision(8);
            for (size_t i = 0; i < currApprox.size(); i++) {
                out << std::setw(valColWidth) << currApprox[i];
            }

            out << std::scientific << std::setprecision(3)
                << std::setw(metricColWidth) << step.getError()
                << stepRes << '\n';

            out.flags(flags);
            out.precision(prec);
        }

        out << doubleLine << '\n';
    }

    out.flags(flags);
    out.precision(prec);
}