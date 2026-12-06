#ifndef FACTORY_H
#define FACTORY_H

#include "../methods/linearSystemMethod.h"

#include <memory>
#include <string>
#include <vector>

enum class MethodType {
    Jacobi,
    GaussSeidel
};

struct MethodEntry {
    std::string name;
    std::unique_ptr<LinearSystemMethod> method;
};

class Factory {
public:
    static std::unique_ptr<LinearSystemMethod> createMethod(MethodType type);
    static std::string getMethodName(MethodType type);
    static std::vector<MethodEntry> createDefaultMethods();
};

#endif
