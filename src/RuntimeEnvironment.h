#ifndef RUNTIME_ENVIRONMENT_H
#define RUNTIME_ENVIRONMENT_H

#include "QuadrupleGenerator.h"

#include <string>
#include <vector>
#include <unordered_map>

class RuntimeEnvironment {
private:
    std::vector<std::unordered_map<std::string, int>> scopes;

    bool isNumber(const std::string& value) const;
    int resolveValue(const std::string& value);

public:
    RuntimeEnvironment();

    void enterScope();
    void exitScope();

    void declareVariable(const std::string& name, int value);
    void assignVariable(const std::string& name, int value);
    int getVariable(const std::string& name);

    void printRuntimeMemory() const;
};

#endif