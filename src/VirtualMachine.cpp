#include "VirtualMachine.h"

#include <iostream>
#include <cstdlib>
#include <cctype>

VirtualMachine::VirtualMachine(
    const std::vector<Instruction>& instructions
) {
    this->instructions = instructions;

    pc = 0;

    buildLabelMap();
}

bool VirtualMachine::isNumber(
    const std::string& value
) const {
    if (value.empty()) {
        return false;
    }

    int start = 0;

    if (value[0] == '-') {
        start = 1;
    }

    for (int i = start; i < value.size(); i++) {
        if (!isdigit(value[i])) {
            return false;
        }
    }

    return true;
}

int VirtualMachine::resolveValue(
    const std::string& value
) {
    if (isNumber(value)) {
        return std::stoi(value);
    }

    auto found = memory.find(value);

    if (found == memory.end()) {
        std::cerr
            << "VM Error: Variable "
            << value
            << " not found.\n";

        std::exit(1);
    }

    return found->second;
}

void VirtualMachine::buildLabelMap() {
    for (int i = 0; i < instructions.size(); i++) {
        if (instructions[i].opcode == "LABEL") {
            labelMap[
                instructions[i].operand
            ] = i;
        }
    }
}

void VirtualMachine::execute() {
    std::cout << "\nVM Program Output:\n";
    std::cout << "------------------\n";

    while (pc < instructions.size()) {
        Instruction instr = instructions[pc];

        if (instr.opcode == "LOAD") {
            int value = resolveValue(instr.operand);
            stack.push_back(value);
        }

        else if (instr.opcode == "STORE") {
            if (stack.empty()) {
                std::cerr << "VM Error: Stack underflow.\n";
                std::exit(1);
            }

            int value = stack.back();
            stack.pop_back();

            memory[instr.operand] = value;
        }

        else if (instr.opcode == "ADD") {
            int b = stack.back(); stack.pop_back();
            int a = stack.back(); stack.pop_back();

            stack.push_back(a + b);
        }

        else if (instr.opcode == "SUB") {
            int b = stack.back(); stack.pop_back();
            int a = stack.back(); stack.pop_back();

            stack.push_back(a - b);
        }

        else if (instr.opcode == "MUL") {
            int b = stack.back(); stack.pop_back();
            int a = stack.back(); stack.pop_back();

            stack.push_back(a * b);
        }

        else if (instr.opcode == "DIV") {
            int b = stack.back(); stack.pop_back();
            int a = stack.back(); stack.pop_back();

            if (b == 0) {
                std::cerr << "VM Error: Division by zero.\n";
                std::exit(1);
            }

            stack.push_back(a / b);
        }

        else if (instr.opcode == "LT") {
            int b = stack.back(); stack.pop_back();
            int a = stack.back(); stack.pop_back();

            stack.push_back(a < b);
        }

        else if (instr.opcode == "GT") {
            int b = stack.back(); stack.pop_back();
            int a = stack.back(); stack.pop_back();

            stack.push_back(a > b);
        }

        else if (instr.opcode == "LE") {
            int b = stack.back(); stack.pop_back();
            int a = stack.back(); stack.pop_back();

            stack.push_back(a <= b);
        }

        else if (instr.opcode == "GE") {
            int b = stack.back(); stack.pop_back();
            int a = stack.back(); stack.pop_back();

            stack.push_back(a >= b);
        }

        else if (instr.opcode == "EQ") {
            int b = stack.back(); stack.pop_back();
            int a = stack.back(); stack.pop_back();

            stack.push_back(a == b);
        }

        else if (instr.opcode == "NE") {
            int b = stack.back(); stack.pop_back();
            int a = stack.back(); stack.pop_back();

            stack.push_back(a != b);
        }

        else if (instr.opcode == "PRINT") {
            if (stack.empty()) {
                std::cerr << "VM Error: Stack underflow.\n";
                std::exit(1);
            }

            int value = stack.back();
            stack.pop_back();

            std::cout << value << "\n";
        }

        else if (instr.opcode == "JUMP") {
            pc = labelMap[instr.operand];
            continue;
        }

        else if (instr.opcode == "JUMP_IF_FALSE") {
            int condition = stack.back();
            stack.pop_back();

            if (!condition) {
                pc = labelMap[instr.operand];
                continue;
            }
        }

        else if (instr.opcode == "LABEL") {
            // no-op
        }

        pc++;
    }
}

void VirtualMachine::printMemory() const {
    std::cout << "\nVM Memory:\n";
    std::cout << "----------\n";

    for (const auto& pair : memory) {
        std::cout
            << pair.first
            << " = "
            << pair.second
            << "\n";
    }
}