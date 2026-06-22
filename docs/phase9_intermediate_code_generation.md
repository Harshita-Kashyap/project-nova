# Phase 9 — Intermediate Code Generation

## Overview

Phase 9 introduces Intermediate Code Generation for the Nova compiler.

After successful lexical analysis, parsing, AST construction, and semantic analysis, the compiler now generates Three Address Code (TAC).

TAC is a machine-independent intermediate representation used by compilers before optimization and code generation.

---

# Objectives

The goals of Phase 9 are:

* Generate Three Address Code
* Create Temporary Variables
* Translate Arithmetic Expressions
* Translate Assignments
* Translate Conditional Statements
* Translate Loops

---

# Compiler Pipeline

Before Phase 9:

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
```

After Phase 9:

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

---

# What is Three Address Code?

Three Address Code (TAC) is an intermediate representation where each instruction contains at most three operands.

General form:

```txt
x = y op z
```

Examples:

```txt
t1 = a + b
t2 = t1 * c
x = t2
```

---

# Temporary Variables

Complex expressions are broken into smaller operations.

Example:

```nova
let result = 10 + 20 * 3;
```

Generated TAC:

```txt
t1 = 20 * 3
t2 = 10 + t1
result = t2
```

Temporary variables:

```txt
t1
t2
t3
...
```

are generated automatically.

---

# Label Generation

Control-flow constructs require labels.

Examples:

```txt
L1:
L2:
L3:
```

Labels are generated automatically and used for jumps.

---

# Arithmetic Translation

Input:

```nova
let result = 10 + 20 * 3;
```

Generated TAC:

```txt
t1 = 20 * 3
t2 = 10 + t1
result = t2
```

Operator precedence is preserved because the AST already encodes precedence.

---

# Assignment Translation

Input:

```nova
let x = 10;
x = x + 1;
```

Generated TAC:

```txt
x = 10
t1 = x + 1
x = t1
```

---

# Print Translation

Input:

```nova
print(x);
```

Generated TAC:

```txt
print x
```

---

# Conditional Translation

Input:

```nova
if x < y {
    print(x);
}
else {
    print(y);
}
```

Generated TAC:

```txt
t1 = x < y
ifFalse t1 goto L1

print x
goto L2

L1:
print y

L2:
```

---

# While Loop Translation

Input:

```nova
while x < 5 {
    print(x);
    x = x + 1;
}
```

Generated TAC:

```txt
L1:
t1 = x < 5

ifFalse t1 goto L2

print x

t2 = x + 1
x = t2

goto L1

L2:
```

---

# TAC Generator Architecture

Implemented Files:

```txt
TACGenerator.h
TACGenerator.cpp
```

Core Components:

```txt
Temporary Variable Generator
Label Generator
Expression Translator
Statement Translator
Instruction Emitter
```

---

# Supported AST Nodes

Expression Nodes:

```txt
LiteralExpr
VariableExpr
BinaryExpr
GroupingExpr
```

Statement Nodes:

```txt
VarDeclStmt
AssignStmt
PrintStmt
BlockStmt
IfStmt
WhileStmt
```

---

# Test Results

## Arithmetic

Input:

```nova
let result = 10 + 20 * 3;
print(result);
```

Output:

```txt
t1 = 20 * 3
t2 = 10 + t1
result = t2
print result
```

---

## Assignment

Input:

```nova
let x = 10;
x = x + 1;
print(x);
```

Output:

```txt
x = 10
t1 = x + 1
x = t1
print x
```

---

## If Else

Output:

```txt
x = 10
y = 20
t1 = x < y
ifFalse t1 goto L1
print x
goto L2
L1:
print y
L2:
```

---

## While Loop

Output:

```txt
x = 1
L1:
t1 = x < 5
ifFalse t1 goto L2
print x
t2 = x + 1
x = t2
goto L1
L2:
```

---

# Deliverables

Implemented:

```txt
TACGenerator.h
TACGenerator.cpp
```

Features:

```txt
✓ Temporary Variable Generation
✓ Arithmetic Translation
✓ Assignment Translation
✓ Conditional Translation
✓ Loop Translation
✓ Label Generation
```

---

# Phase 9 Status

```txt
Status: COMPLETED
```

Compiler Progress:

```txt
Phase 0 ✓
Phase 1 ✓
Phase 2 ✓
Phase 3 ✓
Phase 4 ✓
Phase 5 ✓
Phase 6 ✓
Phase 7 ⬜
Phase 8 ✓
Phase 9 ✓
```

---

# Next Phase

Recommended Next Step:

```txt
Phase 11 — Quadruple Generation
```

Example:

```txt
( *, c, d, t1 )
( +, b, t1, t2 )
( =, t2, -, a )
```

This converts TAC into a structured intermediate representation suitable for optimization and code generation.
