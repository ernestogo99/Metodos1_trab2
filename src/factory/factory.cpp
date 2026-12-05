#include "factory.h"

#include "../methods/gaussSeidelMethod.h"
#include "../methods/jacobiMethod.h"

#include <stdexcept>

std::unique_ptr<LinearSystemMethod> Factory::createMethod(MethodType type) {
    switch (type) {
        case MethodType::Jacobi:
            return std::make_unique<JacobiMethod>();
        case MethodType::GaussSeidel:
            return std::make_unique<GaussSeidelMethod>();
    }

    throw std::invalid_argument("Tipo de metodo numerico desconhecido.");
}

std::string Factory::getMethodName(MethodType type) {
    switch (type) {
        case MethodType::Jacobi:
            return "Gauss-Jacobi";
        case MethodType::GaussSeidel:
            return "Gauss-Seidel";
    }

    throw std::invalid_argument("Tipo de metodo numerico desconhecido.");
}

std::vector<MethodEntry> Factory::createDefaultMethods() {
    std::vector<MethodEntry> methods;

    methods.push_back({
        getMethodName(MethodType::Jacobi),
        createMethod(MethodType::Jacobi)
    });

    methods.push_back({
        getMethodName(MethodType::GaussSeidel),
        createMethod(MethodType::GaussSeidel)
    });

    return methods;
}
