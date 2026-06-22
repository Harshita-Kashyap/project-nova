#include "TACGenerator.h"

#include <iostream>

TACGenerator::TACGenerator() {
    tempCount = 0;
    labelCount = 0;
}

std::string TACGenerator::newTemp() {
    tempCount++;
    return "t" + std::to_string(tempCount);
}

std::string TACGenerator::newLabel() {
    labelCount++;
    return "L" + std::to_string(labelCount);
}

void TACGenerator::emit(const std::string& instruction) {
    instructions.push_back(instruction);
}

std::string TACGenerator::tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::PLUS:
            return "+";
        case TokenType::MINUS:
            return "-";
        case TokenType::STAR:
            return "*";
        case TokenType::SLASH:
            return "/";
        case TokenType::LESS:
            return "<";
        case TokenType::GREATER:
            return ">";
        case TokenType::LESS_EQUAL:
            return "<=";
        case TokenType::GREATER_EQUAL:
            return ">=";
        case TokenType::EQUAL_EQUAL:
            return "==";
        case TokenType::BANG_EQUAL:
            return "!=";
        default:
            return "?";
    }
}

void TACGenerator::generate(
    const std::vector<std::shared_ptr<Stmt>>& statements
) {
    for (const auto& stmt : statements) {
        generateStmt(stmt);
    }
}

void TACGenerator::printTAC() const {
    std::cout << "\nThree Address Code Output:\n";
    std::cout << "--------------------------\n";

    for (const auto& instruction : instructions) {
        std::cout << instruction << "\n";
    }
}

void TACGenerator::generateStmt(const std::shared_ptr<Stmt>& stmt) {
    if (auto varDecl = std::dynamic_pointer_cast<VarDeclStmt>(stmt)) {
        std::string value = generateExpr(varDecl->initializer);
        emit(varDecl->name + " = " + value);
    }

    else if (auto assign = std::dynamic_pointer_cast<AssignStmt>(stmt)) {
        std::string value = generateExpr(assign->value);
        emit(assign->name + " = " + value);
    }

    else if (auto printStmt = std::dynamic_pointer_cast<PrintStmt>(stmt)) {
        std::string value = generateExpr(printStmt->expression);
        emit("print " + value);
    }

    else if (auto block = std::dynamic_pointer_cast<BlockStmt>(stmt)) {
        for (const auto& innerStmt : block->statements) {
            generateStmt(innerStmt);
        }
    }

    else if (auto ifStmt = std::dynamic_pointer_cast<IfStmt>(stmt)) {
        std::string condition = generateExpr(ifStmt->condition);

        std::string elseLabel = newLabel();
        std::string endLabel = newLabel();

        emit("ifFalse " + condition + " goto " + elseLabel);

        generateStmt(ifStmt->thenBranch);

        emit("goto " + endLabel);

        emit(elseLabel + ":");

        if (ifStmt->elseBranch != nullptr) {
            generateStmt(ifStmt->elseBranch);
        }

        emit(endLabel + ":");
    }

    else if (auto whileStmt = std::dynamic_pointer_cast<WhileStmt>(stmt)) {
        std::string startLabel = newLabel();
        std::string endLabel = newLabel();

        emit(startLabel + ":");

        std::string condition = generateExpr(whileStmt->condition);

        emit("ifFalse " + condition + " goto " + endLabel);

        generateStmt(whileStmt->body);

        emit("goto " + startLabel);

        emit(endLabel + ":");
    }
}

std::string TACGenerator::generateExpr(const std::shared_ptr<Expr>& expr) {
    if (auto literal = std::dynamic_pointer_cast<LiteralExpr>(expr)) {
        return literal->value;
    }

    else if (auto variable = std::dynamic_pointer_cast<VariableExpr>(expr)) {
        return variable->name;
    }

    else if (auto binary = std::dynamic_pointer_cast<BinaryExpr>(expr)) {
        std::string left = generateExpr(binary->left);
        std::string right = generateExpr(binary->right);

        std::string temp = newTemp();

        std::string op = tokenTypeToString(binary->op.type);

        emit(temp + " = " + left + " " + op + " " + right);

        return temp;
    }

    else if (auto grouping = std::dynamic_pointer_cast<GroupingExpr>(expr)) {
        return generateExpr(grouping->expression);
    }

    return "";
}