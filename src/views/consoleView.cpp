#include "consoleView.h"

#include <iomanip>
#include <string>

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

void ConsoleView::printColumnHistories(
    const std::string& methodName,
    const std::vector<LinearSystemResult>& columnResults
) const {
    if (columnResults.empty()) {
        return;
    }

    std::ios_base::fmtflags flags = out.flags();
    std::streamsize prec = out.precision();

    out << "\n=== HISTORICO DE ITERACOES POR COLUNA (" << methodName << ") ===\n";

    for (size_t col = 0; col < columnResults.size(); col++) {
        const LinearSystemResult& res = columnResults[col];
        out << "\n-- Coluna " << (col + 1)
            << " (Iteracoes: " << res.getTotalIterations()
            << ", Convergiu: " << (res.hasConverged() ? "Sim" : "Nao") << ") --\n";

        for (const IterationStep& step : res.getHistory()) {
            out << "  Iter. " << std::setw(3) << step.getIteration() << ": ";
            out << std::fixed << std::setprecision(8);
            for (double val : step.getApproximation()) {
                out << std::setw(13) << val;
            }
            out << " | Erro: "
                << std::scientific << std::setprecision(3) << step.getError() << '\n';
        }
    }

    out.flags(flags);
    out.precision(prec);
}