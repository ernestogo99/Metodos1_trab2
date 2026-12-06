#include "simulationInput.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {
void clearInvalidInput(std::istream& in) {
    in.clear();
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

double readPositiveDouble(
    std::istream& in,
    std::ostream& out,
    const std::string& prompt
) {
    while (true) {
        out << prompt;
        double value = 0.0;
        if (in >> value && std::isfinite(value) && value > 0.0) {
            return value;
        }
        out << "Entrada invalida. Informe um numero positivo e finito.\n";
        clearInvalidInput(in);
    }
}

size_t readDimension(
    std::istream& in,
    std::ostream& out,
    const std::string& prompt
) {
    while (true) {
        out << prompt;
        long long raw = 0;
        if (in >> raw && raw > 0) {
            return static_cast<size_t>(raw);
        }
        out << "Dimensao invalida. Informe um inteiro maior que zero.\n";
        clearInvalidInput(in);
    }
}

double readFiniteDouble(
    std::istream& in,
    std::ostream& out,
    const std::string& prompt
) {
    while (true) {
        out << prompt;
        double value = 0.0;
        if (in >> value && std::isfinite(value)) {
            return value;
        }
        out << "Entrada invalida. Informe um numero real valido.\n";
        clearInvalidInput(in);
    }
}
}

Matrix SimulationInput::defaultReferenceMatrix() {
    return Matrix({
        {5.0, 3.0, 1.0},
        {5.0, 6.0, 1.0},
        {1.0, 6.0, 7.0}
    });
}

std::vector<double> SimulationInput::defaultReferenceVector() {
    return {1.0, 2.0, 3.0};
}

SimulationConfig SimulationInput::readDefaultConfig(
    std::istream& in,
    std::ostream& out,
    double epsilon,
    size_t maxIterations,
    double safetyLimit
) {
    out << "\n=== CONFIGURACAO PADRAO (CALIBRACAO TEMA 2) ===\n";
    out << "Matriz A (3x3) e vetor b padrao carregados.\n";
    out << "Limite fisico de seguranca: " << safetyLimit << " cm\n";
    double chosenEpsilon = readPositiveDouble(
        in,
        out,
        "Informe a precisao (epsilon, ex.: 0.000001): "
    );

    if (!std::isfinite(epsilon) || epsilon <= 0.0) {
        throw std::invalid_argument("Precisao padrao invalida.");
    }

    return SimulationConfig{
        defaultReferenceMatrix(),
        defaultReferenceVector(),
        chosenEpsilon,
        maxIterations,
        safetyLimit,
        {}
    };
}

SimulationConfig SimulationInput::readCustomConfig(
    std::istream& in,
    std::ostream& out,
    size_t maxIterations,
    double safetyLimit
) {
    out << "\n=== PARAMETROS PERSONALIZADOS DA SIMULACAO ===\n";
    size_t n = readDimension(in, out, "Informe a dimensao n do sistema: ");

    Matrix A(n, n, 0.0);
    out << "\nInforme os elementos da matriz A (" << n << "x" << n << "):\n";
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < n; j++) {
            double val = readFiniteDouble(
                in,
                out,
                "A[" + std::to_string(i + 1) + "][" + std::to_string(j + 1) + "]: "
            );
            A.setElement(i, j, val);
        }
    }

    std::vector<double> b(n, 0.0);
    out << "\nInforme os elementos do vetor b (" << n << "x1):\n";
    for (size_t i = 0; i < n; i++) {
        b[i] = readFiniteDouble(
            in,
            out,
            "b[" + std::to_string(i + 1) + "]: "
        );
    }

    double epsilon = readPositiveDouble(
        in,
        out,
        "\nInforme a precisao (epsilon): "
    );

    out << "\nChute inicial (x^0):\n"
        << "1. Usar chute inicial automatico\n"
        << "2. Informar valores do chute inicial\n";
    int guessOption = readMenuOption(in, out, 1, 2);

    std::vector<double> initialGuess;
    if (guessOption == 2) {
        initialGuess.resize(n, 0.0);
        out << "\nInforme os elementos do chute inicial x^0 (" << n << "x1):\n";
        for (size_t i = 0; i < n; i++) {
            initialGuess[i] = readFiniteDouble(
                in,
                out,
                "x0[" + std::to_string(i + 1) + "]: "
            );
        }
    }

    return SimulationConfig{
        A,
        b,
        epsilon,
        maxIterations,
        safetyLimit,
        initialGuess
    };
}

int SimulationInput::readMenuOption(
    std::istream& in,
    std::ostream& out,
    int minOption,
    int maxOption
) {
    while (true) {
        out << "Escolha uma opcao: ";
        int choice = 0;
        if (in >> choice && choice >= minOption && choice <= maxOption) {
            return choice;
        }
        out << "Opcao invalida. Digite um numero entre "
            << minOption << " e " << maxOption << ".\n";
        clearInvalidInput(in);
    }
}
