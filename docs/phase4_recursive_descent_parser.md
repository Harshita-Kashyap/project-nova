# PHASE 4 — Recursive Descent Parser

## Related Syllabus

- Top Down Parsing
- Predictive Parsing
- Recursive Descent Parsing

## Objective

Build a syntax-checking recursive descent parser for Nova.

The parser consumes tokens from the lexer and verifies that they follow the Nova grammar.

---

## Implemented Features

### Statement Parsing

- [x] Variable declarations
- [x] Assignment statements
- [x] Print statements
- [x] If statements
- [x] While statements
- [x] Blocks

---

### Expression Parsing

- [x] Primary expressions
- [x] Multiplication
- [x] Addition
- [x] Comparison operators
- [x] Parenthesized expressions

---

### Parser Infrastructure

- [x] Token stream navigation
- [x] match()
- [x] check()
- [x] consume()
- [x] advance()
- [x] peek()
- [x] previous()

---

### Error Handling

- [x] Syntax error reporting
- [x] Missing semicolon detection
- [x] Missing brace detection
- [x] Missing parenthesis detection
- [x] Invalid expression detection

---

## Testing

### Valid Program

```nova
let x = 10;
print(x);

Parsing completed successfully.

### InValid Program
let x = 10
print(x);

Syntax Error at line 2:
Expected ';' after variable declaration.

Parsing completed with syntax errors.

Deliverables
 Parser.h
 Parser.cpp
 Recursive descent parser implementation
 Syntax validation support
 Error reporting support
Current Limitation

The parser currently performs:

Tokens → Syntax Validation

It does NOT yet build an AST.

AST generation will be implemented in Phase 6.


