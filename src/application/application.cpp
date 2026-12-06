#include "application.h"

#include "comparisonService.h"
#include "factory.h"

#include <stdexcept>
#include <vector>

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
    view.printSystemSummary(config.A, config.b, config.epsilon, config.initialGuess);
    runMethodsMenu(config);
}

void Application::handleCustomFlow() {
    SimulationConfig config = SimulationInput::readCustomConfig(in, out);
    view.printSystemSummary(config.A, config.b, config.epsilon, config.initialGuess);
    runMethodsMenu(config);
}

void Application::runMethodsMenu(const SimulationConfig& config) {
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
    std::vector<MethodEntry> methods;
    methods.push_back({
        Factory::getMethodName(methodType),
        Factory::createMethod(methodType)
    });

    ComparisonService comparisonService;
    std::vector<MethodComparisonItem> results = comparisonService.compare(
        config.A,
        config.b,
        methods,
        config.epsilon,
        config.maxIterations,
        config.safetyLimit,
        config.initialGuess
    );

    view.printComparisonResults(results);
    if (!results.empty()) {
        view.printMethodHistory(
            results[0].methodName,
            config.A,
            config.b,
            results[0].systemResult
        );
    }
}
