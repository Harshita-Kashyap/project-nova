# Phase 5 — FIRST and FOLLOW

## Project

**Project Nova: Designing and Building a Complete Compiler from First Principles**

---

# Objective

The goal of Phase 5 is to understand and implement FIRST and FOLLOW set computation for context-free grammars.

This phase supports:

* Predictive parsing
* LL(1) parsing
* Grammar validation
* Compiler Design practical implementation

---

# Why FIRST and FOLLOW Matter

FIRST and FOLLOW sets help a parser decide which production rule to use.

Example:

```txt
statement → variableDeclaration
          | printStatement
```

If the next token is:

```txt
LET
```

the parser chooses:

```txt
variableDeclaration
```

If the next token is:

```txt
PRINT
```

the parser chooses:

```txt
printStatement
```

This decision is based on FIRST sets.

---

# Does Recursive Descent Parsing Need FIRST and FOLLOW?

A handwritten recursive descent parser does not always need FIRST and FOLLOW to be computed separately.

In Project Nova, the parser uses manual decisions:

```cpp
if (match(TokenType::LET)) {
    parseVariableDeclaration();
}
else if (match(TokenType::PRINT)) {
    parsePrintStatement();
}
```

This means we are manually applying FIRST-set logic.

However, FIRST and FOLLOW are still very important for:

* Understanding predictive parsing
* Building LL(1) parsing tables
* Checking grammar conflicts
* Completing compiler design practicals
* Validating whether a grammar is suitable for top-down parsing

So FIRST/FOLLOW is included in Project Nova as a compiler-design utility tool.

---

# Tool Location

Recommended structure:

```txt
ProjectNova/
├── src/
│   ├── main.cpp
│   ├── Token.h
│   ├── Lexer.h
│   ├── Lexer.cpp
│   ├── Parser.h
│   └── Parser.cpp
│
├── tools/
│   └── first_follow.cpp
│
├── docs/
│   └── phase5_first_follow.md
```

---

# Important Symbols

| Symbol           | Meaning                |
| ---------------- | ---------------------- |
| `#`              | Epsilon / empty string |
| `$`              | End of input           |
| Uppercase letter | Non-terminal           |
| Lowercase letter | Terminal               |

Example:

```txt
A → a | #
```

means:

```txt
A can produce terminal a or epsilon
```

---

# FIRST Set

## Definition

FIRST(X) is the set of terminals that can appear first in strings derived from X.

If X can derive epsilon, then epsilon is also included.

---

## Example

Grammar:

```txt
A → a | #
```

Then:

```txt
FIRST(A) = { a, # }
```

---

# FOLLOW Set

## Definition

FOLLOW(A) is the set of terminals that can appear immediately after non-terminal A in some sentential form.

The start symbol always contains `$` in its FOLLOW set.

---

## Example

Grammar:

```txt
S → A B
B → b
```

Then:

```txt
FOLLOW(A) = { b }
FOLLOW(S) = { $ }
```

---

# FIRST Rules

## Rule 1

If X is a terminal:

```txt
FIRST(X) = { X }
```

---

## Rule 2

If:

```txt
X → #
```

then:

```txt
# ∈ FIRST(X)
```

---

## Rule 3

If:

```txt
X → Y1 Y2 Y3 ...
```

then add:

```txt
FIRST(Y1) - {#}
```

to FIRST(X).

If Y1 can derive epsilon, then also check Y2.

---

## Rule 4

If all symbols on the right side can derive epsilon, then add:

```txt
#
```

to FIRST(X).

---

# FOLLOW Rules

## Rule 1

Add `$` to the FOLLOW set of the start symbol.

```txt
FOLLOW(S) = { $ }
```

---

## Rule 2

If:

```txt
A → α B β
```

then add:

```txt
FIRST(β) - {#}
```

to FOLLOW(B).

---

## Rule 3

If:

```txt
A → α B
```

or:

```txt
A → α B β
```

where β can derive epsilon, then add:

```txt
FOLLOW(A)
```

to FOLLOW(B).

---

# Implementation File

```txt
tools/first_follow.cpp
```

---

# Grammar Representation

The grammar is stored using:

```cpp
unordered_map<string, vector<string>> grammar;
```

Example:

```cpp
grammar["S"] = {"AB"};
grammar["A"] = {"a", "#"};
grammar["B"] = {"b", "#"};
```

This represents:

```txt
S → AB
A → a | #
B → b | #
```

---

# Implemented Components

* [x] Grammar storage
* [x] Terminal detection
* [x] FIRST computation
* [x] FIRST of string computation
* [x] FOLLOW computation
* [x] Fixed-point iteration for FOLLOW
* [x] Output formatting

---

# Test Case 1

## Grammar

```txt
S → AB
A → a | #
B → b | #
```

## Expected FIRST Sets

```txt
FIRST(S) = { #, a, b }
FIRST(A) = { #, a }
FIRST(B) = { #, b }
```

## Expected FOLLOW Sets

```txt
FOLLOW(S) = { $ }
FOLLOW(A) = { $, b }
FOLLOW(B) = { $ }
```

## Verified Output

```txt
FIRST SETS
----------
FIRST(S) = { # a b }
FIRST(A) = { # a }
FIRST(B) = { # b }

FOLLOW SETS
-----------
FOLLOW(S) = { $ }
FOLLOW(A) = { $ b }
FOLLOW(B) = { $ }
```

---

# Test Case 2

## Grammar

```txt
S → ABC
A → a | #
B → b | #
C → c
```

## Expected FIRST Sets

```txt
FIRST(S) = { a, b, c }
FIRST(A) = { #, a }
FIRST(B) = { #, b }
FIRST(C) = { c }
```

## Expected FOLLOW Sets

```txt
FOLLOW(S) = { $ }
FOLLOW(A) = { b, c }
FOLLOW(B) = { c }
FOLLOW(C) = { $ }
```

## Verified Output

```txt
FIRST SETS
----------
FIRST(S) = { a b c }
FIRST(A) = { # a }
FIRST(B) = { # b }
FIRST(C) = { c }

FOLLOW SETS
-----------
FOLLOW(S) = { $ }
FOLLOW(A) = { b c }
FOLLOW(B) = { c }
FOLLOW(C) = { $ }
```

---

# Compile and Run

From the `tools` folder:

```powershell
g++ first_follow.cpp -o first_follow
./first_follow
```

If the file is still inside `src`, run:

```powershell
g++ first_follow.cpp -o first_follow
./first_follow
```

---

# Phase 5 Checklist

* [x] Understand FIRST sets
* [x] Understand FOLLOW sets
* [x] Implement FIRST
* [x] Implement FOLLOW
* [x] Validate grammar with test case 1
* [x] Validate grammar with test case 2
* [x] Create separate FIRST/FOLLOW utility
* [x] Keep FIRST/FOLLOW separate from main Nova compiler pipeline

---

# Deliverables

* [x] `first_follow.cpp`
* [x] FIRST computation
* [x] FOLLOW computation
* [x] Test grammar validation
* [x] Documentation

---

# Status

✅ **Phase 5 — FIRST and FOLLOW Completed**

---

# Next Phase

## Phase 6 — Abstract Syntax Tree

Current compiler flow:

```txt
Source Code
    ↓
Lexer
    ↓
Tokens
    ↓
Parser
    ↓
Syntax Validation
```

Next goal:

```txt
Source Code
    ↓
Lexer
    ↓
Tokens
    ↓
Parser
    ↓
AST
```

The AST will represent the structure and meaning of the Nova program.
