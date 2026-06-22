#include "QuadrupleGenerator.h"

#include <iostream>
#include <iomanip>

QuadrupleGenerator::QuadrupleGenerator() {
    tempCount = 0;
    labelCount = 0;
}

std::string QuadrupleGenerator::newTemp() {
    tempCount++;
    return "t" + std::to_string(tempCount);
}

std::string QuadrupleGenerator::newLabel() {
    labelCount++;
    return "L" + std::to_string(labelCount);
}

void QuadrupleGenerator::emit(
    const std::string& op,
    const std::string& arg1,
    const std::string& arg2,
    const std::string& result
) {
    quadruples.push_back(Quadruple{op, arg1, arg2, result});
}

std::string QuadrupleGenerator::tokenTypeToString(TokenType type) {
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

void QuadrupleGenerator::generate(
    const std::vector<std::shared_ptr<Stmt>>& statements
) {
    for (const auto& stmt : statements) {
        generateStmt(stmt);
    }
}

void QuadrupleGenerator::printQuadruples() const {
    std::cout << "\nQuadruple Table:\n";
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

void QuadrupleGenerator::generateStmt(const std::shared_ptr<Stmt>& stmt) {
    if (auto varDecl = std::dynamic_pointer_cast<VarDeclStmt>(stmt)) {
        std::string value = generateExpr(varDecl->initializer);
        emit("=", value, "-", varDecl->name);
    }

    else if (auto assign = std::dynamic_pointer_cast<AssignStmt>(stmt)) {
        std::string value = generateExpr(assign->value);
        emit("=", value, "-", assign->name);
    }

    else if (auto printStmt = std::dynamic_pointer_cast<PrintStmt>(stmt)) {
        std::string value = generateExpr(printStmt->expression);
        emit("print", value, "-", "-");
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

        emit("ifFalse", condition, "-", elseLabel);

        generateStmt(ifStmt->thenBranch);

        emit("goto", "-", "-", endLabel);

        emit("label", "-", "-", elseLabel);

        if (ifStmt->elseBranch != nullptr) {
            generateStmt(ifStmt->elseBranch);
        }

        emit("label", "-", "-", endLabel);
    }

    else if (auto whileStmt = std::dynamic_pointer_cast<WhileStmt>(stmt)) {
        std::string startLabel = newLabel();
        std::string endLabel = newLabel();

        emit("label", "-", "-", startLabel);

        std::string condition = generateExpr(whileStmt->condition);

        emit("ifFalse", condition, "-", endLabel);

        generateStmt(whileStmt->body);

        emit("goto", "-", "-", startLabel);

        emit("label", "-", "-", endLabel);
    }
}

std::string QuadrupleGenerator::generateExpr(const std::shared_ptr<Expr>& expr) {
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

        emit(op, left, right, temp);

        return temp;
    }

    else if (auto grouping = std::dynamic_pointer_cast<GroupingExpr>(expr)) {
        return generateExpr(grouping->expression);
    }

    return "";
}

std::vector<Quadruple> QuadrupleGenerator::getQuadruples() const {
    return quadruples;
}