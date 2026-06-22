#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <memory>

#include "Lexer.h"
#include "Token.h"
#include "Parser.h"
#include "AST.h"
#include "SemanticAnalyzer.h"
#include "TACGenerator.h"
#include "QuadrupleGenerator.h"
#include "Optimizer.h"
#include "QuadrupleInterpreter.h"
#include "CodeGenerator.h"
#include "VirtualMachine.h"

using namespace std;

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cout << "Usage: ./nova <file.nova>" << endl;
        return 1;
    }

    string filePath = argv[1];

    ifstream file(filePath);

    if (!file.is_open())
    {
        cout << "Error: Could not open file " << filePath << endl;
        return 1;
    }

    stringstream buffer;
    buffer << file.rdbuf();

    string source = buffer.str();

    Lexer lexer(source);
    vector<Token> tokens = lexer.scanTokens();

    for (Token token : tokens)
    {
        cout << tokenTypeToString(token.type)
             << " -> "
             << token.lexeme
             << " at line "
             << token.line
             << endl;
    }

    if (lexer.hasError())
    {
        cout << "Lexical analysis completed with errors." << endl;
        return 1;
    }

    Parser parser(tokens);

    vector<shared_ptr<Stmt>> statements = parser.parse();

    if (parser.hasError())
    {
        cout << "Parsing completed with syntax errors." << endl;
        return 1;
    }

    cout << "Parsing completed successfully." << endl;

    cout << endl;
    cout << "AST Output:" << endl;
    cout << "-----------" << endl;

    for (auto stmt : statements)
    {
        stmt->print(0);
    }

    SemanticAnalyzer analyzer;
    analyzer.analyze(statements);

    TACGenerator tacGenerator;
    tacGenerator.generate(statements);
    tacGenerator.printTAC();

    QuadrupleGenerator quadrupleGenerator;
    quadrupleGenerator.generate(statements);
    quadrupleGenerator.printQuadruples();

    Optimizer optimizer(quadrupleGenerator.getQuadruples());
    optimizer.optimize();
    optimizer.printOptimizedQuadruples();

    QuadrupleInterpreter interpreter(optimizer.getOptimizedQuadruples());
    interpreter.execute();

    CodeGenerator codeGenerator(optimizer.getOptimizedQuadruples());
    codeGenerator.generate();
    codeGenerator.printInstructions();

    VirtualMachine vm(
        codeGenerator.getInstructions()
    );

    vm.execute();
    vm.printMemory();
    
    return 0;
}