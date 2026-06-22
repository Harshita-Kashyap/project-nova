#ifndef CODE_GENERATOR_H
#define CODE_GENERATOR_H

#include "QuadrupleGenerator.h"

#include <string>
#include <vector>

struct Instruction {
    std::string opcode;
    std::string operand;
};

class CodeGenerator {
private:
    std::vector<Quadruple> quadruples;
    std::vector<Instruction> instructions;

    void emit(const std::string& opcode, const std::string& operand = "");

public:
    CodeGenerator(const std::vector<Quadruple>& quadruples);

    void generate();
    void printInstructions() const;

    std::vector<Instruction> getInstructions() const;
};

#endif