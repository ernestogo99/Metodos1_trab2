#ifndef APPLICATION_H
#define APPLICATION_H

#include "../views/consoleView.h"
#include "../views/simulationInput.h"

#include <iostream>

class Application {
public:
    Application(std::istream& in = std::cin, std::ostream& out = std::cout);

    int run();

private:
    std::istream& in;
    std::ostream& out;
    ConsoleView view;

    void handleDefaultFlow();
    void handleCustomFlow();
    void runMethodsMenu(const SimulationConfig& config);

    void executeMethodFlow(
        MethodType methodType,
        const SimulationConfig& config
    ) const;

    void executeComparisonFlow(
        const SimulationConfig& config
    ) const;
};

#endif
