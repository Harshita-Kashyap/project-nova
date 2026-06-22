#ifndef QUADRUPLE_INTERPRETER_H
#define QUADRUPLE_INTERPRETER_H

#include "QuadrupleGenerator.h"
#include "RuntimeEnvironment.h"

#include <vector>
#include <string>
#include <unordered_map>

class QuadrupleInterpreter {
private:
    std::vector<Quadruple> quadruples;
    RuntimeEnvironment runtime;

    std::unordered_map<std::string, int> labelMap;

    bool isNumber(const std::string& value) const;
    int getValue(const std::string& value);

    void buildLabelMap();

public:
    QuadrupleInterpreter(const std::vector<Quadruple>& quadruples);

    void execute();
};

#endif