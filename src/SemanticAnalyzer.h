#ifndef SEMANTIC_ANALYZER_H
#define SEMANTIC_ANALYZER_H

#include "AST.h"

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>

struct Symbol {
    std::string name;
    std::string type;
};

class SemanticAnalyzer {
private:
    std::vector<std::unordered_map<std::string, Symbol>> scopes;

    void enterScope();
    void exitScope();

    void declareVariable(const std::string& name, const std::string& type);
    Symbol* resolveVariable(const std::string& name);

    void analyzeStmt(const std::shared_ptr<Stmt>& stmt);
    std::string analyzeExpr(const std::shared_ptr<Expr>& expr);

public:
    SemanticAnalyzer();

    void analyze(const std::vector<std::shared_ptr<Stmt>>& statements);
};

#endif