#ifndef QUADRUPLE_GENERATOR_H
#define QUADRUPLE_GENERATOR_H

#include "AST.h"
#include "Token.h"

#include <string>
#include <vector>
#include <memory>

struct Quadruple {
    std::string op;
    std::string arg1;
    std::string arg2;
    std::string result;
};

class QuadrupleGenerator {
private:
    int tempCount;
    int labelCount;

    std::vector<Quadruple> quadruples;

    std::string newTemp();
    std::string newLabel();

    void emit(
        const std::string& op,
        const std::string& arg1,
        const std::string& arg2,
        const std::string& result
    );

    void generateStmt(const std::shared_ptr<Stmt>& stmt);
    std::string generateExpr(const std::shared_ptr<Expr>& expr);

    std::string tokenTypeToString(TokenType type);

public:
    QuadrupleGenerator();

    void generate(const std::vector<std::shared_ptr<Stmt>>& statements);
    void printQuadruples() const;

    std::vector<Quadruple> getQuadruples() const;
};

#endif