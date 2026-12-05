#include "matrix.h"
#include "identitymatrix.h"
#include "jacobiMethod.h"
#include "gaussSeidelMethod.h"
#include "matrixInverseService.h"
#include "displacementService.h"
#include "comparisonService.h"
#include "factory.h"
#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

void printMatrix(const Matrix& matrix) {
    for (size_t i = 0; i < matrix.getRowCount(); i++) {
        for (size_t j = 0; j < matrix.getColumnCount(); j++) {
            cout << setw(12) << matrix.getElement(i, j);
        }

        cout << endl;
    }
}


int main() {
    try {

        Matrix A({
            {5, 3, 1},
            {5, 6, 1},
            {1, 6, 7}
        });

        cout << "=== TESTE DA CLASSE MATRIX ===\n\n";


        cout << "Linhas: " << A.getRowCount() << endl;
        cout << "Colunas: " << A.getColumnCount() << endl;
        cout << "Matriz quadrada: "
             << (A.isSquare() ? "Sim" : "Nao") << endl;


        cout << "\nElemento A[0][0]: "
             << A.getElement(0, 0) << endl;


        A.setElement(0, 0, 10);

        cout << "Novo elemento A[0][0]: "
             << A.getElement(0, 0) << endl;


        A.setElement(0, 0, 5);


        vector<double> b = {1, 2, 3};

        vector<double> result = A.multiply(b);

        cout << "\nMultiplicacao A * b:\n";

        for (double value : result) {
            cout << value << endl;
        }

        Matrix C = A.multiply(A);

        cout << "\nMultiplicacao A * A:\n";

        for (size_t i = 0; i < C.getRowCount(); i++) {
            for (size_t j = 0; j < C.getColumnCount(); j++) {
                cout << C.getElement(i, j) << "\t";
            }

            cout << endl;
        }


        cout << "\n=== TESTE DE VALIDACOES ===\n";

        try {
            Matrix invalid(2, 2);
            A.multiply(invalid);
        }
        catch (const invalid_argument& error) {
            cout << "Erro de dimensoes identificado: "
                 << error.what() << endl;
        }

        try {
            A.getElement(5, 5);
        }
        catch (const out_of_range& error) {
            cout << "Erro de indice identificado: "
                 << error.what() << endl;
        }



    }
    catch (const exception& error) {
        cerr << "Erro: " << error.what() << endl;
        return 1;
    }







    try {
        IdentityMatrix identity(3);

        cout << "=== MATRIZ IDENTIDADE ===\n\n";

        for (size_t i = 0; i < identity.getRowCount(); i++) {
            for (size_t j = 0; j < identity.getColumnCount(); j++) {
                cout << identity.getElement(i, j) << "\t";
            }

            cout << endl;
        }

    } catch (const exception& error) {
        cerr << "Erro: " << error.what() << endl;
        return 1;
    }
        cout << "\nTestes finalizados.\n";


      try {
        Matrix A({
            {5, 3, 1},
            {5, 6, 1},
            {1, 6, 7}
        });

        vector<double> b = {1, 2, 3};

        double epsilon = 0.000001;

        JacobiMethod jacobi;

        LinearSystemResult result = jacobi.solve(
            A,
            b,
            epsilon
        );

        cout << fixed << setprecision(8);

        cout << "=== METODO DE GAUSS-JACOBI ===\n\n";

        cout << "Convergiu: "
             << (result.hasConverged() ? "Sim" : "Nao")
             << endl;

        cout << "Total de iteracoes: "
             << result.getTotalIterations()
             << endl;

        cout << "Erro final: "
             << result.getFinalError()
             << endl;

        cout << "\nSolucao:\n";

        for (size_t i = 0; i < result.getSolution().size(); i++) {
            cout << "x" << i + 1 << " = "
                 << result.getSolution()[i] << endl;
        }

        cout << "\nHistorico das iteracoes:\n";

        for (const IterationStep& step : result.getHistory()) {

            cout << "Iteracao " << step.getIteration() << ": ";

            for (double value : step.getApproximation()) {
                cout << value << "\t";
            }

            cout << "| Erro: " << step.getError() << endl;
        }

    } catch (const exception& error) {
        cerr << "Erro: " << error.what() << endl;
        return 1;
    }


     try {
        Matrix A({
            {5, 3, 1},
            {5, 6, 1},
            {1, 6, 7}
        });

        vector<double> b = {1, 2, 3};

        double epsilon = 0.000001;

        GaussSeidelMethod gaussSeidel;

        LinearSystemResult result = gaussSeidel.solve(
            A,
            b,
            epsilon
        );

        cout << fixed << setprecision(8);

        cout << "=== METODO DE GAUSS-SEIDEL ===\n\n";

        cout << "Convergiu: "
             << (result.hasConverged() ? "Sim" : "Nao")
             << endl;

        cout << "Total de iteracoes: "
             << result.getTotalIterations()
             << endl;

        cout << "Erro final: "
             << result.getFinalError()
             << endl;

        cout << "\nSolucao:\n";

        for (size_t i = 0; i < result.getSolution().size(); i++) {
            cout << "x" << i + 1 << " = "
                 << result.getSolution()[i] << endl;
        }

        cout << "\nHistorico das iteracoes:\n";

        for (const IterationStep& step : result.getHistory()) {

            cout << "Iteracao " << step.getIteration() << ": ";

            for (double value : step.getApproximation()) {
                cout << value << "\t";
            }

            cout << "| Erro: " << step.getError() << endl;
        }

    } catch (const exception& error) {
        cerr << "Erro: " << error.what() << endl;
        return 1;
    }


     try {
        Matrix A({
            {5, 3, 1},
            {5, 6, 1},
            {1, 6, 7}
        });

        double epsilon = 0.000001;

        MatrixInverseService inverseService;

        JacobiMethod jacobi;
        GaussSeidelMethod gaussSeidel;

        cout << fixed << setprecision(8);

        cout << "=== INVERSA PELO METODO DE JACOBI ===\n\n";

        Matrix inverseJacobi = inverseService.calculateInverse(
            A,
            jacobi,
            epsilon
        );

        printMatrix(inverseJacobi);


        cout << "\n=== INVERSA PELO METODO DE GAUSS-SEIDEL ===\n\n";

        Matrix inverseGaussSeidel = inverseService.calculateInverse(
            A,
            gaussSeidel,
            epsilon
        );

        printMatrix(inverseGaussSeidel);

    } catch (const exception& error) {
        cerr << "Erro: " << error.what() << endl;
        return 1;
    }

    try {
        Matrix A({
            {5, 3, 1},
            {5, 6, 1},
            {1, 6, 7}
        });

        vector<double> b = {1, 2, 3};
        double solverEpsilon = 0.000001;

        MatrixInverseService inverseService;
        DisplacementService displacementService;

        cout << "\n=== ETAPA 6: DESLOCAMENTOS COM FACTORY (LIMITE PADRAO 0.4 cm) ===\n\n";

        vector<MethodEntry> methods = Factory::createDefaultMethods();

        for (const auto& entry : methods) {
            Matrix inverse = inverseService.calculateInverse(
                A,
                *entry.method,
                solverEpsilon
            );

            DisplacementResult defaultResult = displacementService.calculateAndAnalyze(
                inverse,
                b
            );

            displacementService.printReport(defaultResult, entry.name);
            cout << endl;
        }

        cout << "\n=== ETAPA 7: COMPARACAO COMPLETA DOS METODOS (FACTORY + COMPARISON SERVICE) ===\n";

        ComparisonService comparisonService;
        vector<MethodComparisonItem> referenceComparison = comparisonService.compare(
            A,
            b,
            solverEpsilon
        );
        comparisonService.printDetailedReport(referenceComparison);

        cout << "\n=== TESTE: CRITERIOS DE CONVERGENCIA (LINHAS E SASSENFELD) ===\n\n";
        cout << "Matriz de referencia - Criterio das linhas: "
             << (LinearSystemMethod::satisfiesRowCriterion(A) ? "Sim" : "Nao") << endl;
        cout << "Matriz de referencia - Criterio de Sassenfeld: "
             << (LinearSystemMethod::satisfiesSassenfeldCriterion(A) ? "Sim" : "Nao") << endl;

        cout << "\n=== TESTE: ISOLAMENTO AUTOMATICO DO GAUSS-SEIDEL (x_i^0 = b_i / a_ii) ===\n\n";
        auto seidelMethod = Factory::createMethod(MethodType::GaussSeidel);
        LinearSystemResult autoInitResult = seidelMethod->solve(A, b, solverEpsilon);
        LinearSystemResult zeroInitResult = seidelMethod->solve(A, b, solverEpsilon, 1000, {0.0, 0.0, 0.0});
        cout << "Iteracoes com x^0 automatico (b_i/a_ii): " << autoInitResult.getTotalIterations() << endl;
        cout << "Iteracoes com x^0 = {0, 0, 0}:          " << zeroInitResult.getTotalIterations() << endl;

        cout << "\n=== TESTE: PERMUTACAO DE LINHAS PARA CRITERIOS (LINHAS / SASSENFELD) ===\n";
        Matrix partialPivotMatrix({
            {0, 6, 1},
            {5, 3, 1},
            {1, 6, 7}
        });
        vector<MethodComparisonItem> partialPivotComparison = comparisonService.compare(
            partialPivotMatrix,
            b,
            solverEpsilon
        );
        comparisonService.printSummaryTable(partialPivotComparison);

        cout << "\n=== TESTE: PERMUTACAO DE LINHAS/COLUNAS PARA CRITERIOS ===\n";
        Matrix totalPivotMatrix({
            {0, 2, 1},
            {5, 0, 0},
            {0, 5, 0}
        });
        vector<MethodComparisonItem> totalPivotComparison = comparisonService.compare(
            totalPivotMatrix,
            b,
            solverEpsilon
        );
        comparisonService.printSummaryTable(totalPivotComparison);
        comparisonService.printDisplacementComparison(totalPivotComparison);

    } catch (const exception& error) {
        cerr << "Erro: " << error.what() << endl;
        return 1;
    }

    return 0;
}
