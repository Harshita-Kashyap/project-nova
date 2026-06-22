# Phase 11 — Quadruple Generation

## Overview

Phase 11 introduces Quadruple Generation in the Nova compiler.

After generating Three Address Code in Phase 9, the compiler now represents intermediate code in a structured table format called Quadruples.

Quadruples are another form of intermediate representation used in compiler design.

Each instruction is represented using four fields:

```txt
op, arg1, arg2, result
```

---

# Objectives

The goals of Phase 11 are:

* Define a Quadruple structure
* Generate quadruples from the AST
* Store quadruples in a table
* Print the quadruple table
* Represent arithmetic, assignment, print, conditional, and loop instructions

---

# Compiler Pipeline

Before Phase 11:

```txt
Source
 ↓
Lexer
 ↓
Parser
 ↓
AST
 ↓
Semantic Analyzer
 ↓
Three Address Code
```

After Phase 11:

```txt
Source
 ↓
Lexer
 ↓
Parser
 ↓
AST
 ↓
Semantic Analyzer
 ↓
Three Address Code
 ↓
Quadruple Table
```

---

# What is a Quadruple?

A quadruple is a table-based representation of intermediate code.

Each row contains:

| Field  | Meaning                 |
| ------ | ----------------------- |
| op     | Operator or instruction |
| arg1   | First operand           |
| arg2   | Second operand          |
| result | Output location         |

General format:

```txt
op   arg1   arg2   result
```

---

# Example

Nova expression:

```nova
a = b + c * d;
```

Three Address Code:

```txt
t1 = c * d
t2 = b + t1
a = t2
```

Quadruple Table:

| op | arg1 | arg2 | result |
| -- | ---- | ---- | ------ |
| *  | c    | d    | t1     |
| +  | b    | t1   | t2     |
| =  | t2   | -    | a      |

---

# Why Quadruples Are Useful

Quadruples are useful because they make intermediate code easier to analyze, optimize, and transform.

Compared to plain text TAC, quadruples are more structured.

Example TAC:

```txt
t1 = a + b
```

Quadruple:

```txt
+, a, b, t1
```

This structure helps later phases such as:

```txt
Code Optimization
Code Generation
Virtual Machine Execution
```

---

# Quadruple Structure

Implemented structure:

```cpp
struct Quadruple {
    std::string op;
    std::string arg1;
    std::string arg2;
    std::string result;
};
```

Each generated instruction is stored as:

```cpp
std::vector<Quadruple> quadruples;
```

---

# Temporary Variables

Temporary variables are generated for intermediate expression results.

Example:

```nova
let result = 10 + 20 * 3;
```

Quadruples:

| op | arg1 | arg2 | result |
| -- | ---- | ---- | ------ |
| *  | 20   | 3    | t1     |
| +  | 10   | t1   | t2     |
| =  | t2   | -    | result |

Generated temporaries:

```txt
t1
t2
```

---

# Labels

Labels are generated for control flow.

Example labels:

```txt
L1
L2
```

Labels are used with:

```txt
ifFalse
goto
label
```

---

# Supported Quadruple Operations

The current implementation supports:

```txt
+
-
*
/
<
>
<=
>=
==
!=
=
print
ifFalse
goto
label
```

---

# Arithmetic Quadruples

Input:

```nova
let result = 10 + 20 * 3;
print(result);
```

Output:

| Index | Op    | Arg1   | Arg2 | Result |
| ----- | ----- | ------ | ---- | ------ |
| 0     | *     | 20     | 3    | t1     |
| 1     | +     | 10     | t1   | t2     |
| 2     | =     | t2     | -    | result |
| 3     | print | result | -    | -      |

---

# Assignment Quadruples

Input:

```nova
let x = 10;
x = x + 1;
print(x);
```

Output:

| Index | Op    | Arg1 | Arg2 | Result |
| ----- | ----- | ---- | ---- | ------ |
| 0     | =     | 10   | -    | x      |
| 1     | +     | x    | 1    | t1     |
| 2     | =     | t1   | -    | x      |
| 3     | print | x    | -    | -      |

---

# Conditional Quadruples

Input:

```nova
let x = 10;
let y = 20;

if x < y {
    print(x);
}
else {
    print(y);
}
```

Output:

| Index | Op      | Arg1 | Arg2 | Result |
| ----- | ------- | ---- | ---- | ------ |
| 0     | =       | 10   | -    | x      |
| 1     | =       | 20   | -    | y      |
| 2     | <       | x    | y    | t1     |
| 3     | ifFalse | t1   | -    | L1     |
| 4     | print   | x    | -    | -      |
| 5     | goto    | -    | -    | L2     |
| 6     | label   | -    | -    | L1     |
| 7     | print   | y    | -    | -      |
| 8     | label   | -    | -    | L2     |

---

# Loop Quadruples

Input:

```nova
let x = 1;

while x < 5 {
    print(x);
    x = x + 1;
}
```

Output:

| Index | Op      | Arg1 | Arg2 | Result |
| ----- | ------- | ---- | ---- | ------ |
| 0     | =       | 1    | -    | x      |
| 1     | label   | -    | -    | L1     |
| 2     | <       | x    | 5    | t1     |
| 3     | ifFalse | t1   | -    | L2     |
| 4     | print   | x    | -    | -      |
| 5     | +       | x    | 1    | t2     |
| 6     | =       | t2   | -    | x      |
| 7     | goto    | -    | -    | L1     |
| 8     | label   | -    | -    | L2     |

---

# Implemented Files

```txt
src/QuadrupleGenerator.h
src/QuadrupleGenerator.cpp
```

---

# Main Components

## QuadrupleGenerator

Responsible for:

```txt
Generating temporary variables
Generating labels
Traversing AST statements
Traversing AST expressions
Creating quadruple rows
Printing quadruple table
```

---

# Core Methods

```cpp
std::string newTemp();
std::string newLabel();
void emit(op, arg1, arg2, result);
void generateStmt(stmt);
std::string generateExpr(expr);
void printQuadruples() const;
```

---

# AST Nodes Supported

Expression nodes:

```txt
LiteralExpr
VariableExpr
BinaryExpr
GroupingExpr
```

Statement nodes:

```txt
VarDeclStmt
AssignStmt
PrintStmt
BlockStmt
IfStmt
WhileStmt
```

---

# Test Programs

## quad_arithmetic.nova

```nova
let result = 10 + 20 * 3;
print(result);
```

Expected:

```txt
*      20      3       t1
+      10      t1      t2
=      t2      -       result
print  result  -       -
```

---

## quad_assignment.nova

```nova
let x = 10;
x = x + 1;
print(x);
```

Expected:

```txt
=      10      -       x
+      x       1       t1
=      t1      -       x
print  x       -       -
```

---

## quad_if_else.nova

```nova
let x = 10;
let y = 20;

if x < y {
    print(x);
}
else {
    print(y);
}
```

Expected:

```txt
=        10   -   x
=        20   -   y
<        x    y   t1
ifFalse t1   -   L1
print    x    -   -
goto     -    -   L2
label    -    -   L1
print    y    -   -
label    -    -   L2
```

---

## quad_while.nova

```nova
let x = 1;

while x < 5 {
    print(x);
    x = x + 1;
}
```

Expected:

```txt
=        1    -   x
label    -    -   L1
<        x    5   t1
ifFalse t1   -   L2
print    x    -   -
+        x    1   t2
=        t2   -   x
goto     -    -   L1
label    -    -   L2
```

---

# Phase 11 Status

```txt
Status: COMPLETED
```

Completed tasks:

```txt
✓ Quadruple structure
✓ Generate quadruples
✓ Print quadruple table
```

---

# Updated Compiler Progress

```txt
Phase 0  ✓ Compiler Fundamentals
Phase 1  ✓ Language Design
Phase 2  ✓ Lexical Analyzer
Phase 3  ✓ Grammar Design
Phase 4  ✓ Recursive Descent Parser
Phase 5  ✓ FIRST and FOLLOW
Phase 6  ✓ Abstract Syntax Tree
Phase 7  ⬜ Operator Precedence Parsing
Phase 8  ✓ Semantic Analysis
Phase 9  ✓ Intermediate Code Generation
Phase 10 ⬜ Postfix Conversion
Phase 11 ✓ Quadruple Generation
Phase 12 → Optimization
```

---

# Next Phase

Phase 12 will introduce Code Optimization.

Planned optimizations:

```txt
Constant Folding
Common Subexpression Elimination
Dead Code Elimination
Algebraic Simplification
Peephole Optimization
```

Optimization will reduce unnecessary intermediate code and make generated code more efficient.
