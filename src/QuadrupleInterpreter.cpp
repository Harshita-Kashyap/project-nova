#include "QuadrupleInterpreter.h"

#include <iostream>
#include <cstdlib>
#include <cctype>

QuadrupleInterpreter::QuadrupleInterpreter(
    const std::vector<Quadruple>& quadruples
) {
    this->quadruples = quadruples;
    buildLabelMap();
}

bool QuadrupleInterpreter::isNumber(const std::string& value) const {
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

int QuadrupleInterpreter::getValue(const std::string& value) {
    if (isNumber(value)) {
        return std::stoi(value);
    }

    return runtime.getVariable(value);
}

void QuadrupleInterpreter::buildLabelMap() {
    for (int i = 0; i < static_cast<int>(quadruples.size()); i++) {
        if (quadruples[i].op == "label") {
            labelMap[quadruples[i].result] = i;
        }
    }
}

void QuadrupleInterpreter::execute() {
    std::cout << "\nProgram Output:\n";
    std::cout << "---------------\n";

    int pc = 0;

    while (pc < static_cast<int>(quadruples.size())) {
        Quadruple q = quadruples[pc];

        if (q.op == "+") {
            int result = getValue(q.arg1) + getValue(q.arg2);
            runtime.assignVariable(q.result, result);
        }

        else if (q.op == "-") {
            int result = getValue(q.arg1) - getValue(q.arg2);
            runtime.assignVariable(q.result, result);
        }

        else if (q.op == "*") {
            int result = getValue(q.arg1) * getValue(q.arg2);
            runtime.assignVariable(q.result, result);
        }

        else if (q.op == "/") {
            int divisor = getValue(q.arg2);

            if (divisor == 0) {
                std::cerr << "Runtime Error: Division by zero.\n";
                std::exit(1);
            }

            int result = getValue(q.arg1) / divisor;
            runtime.assignVariable(q.result, result);
        }

        else if (q.op == "<") {
            runtime.assignVariable(q.result, getValue(q.arg1) < getValue(q.arg2));
        }

        else if (q.op == ">") {
            runtime.assignVariable(q.result, getValue(q.arg1) > getValue(q.arg2));
        }

        else if (q.op == "<=") {
            runtime.assignVariable(q.result, getValue(q.arg1) <= getValue(q.arg2));
        }

        else if (q.op == ">=") {
            runtime.assignVariable(q.result, getValue(q.arg1) >= getValue(q.arg2));
        }

        else if (q.op == "==") {
            runtime.assignVariable(q.result, getValue(q.arg1) == getValue(q.arg2));
        }

        else if (q.op == "!=") {
            runtime.assignVariable(q.result, getValue(q.arg1) != getValue(q.arg2));
        }

        else if (q.op == "=") {
            runtime.assignVariable(q.result, getValue(q.arg1));
        }

        else if (q.op == "print") {
            std::cout << getValue(q.arg1) << "\n";
        }

        else if (q.op == "ifFalse") {
            int condition = getValue(q.arg1);

            if (!condition) {
                pc = labelMap[q.result];
                continue;
            }
        }

        else if (q.op == "goto") {
            pc = labelMap[q.result];
            continue;
        }

        else if (q.op == "label") {
            // no operation
        }

        pc++;
    }

    runtime.printRuntimeMemory();
}