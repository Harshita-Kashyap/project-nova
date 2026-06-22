#include "RuntimeEnvironment.h"

#include <iostream>
#include <cstdlib>
#include <cctype>

RuntimeEnvironment::RuntimeEnvironment() {
    enterScope(); // global scope
}

void RuntimeEnvironment::enterScope() {
    scopes.push_back({});
}

void RuntimeEnvironment::exitScope() {
    if (!scopes.empty()) {
        scopes.pop_back();
    }
}

bool RuntimeEnvironment::isNumber(const std::string& value) const {
    if (value.empty() || value == "-") {
        return false;
    }

    int start = 0;

    if (value[0] == '-') {
        start = 1;
    }

    for (int i = start; i < static_cast<int>(value.size()); i++) {
        if (!std::isdigit(value[i])) {
            return false;
        }
    }

    return true;
}

int RuntimeEnvironment::resolveValue(const std::string& value) {
    if (isNumber(value)) {
        return std::stoi(value);
    }

    return getVariable(value);
}

void RuntimeEnvironment::declareVariable(const std::string& name, int value) {
    scopes.back()[name] = value;
}

void RuntimeEnvironment::assignVariable(const std::string& name, int value) {
    for (int i = static_cast<int>(scopes.size()) - 1; i >= 0; i--) {
        auto found = scopes[i].find(name);

        if (found != scopes[i].end()) {
            found->second = value;
            return;
        }
    }

    scopes.back()[name] = value;
}

int RuntimeEnvironment::getVariable(const std::string& name) {
    for (int i = static_cast<int>(scopes.size()) - 1; i >= 0; i--) {
        auto found = scopes[i].find(name);

        if (found != scopes[i].end()) {
            return found->second;
        }
    }

    std::cerr << "Runtime Error: Variable '" << name << "' not found.\n";
    std::exit(1);
}

void RuntimeEnvironment::printRuntimeMemory() const {
    std::cout << "\nRuntime Memory:\n";
    std::cout << "----------------\n";

    for (int i = 0; i < static_cast<int>(scopes.size()); i++) {
        std::cout << "Scope " << i << ":\n";

        for (const auto& pair : scopes[i]) {
            std::cout << "  " << pair.first << " = " << pair.second << "\n";
        }
    }
}