#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "QuadrupleGenerator.h"

#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>

class Optimizer {
private:
    std::vector<Quadruple> quadruples;

    bool isNumber(const std::string& value) const;
    bool isArithmeticOp(const std::string& op) const;
    int calculate(int a, int b, const std::string& op) const;

    void constantFolding();
    void algebraicSimplification();
    void commonSubexpressionElimination();
    void copyPropagation();
    void deadCodeElimination();
    void peepholeOptimization();

public:
    Optimizer(const std::vector<Quadruple>& input);

    void optimize();
    void printOptimizedQuadruples() const;

    std::vector<Quadruple> getOptimizedQuadruples() const;
};

#endif