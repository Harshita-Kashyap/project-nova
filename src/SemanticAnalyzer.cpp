#include "SemanticAnalyzer.h"

#include <iostream>
#include <cstdlib>
#include <memory>

SemanticAnalyzer::SemanticAnalyzer() {
    enterScope(); // global scope
}

void SemanticAnalyzer::enterScope() {
    scopes.push_back({});
}

void SemanticAnalyzer::exitScope() {
    if (!scopes.empty()) {
        scopes.pop_back();
    }
}

void SemanticAnalyzer::declareVariable(
    const std::string& name,
    const std::string& type
) {
    auto& currentScope = scopes.back();

    if (currentScope.find(name) != currentScope.end()) {
        std::cerr << "Semantic Error: Variable '"
                  << name
                  << "' already declared.\n";
        std::exit(1);
    }

    currentScope[name] = Symbol{name, type};
}

Symbol* SemanticAnalyzer::resolveVariable(const std::string& name) {
    for (int i = static_cast<int>(scopes.size()) - 1; i >= 0; i--) {
        auto found = scopes[i].find(name);

        if (found != scopes[i].end()) {
            return &found->second;
        }
    }

    std::cerr << "Semantic Error: Variable '"
              << name
              << "' not declared.\n";
    std::exit(1);
}

void SemanticAnalyzer::analyze(
    const std::vector<std::shared_ptr<Stmt>>& statements
) {
    for (const auto& stmt : statements) {
        analyzeStmt(stmt);
    }

    std::cout << "Semantic Analysis Passed\n";
}

void SemanticAnalyzer::analyzeStmt(const std::shared_ptr<Stmt>& stmt) {
    if (auto varDecl = std::dynamic_pointer_cast<VarDeclStmt>(stmt)) {
        std::string initializerType = analyzeExpr(varDecl->initializer);

        declareVariable(varDecl->name, initializerType);
    }

    else if (auto assign = std::dynamic_pointer_cast<AssignStmt>(stmt)) {
        Symbol* symbol = resolveVariable(assign->name);

        std::string valueType = analyzeExpr(assign->value);

        if (symbol->type != valueType) {
            std::cerr << "Semantic Error: Cannot assign value of type '"
                      << valueType
                      << "' to variable '"
                      << assign->name
                      << "' of type '"
                      << symbol->type
                      << "'.\n";
            std::exit(1);
        }
    }

    else if (auto printStmt = std::dynamic_pointer_cast<PrintStmt>(stmt)) {
        analyzeExpr(printStmt->expression);
    }

    else if (auto block = std::dynamic_pointer_cast<BlockStmt>(stmt)) {
        enterScope();

        for (const auto& innerStmt : block->statements) {
            analyzeStmt(innerStmt);
        }

        exitScope();
    }

    else if (auto ifStmt = std::dynamic_pointer_cast<IfStmt>(stmt)) {
        std::string conditionType = analyzeExpr(ifStmt->condition);

        if (conditionType != "int") {
            std::cerr << "Semantic Error: If condition must be of type int.\n";
            std::exit(1);
        }

        analyzeStmt(ifStmt->thenBranch);

        if (ifStmt->elseBranch != nullptr) {
            analyzeStmt(ifStmt->elseBranch);
        }
    }

    else if (auto whileStmt = std::dynamic_pointer_cast<WhileStmt>(stmt)) {
        std::string conditionType = analyzeExpr(whileStmt->condition);

        if (conditionType != "int") {
            std::cerr << "Semantic Error: While condition must be of type int.\n";
            std::exit(1);
        }

        analyzeStmt(whileStmt->body);
    }
}

std::string SemanticAnalyzer::analyzeExpr(const std::shared_ptr<Expr>& expr) {
    if (std::dynamic_pointer_cast<LiteralExpr>(expr)) {
        return "int";
    }

    else if (auto variable = std::dynamic_pointer_cast<VariableExpr>(expr)) {
        Symbol* symbol = resolveVariable(variable->name);
        return symbol->type;
    }

    else if (auto binary = std::dynamic_pointer_cast<BinaryExpr>(expr)) {
        std::string leftType = analyzeExpr(binary->left);
        std::string rightType = analyzeExpr(binary->right);

        if (leftType != "int" || rightType != "int") {
            std::cerr << "Semantic Error: Binary operation requires int operands.\n";
            std::exit(1);
        }

        return "int";
    }

    else if (auto grouping = std::dynamic_pointer_cast<GroupingExpr>(expr)) {
        return analyzeExpr(grouping->expression);
    }

    std::cerr << "Semantic Error: Unknown expression type.\n";
    std::exit(1);
}