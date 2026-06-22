#include "Optimizer.h"

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <algorithm>

Optimizer::Optimizer(const std::vector<Quadruple>& input) {
    quadruples = input;
}

bool Optimizer::isNumber(const std::string& value) const {
    if (value.empty() || value == "-") {
        return false;
    }

    int start = 0;

    if (value[0] == '-') {
        start = 1;
    }

    for (int i = start; i < static_cast<int>(value.size()); i++) {
        if (!isdigit(value[i])) {
            return false;
        }
    }

    return true;
}

bool Optimizer::isArithmeticOp(const std::string& op) const {
    return op == "+" || op == "-" || op == "*" || op == "/";
}

int Optimizer::calculate(int a, int b, const std::string& op) const {
    if (op == "+") return a + b;
    if (op == "-") return a - b;
    if (op == "*") return a * b;

    if (op == "/") {
        if (b == 0) {
            std::cerr << "Optimization Error: Division by zero.\n";
            std::exit(1);
        }

        return a / b;
    }

    return 0;
}

void Optimizer::constantFolding() {
    for (auto& q : quadruples) {
        if (isArithmeticOp(q.op) && isNumber(q.arg1) && isNumber(q.arg2)) {
            int a = std::stoi(q.arg1);
            int b = std::stoi(q.arg2);

            int result = calculate(a, b, q.op);

            q.op = "=";
            q.arg1 = std::to_string(result);
            q.arg2 = "-";
        }
    }
}

void Optimizer::algebraicSimplification() {
    for (auto& q : quadruples) {
        if (q.op == "+" && q.arg2 == "0") {
            q.op = "=";
            q.arg2 = "-";
        }

        else if (q.op == "+" && q.arg1 == "0") {
            q.op = "=";
            q.arg1 = q.arg2;
            q.arg2 = "-";
        }

        else if (q.op == "-" && q.arg2 == "0") {
            q.op = "=";
            q.arg2 = "-";
        }

        else if (q.op == "*" && q.arg2 == "1") {
            q.op = "=";
            q.arg2 = "-";
        }

        else if (q.op == "*" && q.arg1 == "1") {
            q.op = "=";
            q.arg1 = q.arg2;
            q.arg2 = "-";
        }

        else if (q.op == "*" && (q.arg1 == "0" || q.arg2 == "0")) {
            q.op = "=";
            q.arg1 = "0";
            q.arg2 = "-";
        }

        else if (q.op == "/" && q.arg2 == "1") {
            q.op = "=";
            q.arg2 = "-";
        }
    }
}

void Optimizer::commonSubexpressionElimination() {
    std::unordered_map<std::string, std::string> expressionMap;

    for (auto& q : quadruples) {
        if (isArithmeticOp(q.op)) {
            std::string key = q.op + "," + q.arg1 + "," + q.arg2;

            if (expressionMap.find(key) != expressionMap.end()) {
                q.op = "=";
                q.arg1 = expressionMap[key];
                q.arg2 = "-";
            } else {
                expressionMap[key] = q.result;
            }
        }
    }
}

void Optimizer::deadCodeElimination() {
    std::unordered_set<std::string> live;
    std::vector<Quadruple> optimized;

    for (int i = static_cast<int>(quadruples.size()) - 1; i >= 0; i--) {
        Quadruple q = quadruples[i];

        bool hasResult =
            q.result != "-" &&
            !q.result.empty();

        bool isAssignmentLike =
            q.op == "=" ||
            q.op == "+" ||
            q.op == "-" ||
            q.op == "*" ||
            q.op == "/" ||
            q.op == "<" ||
            q.op == ">" ||
            q.op == "<=" ||
            q.op == ">=" ||
            q.op == "==" ||
            q.op == "!=";

        bool hasSideEffect =
            q.op == "print" ||
            q.op == "ifFalse" ||
            q.op == "goto" ||
            q.op == "label";

        if (hasSideEffect) {
            if (q.arg1 != "-" && !isNumber(q.arg1)) {
                live.insert(q.arg1);
            }

            if (q.arg2 != "-" && !isNumber(q.arg2)) {
                live.insert(q.arg2);
            }

            optimized.push_back(q);
        }

        else if (isAssignmentLike && hasResult) {
            if (live.find(q.result) != live.end()) {
                live.erase(q.result);

                if (q.arg1 != "-" && !isNumber(q.arg1)) {
                    live.insert(q.arg1);
                }

                if (q.arg2 != "-" && !isNumber(q.arg2)) {
                    live.insert(q.arg2);
                }

                optimized.push_back(q);
            }
        }
    }

    std::reverse(optimized.begin(), optimized.end());
    quadruples = optimized;
}

void Optimizer::peepholeOptimization() {
    std::vector<Quadruple> optimized;

    for (int i = 0; i < static_cast<int>(quadruples.size()); i++) {
        Quadruple q = quadruples[i];

        if (q.op == "goto" && i + 1 < static_cast<int>(quadruples.size())) {
            Quadruple next = quadruples[i + 1];

            if (next.op == "label" && q.result == next.result) {
                continue;
            }
        }

        optimized.push_back(q);
    }

    quadruples = optimized;
}

void Optimizer::optimize() {
    constantFolding();
    algebraicSimplification();
    commonSubexpressionElimination();

    copyPropagation();
    deadCodeElimination();

    copyPropagation();
    peepholeOptimization();
    deadCodeElimination();
}

void Optimizer::printOptimizedQuadruples() const {
    std::cout << "\nOptimized Quadruple Table:\n";
    std::cout << "---------------------------------------------\n";

    std::cout << std::left
              << std::setw(8) << "Index"
              << std::setw(10) << "Op"
              << std::setw(10) << "Arg1"
              << std::setw(10) << "Arg2"
              << std::setw(10) << "Result"
              << "\n";

    std::cout << "---------------------------------------------\n";

    for (int i = 0; i < static_cast<int>(quadruples.size()); i++) {
        const Quadruple& q = quadruples[i];

        std::cout << std::left
                  << std::setw(8) << i
                  << std::setw(10) << q.op
                  << std::setw(10) << q.arg1
                  << std::setw(10) << q.arg2
                  << std::setw(10) << q.result
                  << "\n";
    }
}

void Optimizer::copyPropagation() {
    std::unordered_map<std::string, std::string> copyMap;

    for (auto& q : quadruples) {
        if (copyMap.find(q.arg1) != copyMap.end()) {
            q.arg1 = copyMap[q.arg1];
        }

        if (copyMap.find(q.arg2) != copyMap.end()) {
            q.arg2 = copyMap[q.arg2];
        }

        if (q.op == "=" && q.arg2 == "-" && !isNumber(q.arg1)) {
            copyMap[q.result] = q.arg1;
        } 
        else {
            copyMap.erase(q.result);
        }
    }
}

std::vector<Quadruple> Optimizer::getOptimizedQuadruples() const {
    return quadruples;
}