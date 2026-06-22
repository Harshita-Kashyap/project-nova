#ifndef TAC_GENERATOR_H
#define TAC_GENERATOR_H

#include "AST.h"
#include "Token.h"

#include <string>
#include <vector>
#include <memory>

class TACGenerator {
private:
    int tempCount;
    int labelCount;

    std::vector<std::string> instructions;

    std::string newTemp();
    std::string newLabel();

    void emit(const std::string& instruction);

    void generateStmt(const std::shared_ptr<Stmt>& stmt);
    std::string generateExpr(const std::shared_ptr<Expr>& expr);

    std::string tokenTypeToString(TokenType type);

public:
    TACGenerator();

    void generate(const std::vector<std::shared_ptr<Stmt>>& statements);
    void printTAC() const;
};

#endif