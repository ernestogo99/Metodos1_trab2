#ifndef SIMULATIONINPUT_H
#define SIMULATIONINPUT_H

#include "../matrices/matrix.h"
#include "../services/displacementService.h"

#include <cstddef>
#include <istream>
#include <ostream>
#include <vector>

struct SimulationConfig {
    Matrix A;
    std::vector<double> b;
    double epsilon;
    size_t maxIterations;
    double safetyLimit;
    std::vector<double> initialGuess;
};

class SimulationInput {
public:
    static constexpr double DEFAULT_EPSILON = 1e-6;
    static constexpr size_t DEFAULT_MAX_ITERATIONS = 1000;
    static constexpr double DEFAULT_SAFETY_LIMIT = DisplacementService::DEFAULT_SAFETY_LIMIT;

    static Matrix defaultReferenceMatrix();
    static std::vector<double> defaultReferenceVector();

    static SimulationConfig readDefaultConfig(
        std::istream& in,
        std::ostream& out,
        double epsilon = DEFAULT_EPSILON,
        size_t maxIterations = DEFAULT_MAX_ITERATIONS,
        double safetyLimit = DEFAULT_SAFETY_LIMIT
    );

    static SimulationConfig readCustomConfig(
        std::istream& in,
        std::ostream& out,
        size_t maxIterations = DEFAULT_MAX_ITERATIONS,
        double safetyLimit = DEFAULT_SAFETY_LIMIT
    );

    static int readMenuOption(
        std::istream& in,
        std::ostream& out,
        int minOption,
        int maxOption
    );
};

#endif