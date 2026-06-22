# Phase 3 — Grammar Design

## Project

**Project Nova: Designing and Building a Complete Compiler from First Principles**

---

# Objective

The goal of Phase 3 is to design the complete grammar for Nova v1 before implementing the parser.

The grammar defines which token sequences form valid Nova programs.

This phase directly supports:

* Context Free Grammars (CFG)
* Writing Grammars
* Parser Construction
* Recursive Descent Parsing

---

# What is a Grammar?

A grammar is a set of rules that describes the structure of a programming language.

Example:

```nova
let x = 10;
```

The lexer identifies tokens.

The grammar determines whether those tokens form a valid statement.

---

# Context Free Grammar (CFG)

A CFG consists of:

1. Terminals
2. Non-Terminals
3. Start Symbol
4. Production Rules

---

# Terminals

Terminals are tokens produced by the lexer.

Nova terminals:

```txt
LET
PRINT
IF
ELSE
WHILE

IDENTIFIER
NUMBER

PLUS
MINUS
STAR
SLASH

ASSIGN

EQUAL_EQUAL
BANG_EQUAL

GREATER
GREATER_EQUAL

LESS
LESS_EQUAL

SEMICOLON

LEFT_PAREN
RIGHT_PAREN

LEFT_BRACE
RIGHT_BRACE

EOF
```

---

# Non-Terminals

Non-terminals represent grammar structures.

Nova non-terminals:

```txt
program

statement

variableDeclaration
assignmentStatement
printStatement
ifStatement
elseStatement
whileStatement

block

expression
comparison
comparisonTail

addition
additionTail

multiplication
multiplicationTail

primary
```

---

# Start Symbol

The start symbol for Nova is:

```txt
program
```

Every Nova source file must begin with the program rule.

---

# Design Goals

The grammar should:

* Support Nova v1 features
* Be unambiguous
* Respect operator precedence
* Work with Recursive Descent Parsing
* Avoid left recursion

---

# Supported Nova v1 Constructs

## Variable Declaration

```nova
let x = 10;
```

---

## Assignment

```nova
x = x + 1;
```

---

## Print Statement

```nova
print(x);
```

---

## If Statement

```nova
if x > y {
    print(x);
}
```

---

## If Else Statement

```nova
if x > y {
    print(x);
}
else {
    print(y);
}
```

---

## While Loop

```nova
while x < 100 {
    x = x + 1;
}
```

---

# Final Nova v1 CFG

## Program

```txt
program → statement* EOF
```

A program consists of zero or more statements followed by EOF.

---

## Statements

```txt
statement → variableDeclaration
          | assignmentStatement
          | printStatement
          | ifStatement
          | whileStatement
          | block
```

---

## Variable Declaration

```txt
variableDeclaration
    → LET IDENTIFIER ASSIGN expression SEMICOLON
```

Example:

```nova
let x = 10;
```

---

## Assignment Statement

```txt
assignmentStatement
    → IDENTIFIER ASSIGN expression SEMICOLON
```

Example:

```nova
x = x + 1;
```

---

## Print Statement

```txt
printStatement
    → PRINT LEFT_PAREN expression RIGHT_PAREN SEMICOLON
```

Example:

```nova
print(x);
```

---

## If Statement

```txt
ifStatement
    → IF expression block elseStatement?
```

---

## Else Statement

```txt
elseStatement
    → ELSE block
```

Example:

```nova
if x > y {
    print(x);
}
else {
    print(y);
}
```

---

## While Statement

```txt
whileStatement
    → WHILE expression block
```

Example:

```nova
while x < 100 {
    x = x + 1;
}
```

---

## Block

```txt
block
    → LEFT_BRACE statement* RIGHT_BRACE
```

Example:

```nova
{
    let x = 10;
    print(x);
}
```

---

# Expression Grammar

Expressions must respect operator precedence.

Example:

```nova
10 + 20 * 3
```

Must be interpreted as:

```txt
10 + (20 * 3)
```

and not:

```txt
(10 + 20) * 3
```

---

# Operator Precedence

Highest to Lowest:

```txt
1. Parentheses
2. Multiplication / Division
3. Addition / Subtraction
4. Comparison Operators
```

---

# Recursive Descent Friendly Grammar

## Expression

```txt
expression
    → comparison
```

---

## Comparison

```txt
comparison
    → addition comparisonTail
```

---

## Comparison Tail

```txt
comparisonTail
    → comparisonOperator addition comparisonTail
    | ε
```

---

## Comparison Operators

```txt
comparisonOperator
    → GREATER
    | GREATER_EQUAL
    | LESS
    | LESS_EQUAL
    | EQUAL_EQUAL
    | BANG_EQUAL
```

---

## Addition

```txt
addition
    → multiplication additionTail
```

---

## Addition Tail

```txt
additionTail
    → PLUS multiplication additionTail
    | MINUS multiplication additionTail
    | ε
```

---

## Multiplication

```txt
multiplication
    → primary multiplicationTail
```

---

## Multiplication Tail

```txt
multiplicationTail
    → STAR primary multiplicationTail
    | SLASH primary multiplicationTail
    | ε
```

---

## Primary

```txt
primary
    → NUMBER
    | IDENTIFIER
    | LEFT_PAREN expression RIGHT_PAREN
```

---

# Why Left Recursion Was Removed

Bad grammar:

```txt
expression
    → expression PLUS term
    | term
```

Problem:

```txt
expression()
    calls expression()
        calls expression()
            calls expression()
```

Infinite recursion occurs.

---

Recursive Descent Friendly version:

```txt
addition
    → multiplication additionTail

additionTail
    → PLUS multiplication additionTail
    | ε
```

This removes left recursion.

---

# Example Derivation

Nova code:

```nova
let sum = x + y * 2;
```

Tokens:

```txt
LET IDENTIFIER ASSIGN IDENTIFIER PLUS IDENTIFIER STAR NUMBER SEMICOLON EOF
```

Derivation:

```txt
program

→ statement EOF

→ variableDeclaration EOF

→ LET IDENTIFIER ASSIGN expression SEMICOLON EOF

→ LET IDENTIFIER ASSIGN comparison SEMICOLON EOF

→ LET IDENTIFIER ASSIGN addition SEMICOLON EOF

→ LET IDENTIFIER ASSIGN multiplication additionTail SEMICOLON EOF

→ LET IDENTIFIER ASSIGN primary additionTail SEMICOLON EOF

→ LET IDENTIFIER ASSIGN IDENTIFIER additionTail SEMICOLON EOF

→ LET IDENTIFIER ASSIGN IDENTIFIER PLUS multiplication additionTail SEMICOLON EOF

→ LET IDENTIFIER ASSIGN IDENTIFIER PLUS IDENTIFIER STAR NUMBER SEMICOLON EOF
```

Result:

```txt
x + (y * 2)
```

Correct precedence achieved.

---

# Parser Design Notes

Each grammar rule maps directly to a parser function.

Grammar:

```txt
program → ...
```

Parser:

```cpp
parseProgram();
```

---

Grammar:

```txt
statement → ...
```

Parser:

```cpp
parseStatement();
```

---

Grammar:

```txt
variableDeclaration → ...
```

Parser:

```cpp
parseVariableDeclaration();
```

---

Grammar:

```txt
ifStatement → ...
```

Parser:

```cpp
parseIfStatement();
```

---

Grammar:

```txt
whileStatement → ...
```

Parser:

```cpp
parseWhileStatement();
```

---

Grammar:

```txt
expression → ...
```

Parser:

```cpp
parseExpression();
```

---

Grammar:

```txt
addition → ...
```

Parser:

```cpp
parseAddition();
```

---

Grammar:

```txt
multiplication → ...
```

Parser:

```cpp
parseMultiplication();
```

---

Grammar:

```txt
primary → ...
```

Parser:

```cpp
parsePrimary();
```

---

# Deliverables

* [x] Final Nova CFG
* [x] List of terminals
* [x] List of non-terminals
* [x] Start symbol defined
* [x] Statement grammar finalized
* [x] Block grammar finalized
* [x] Operator precedence grammar finalized
* [x] Recursive descent friendly grammar prepared
* [x] Example derivation completed
* [x] Parser design notes completed

---

# Phase 3 Completion Checklist

* [x] Design final CFG
* [x] Define terminals
* [x] Define non-terminals
* [x] Remove ambiguity
* [x] Verify grammar
* [x] Prepare grammar for recursive descent parser
* [x] Confirm operator precedence grammar
* [x] Confirm statement grammar
* [x] Confirm block grammar

---

# Status

✅ **Phase 3 — Grammar Design Completed**

---

# Next Phase

## Phase 4 — Recursive Descent Parser

Goal:

Convert token stream into a valid program structure using recursive descent parsing.

Example:

Input Tokens:

```txt
LET IDENTIFIER ASSIGN NUMBER SEMICOLON EOF
```

Parser Result:

```txt
Valid Variable Declaration
```

or

```txt
Syntax Error at line X
```
