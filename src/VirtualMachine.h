#ifndef VIRTUAL_MACHINE_H
#define VIRTUAL_MACHINE_H

#include "CodeGenerator.h"

#include <vector>
#include <string>
#include <unordered_map>

class VirtualMachine {
private:
    std::vector<Instruction> instructions;

    std::vector<int> stack;

    std::unordered_map<std::string, int> memory;
    std::unordered_map<std::string, int> labelMap;

    int pc;

    bool isNumber(const std::string& value) const;
    int resolveValue(const std::string& value);

    void buildLabelMap();

public:
    VirtualMachine(
        const std::vector<Instruction>& instructions
    );

    void execute();

    void printMemory() const;
};

#endif