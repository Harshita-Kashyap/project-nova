# 🚀 Project Nova — Compiler Project Tracker

## Designing and Building a Complete Compiler from First Principles

---

# Project Vision

Build a complete compiler for a custom programming language called **Nova**.

The project is designed to cover the entire Compiler Design syllabus while producing a portfolio-worthy project.

---

# Project Goals

## Academic Goals

* [x] Master all phases of a compiler
* [x] Complete major compiler practicals through implementation
* [x] Understand compiler internals deeply
* [x] Gain confidence in lexical analysis and language design
* [x] Understand parsing and AST construction
* [x] Understand semantic analysis and type checking
* [x] Understand intermediate representations (TAC & Quadruples)
* [x] Understand compiler optimization techniques
* [x] Understand code generation concepts
* [x] Understand virtual machine architecture

---

## Project Goals

* [x] Design a custom programming language
* [x] Build a working compiler
* [x] Generate intermediate code
* [x] Implement compiler optimizations
* [x] Generate executable instructions
* [x] Build a virtual machine
* [x] Execute Nova programs end-to-end

---

# Current Project Status

## Completed So Far

* [x] Project name finalized: **Project Nova**
* [x] Project title finalized
* [x] Nova v1 language finalized
* [x] Integer-only language design
* [x] Type inference using `let`
* [x] Complete lexer implementation
* [x] Complete grammar design
* [x] Complete recursive descent parser
* [x] AST implementation
* [x] FIRST and FOLLOW utility
* [x] Semantic analyzer
* [x] Symbol table implementation
* [x] Scope management
* [x] Type inference
* [x] Type checking
* [x] Undefined variable detection
* [x] Duplicate declaration detection
* [x] Three Address Code generation
* [x] Quadruple generation
* [x] Constant folding
* [x] Algebraic simplification
* [x] Common subexpression elimination
* [x] Dead code elimination
* [x] Peephole optimization
* [x] Copy propagation
* [x] Runtime environment
* [x] Quadruple interpreter
* [x] Bytecode generation
* [x] Virtual machine
* [x] End-to-end program execution

---

# Overall Progress

| Phase                       | Status         | Progress |
| --------------------------- | -------------- | -------- |
| Planning                    | ✅ Completed    | 100%     |
| Compiler Fundamentals       | ✅ Completed    | 100%     |
| Language Design             | ✅ Completed    | 100%     |
| Lexer                       | ✅ Completed    | 100%     |
| Grammar Design              | ✅ Completed    | 100%     |
| Parser                      | ✅ Completed    | 100%     |
| AST                         | ✅ Completed    | 100%     |
| Semantic Analysis           | ✅ Completed    | 100%     |
| Intermediate Code (TAC)     | ✅ Completed    | 100%     |
| Quadruples                  | ✅ Completed    | 100%     |
| Optimization                | ✅ Completed    | 100%     |
| Runtime Environment         | ✅ Completed    | 100%     |
| Code Generation             | ✅ Completed    | 100%     |
| Virtual Machine             | ✅ Completed    | 100%     |
| Documentation               | 🟡 In Progress | 90%      |
| Operator Precedence Parsing | ⬜ Optional     | 0%       |
| Postfix Conversion          | ⬜ Optional     | 0%       |

---

# Current Project Structure

```txt
ProjectNova/

├── docs/
│   ├── phase0_compiler_fundamentals.md
│   ├── phase1_language_design.md
│   ├── phase2_lexical_analyzer.md
│   ├── phase3_grammar_design.md
│   ├── phase4_recursive_descent_parser.md
│   ├── phase5_first_follow.md
│   ├── phase6_abstract_syntax_tree.md
│   ├── phase8_semantic_analysis.md
│   ├── phase9_intermediate_code_generation.md
│   ├── phase11_quadruples.md
│   ├── phase12_optimization.md
│   ├── phase13_runtime_environment.md
│   ├── phase14_code_generation.md
│   ├── phase15_virtual_machine.md
│   └── todo_tracker.md
│
├── src/
│   ├── Token.h
│   ├── Lexer.h
│   ├── Lexer.cpp
│   ├── Parser.h
│   ├── Parser.cpp
│   ├── AST.h
│   ├── SemanticAnalyzer.h
│   ├── SemanticAnalyzer.cpp
│   ├── TACGenerator.h
│   ├── TACGenerator.cpp
│   ├── QuadrupleGenerator.h
│   ├── QuadrupleGenerator.cpp
│   ├── Optimizer.h
│   ├── Optimizer.cpp
│   ├── RuntimeEnvironment.h
│   ├── RuntimeEnvironment.cpp
│   ├── QuadrupleInterpreter.h
│   ├── QuadrupleInterpreter.cpp
│   ├── CodeGenerator.h
│   ├── CodeGenerator.cpp
│   ├── VirtualMachine.h
│   ├── VirtualMachine.cpp
│   └── main.cpp
│
├── tools/
│   └── first_follow.cpp
│
├── examples/
│   ├── basic.nova
│   ├── if_else.nova
│   ├── while_loop.nova
│   ├── tac_arithmetic.nova
│   ├── tac_assignment.nova
│   ├── quad_arithmetic.nova
│   ├── optimization_test.nova
│   └── runtime_basic.nova
│
└── tests/
```

---

# Current Nova Architecture

```txt
Nova Source
      ↓
Lexer
      ↓
Token Stream
      ↓
Parser
      ↓
Abstract Syntax Tree
      ↓
Semantic Analyzer
      ↓
Three Address Code
      ↓
Quadruple Generation
      ↓
Optimization
      ↓
Bytecode Generation
      ↓
Nova Virtual Machine
      ↓
Program Output
```

---

# Current Completion Estimate

## Compiler Design Syllabus

```txt
≈ 95% Complete
```

Completed:

* Lexical Analysis
* Grammar Design
* Parsing
* FIRST/FOLLOW
* AST
* Semantic Analysis
* Intermediate Code
* Quadruples
* Optimization
* Code Generation
* Runtime Environment
* Virtual Machine

Remaining Optional Practicals:

* Operator Precedence Parsing
* Postfix Conversion

---

## Project Nova

```txt
≈ 90% Complete
```

Nova v1 Achievements:

✓ Custom Programming Language

✓ Recursive Descent Parser

✓ Semantic Analysis

✓ Type Checking

✓ Three Address Code

✓ Quadruples

✓ Optimizer

✓ Bytecode Generator

✓ Virtual Machine

✓ Program Execution

---


---

# PHASE 0 — Compiler Fundamentals

## Objectives

Understand:

- [x] What is a compiler
- [x] Compilation pipeline
- [x] Compiler vs Interpreter
- [x] Source code to machine code journey
- [x] Frontend vs Backend

## Deliverables

- [x] Compiler architecture notes
- [x] Compilation pipeline diagram
- [x] Initial language specification draft

## Knowledge Checklist

- [x] Compiler
- [x] Interpreter
- [x] Assembler
- [x] Linker
- [x] Loader
- [x] Compiler phases

## Notes

Important understanding completed:

- A compiler translates source code.
- A compiler does not execute code.
- The CPU executes final machine code.
- The assembler converts assembly into machine code.
- The linker combines object files and libraries into an executable.
- The loader loads the executable into memory.

## Status

✅ **Phase 0 Completed**

---

# PHASE 1 — Nova Language Design

## Objectives

Design Nova syntax.

## Core Design Decisions

- [x] Language name: **Nova**
- [x] Project name: **Project Nova**
- [x] Type system style: **Type inferred**
- [x] Declaration keyword: `let`
- [x] Nova v1 data type support: **Integer only**
- [x] Strings postponed to future version
- [x] Floats postponed to future version
- [x] Booleans postponed as proper data type to future version

---

## Supported Features in Nova v1

### Variables

```nova
let x = 10;
```

### Arithmetic

```nova
let sum = a + b * c;
```

### Print

```nova
print(sum);
```

### Conditions

```nova
if x > y {
    print(x);
}
```

### While Loops

```nova
while x < 100 {
    x = x + 1;
}
```

### Comments

```nova
// This is a single-line comment
```

---

## Deliverables

- [x] Language grammar document
- [x] Token specification
- [x] Keyword list
- [x] Example programs

## Phase 1 Status

✅ **Phase 1 Completed**

---

# PHASE 2 — Lexical Analyzer

## Related Syllabus

- Lexical Analysis
- Input Buffering
- Specification of Tokens

## Objectives

Convert source code into tokens.

---

## Example

### Input

```nova
let x = 10;
```

### Output

```txt
LET -> let
IDENTIFIER -> x
ASSIGN -> =
NUMBER -> 10
SEMICOLON -> ;
EOF
```

---

## Tasks

- [x] Create `Token` structure
- [x] Create `TokenType` enum
- [x] Implement scanner
- [x] Handle whitespace
- [x] Handle new lines
- [x] Handle comments
- [x] Handle identifiers
- [x] Handle keywords
- [x] Handle operators
- [x] Handle numbers
- [x] Handle invalid characters
- [x] Add EOF token
- [ ] Handle strings — postponed to future Nova version

---

## Testing

- [x] Variable declarations
- [x] Expressions
- [x] Multiple statements
- [x] If statement tokens
- [x] While loop tokens
- [x] Print statement tokens
- [x] Comment handling
- [x] Invalid characters support through `INVALID` token

---

## Lexer Test Program

```nova
// This is a Nova program

let x = 10;
let y = 20;

let sum = x + y;

print(sum);

if x > y {
    print(x);
}

while x < 100 {
    x = x + 1;
}
```

---

## Lexer Output Verified

```txt
LET -> let at line 4
IDENTIFIER -> x at line 4
ASSIGN -> = at line 4
NUMBER -> 10 at line 4
SEMICOLON -> ; at line 4
LET -> let at line 5
IDENTIFIER -> y at line 5
ASSIGN -> = at line 5
NUMBER -> 20 at line 5
SEMICOLON -> ; at line 5
LET -> let at line 7
IDENTIFIER -> sum at line 7
ASSIGN -> = at line 7
IDENTIFIER -> x at line 7
PLUS -> + at line 7
IDENTIFIER -> y at line 7
SEMICOLON -> ; at line 7
PRINT -> print at line 9
LEFT_PAREN -> ( at line 9
IDENTIFIER -> sum at line 9
RIGHT_PAREN -> ) at line 9
SEMICOLON -> ; at line 9
IF -> if at line 11
IDENTIFIER -> x at line 11
GREATER -> > at line 11
IDENTIFIER -> y at line 11
LEFT_BRACE -> { at line 11
PRINT -> print at line 12
LEFT_PAREN -> ( at line 12
IDENTIFIER -> x at line 12
RIGHT_PAREN -> ) at line 12
SEMICOLON -> ; at line 12
RIGHT_BRACE -> } at line 13
WHILE -> while at line 15
IDENTIFIER -> x at line 15
LESS -> < at line 15
NUMBER -> 100 at line 15
LEFT_BRACE -> { at line 15
IDENTIFIER -> x at line 16
ASSIGN -> = at line 16
IDENTIFIER -> x at line 16
PLUS -> + at line 16
NUMBER -> 1 at line 16
SEMICOLON -> ; at line 16
RIGHT_BRACE -> } at line 17
EOF ->  at line 18
```

---

## Compile and Run Command

From inside the `src` folder:

```powershell
g++ lexer.cpp -o lexer
./lexer
```

---


## Phase 2 Final Improvements

* [x] Move source program from hardcoded string to `.nova` file input
* [x] Improve error reporting for invalid characters
* [x] Add formal lexer test files
* [x] Separate lexer into `.h` and `.cpp`
* [x] Compile separated lexer successfully
* [x] Remove character escape warnings
* [x] Test lexer using `basic.nova`
* [x] Test invalid character handling using `invalid.nova`

## Final Lexer Structure

```txt
src/
├── Token.h
├── Lexer.h
├── Lexer.cpp
└── main.cpp
```

## Final Lexer Compile Command

```powershell
g++ main.cpp Lexer.cpp -o nova
```

## Final Lexer Run Command

```powershell
./nova ../examples/basic.nova
```

## Verified Output Summary

The lexer successfully recognizes:

* [x] `let`
* [x] identifiers
* [x] assignment operator
* [x] numbers
* [x] semicolons
* [x] arithmetic operators
* [x] `print`
* [x] parentheses
* [x] comments
* [x] EOF token

## Phase 2 Status

✅ **Phase 2 — Lexical Analyzer Completed**

---

# PHASE 3 — Grammar Design

## Related Syllabus

* Context Free Grammars
* Writing Grammars

## Objective

Design the final grammar for Nova v1 before building the parser.

The grammar will define which token sequences are valid Nova programs.

## Tasks

[x] Design final CFG
[x] Define terminals
[x] Define non-terminals
[x] Remove ambiguity
[x] Verify grammar
[x] Prepare grammar for recursive descent parser
[x] Confirm operator precedence grammar
[x] Confirm statement grammar
[x] Confirm block grammar
[x] Grammar document drafted
[x] Parser design notes drafted
[x] Final Nova v1 CFG completed
[x] List of terminals completed
[x] List of non-terminals completed
[x] Example derivation completed
## Status

✅ Phase 3 — Grammar Design Completed


# PHASE 4 — Recursive Descent Parser

## Related Syllabus

- Top Down Parsing
- Predictive Parsing
- Recursive Descent Parsing

## Tasks

- [x] Parse expressions
- [x] Parse statements
- [x] Parse blocks
- [x] Parse if statements
- [x] Parse while loops
- [x] Parse print statements
- [x] Detect syntax errors

## Deliverables

- [x] Parser.cpp
- [x] Parser.h

## Status

⬜ **Completed**

---

# PHASE 5 — FIRST and FOLLOW

## Related Practical

FIRST/FOLLOW Computation

## Tasks

- [x] Implement FIRST
- [x] Implement FOLLOW
- [x] Validate grammar

## Deliverables
    //tools/first_follow.cpp
- [x] first_follow.cpp

## Status

⬜ **Not Started**

---

# PHASE 6 — Abstract Syntax Tree

# PHASE 6 — Abstract Syntax Tree

## Objectives

Create AST representation.

## Tasks

- [x] AST Node Base Class
- [x] Expression Nodes
- [x] Statement Nodes
- [x] Binary Expression Nodes
- [ ] Unary Expression Nodes — optional for Nova v1
- [x] Literal Nodes
- [x] Variable Nodes
- [x] Variable Declaration Nodes
- [x] Assignment Nodes
- [x] Print Statement Nodes
- [x] Block Statement Nodes
- [x] If Statement Nodes
- [x] While Statement Nodes
- [x] Parser updated to generate AST
- [x] AST output tested with basic program
- [x] AST output tested with arithmetic precedence

## Deliverables

- [x] AST.h
- [x] Parser updated for AST generation
- [x] AST visualizer using print methods
- [x] Test assignment AST
- [x] Test if statement AST
- [x] Test if-else statement AST
- [x] Test while loop AST
- [x] Test block AST
- [x] Test parenthesized expression AST

## Status

**Completed**


---

# PHASE 7 — Operator Precedence Parsing

## Related Practical

- Leading
- Trailing
- Operator Precedence Parser

## Tasks

- [ ] Compute Leading
- [ ] Compute Trailing
- [ ] Create precedence table
- [ ] Validate expressions

## Status

⬜ **Syllabus Topic Not Connectend to Project**

---

# PHASE 8 — Semantic Analysis

## Tasks

- [x] Symbol table
- [x] Scope management
- [x] Variable declarations
- [x] Type validation
- [x] Undefined variable detection
- [x] Duplicate declaration detection

## Deliverables

- [x] Semantic Analyzer

## Status

✅ Completed


---

# PHASE 9 — Intermediate Code Generation

## Tasks

- [x] Temporary variable generation
- [x] Assignment translation
- [x] Arithmetic translation
- [x] Conditional translation
- [x] Loop translation

## Deliverables

- [x] TACGenerator.h
- [x] TACGenerator.cpp

## Status

✅ Completed

---

# PHASE 10 — Postfix Conversion

## Related Practical

Postfix Generation

## Tasks

- [ ] Infix to postfix
- [ ] Stack implementation
- [ ] Expression evaluation

## Status

⬜ **Syllabus Topic Not Connectend to Project**

---


# PHASE 11 — Quadruples

## Tasks

- [x] Quadruple structure
- [x] Generate quadruples
- [x] Print quadruple table

## Status

✅ Completed

---

# PHASE 12 — Optimization

## Optimizations

### Constant Folding
- [x] Implement

### Common Subexpression Elimination
- [x] Implement

### Dead Code Elimination
- [x] Implement

### Algebraic Simplification
- [x] Implement

### Peephole Optimization
- [x] Implement

### Copy Propagation
- [x] Implement

## Status

✅ Completed

# PHASE 13 — Runtime Environment

## Tasks

- [x] Runtime variable storage
- [x] Runtime scope stack
- [x] Variable lookup
- [x] Variable assignment
- [x] Quadruple execution engine
- [x] Execute arithmetic
- [x] Execute assignments
- [x] Execute print
- [x] Execute if/else
- [x] Execute while loops
- [ ] Activation records
- [ ] Parameter passing

## Status

✅ Completed for Nova v1

---

# PHASE 14 — Code Generation

## Tasks

- [x] Generate pseudo assembly
- [x] Register allocation basics
- [x] Generate target instructions

## Status

✅ Completed

---

# PHASE 15 — Virtual Machine Advanced

## Tasks

- [x] Instruction set
- [x] VM memory
- [x] Stack
- [x] Execution engine
- [x] Program counter
- [x] Label map
- [x] Arithmetic execution
- [x] Conditional execution
- [x] Loop execution

## Status

✅ Completed



# Future Enhancements (Nova v2+)

## Language Features

* [ ] Boolean Type (`bool`)
* [ ] String Type (`string`)
* [ ] Float Type (`float`)
* [ ] Character Type (`char`)
* [ ] Logical Operators (`&&`, `||`, `!`)
* [ ] For Loops
* [ ] Switch Statements

---

## Functions & Runtime

* [ ] Functions
* [ ] Parameters
* [ ] Return Statements
* [ ] Activation Records
* [ ] Call Stack Frames
* [ ] Recursion Support

---

## Data Structures

* [ ] Arrays
* [ ] Dynamic Arrays
* [ ] Structures
* [ ] Classes
* [ ] Objects
* [ ] Enums

---

## Advanced Compiler Features

* [ ] Control Flow Graph (CFG)
* [ ] Data Flow Analysis
* [ ] SSA (Static Single Assignment)
* [ ] Advanced Register Allocation
* [ ] Advanced Optimizations
* [ ] Bytecode Serialization
* [ ] Module System
* [ ] Package Manager

---

## Runtime & VM

* [ ] Heap Memory Manager
* [ ] Garbage Collection
* [ ] Exception Handling
* [ ] Debugger Support
* [ ] Profiler

---

## Backend Targets

* [ ] LLVM Backend
* [ ] x86 Assembly Generation
* [ ] ARM Assembly Generation
* [ ] Native Executable Generation
* [ ] JIT Compilation

---

## Developer Ecosystem

* [ ] REPL (Interactive Shell)
* [ ] IDE Integration
* [ ] Syntax Highlighting
* [ ] Language Server (LSP)
* [ ] VS Code Extension
* [ ] Documentation Generator

---

## Long-Term Vision

Nova v1:

* ✓ Complete Compiler Pipeline
* ✓ Optimizer
* ✓ Bytecode Generator
* ✓ Virtual Machine

Nova v2:

* Functions
* Recursion
* Arrays
* Strings
* Booleans

Nova v3:

* Classes
* Objects
* Modules
* Advanced VM

Nova v4:

* LLVM Backend
* Native Compilation
* JIT Compiler

```
```

# Final Success Criteria

## Core Compiler Goals

* [x] Custom language designed
* [x] Complete lexer implemented
* [x] Complete grammar designed
* [x] Recursive descent parser implemented
* [x] AST implemented
* [x] Semantic analyzer implemented
* [x] Symbol table implemented
* [x] Scope resolution implemented
* [x] Type checking implemented

---

## Intermediate Representation

* [x] Three Address Code generation
* [x] Quadruple generation
* [x] Intermediate code visualization

---

## Optimization

* [x] Constant folding
* [x] Algebraic simplification
* [x] Common subexpression elimination
* [x] Dead code elimination
* [x] Peephole optimization
* [x] Copy propagation

---

## Backend

* [x] Runtime environment
* [x] Bytecode generation
* [x] Virtual machine
* [x] Program execution

---

## Documentation

* [x] Phase documentation completed
* [x] Architecture documented
* [x] Project tracker completed
* [ ] Final README polish
* [ ] GitHub repository ready

---

## Academic Goals

* [x] Compiler Design syllabus mastered
* [x] Major compiler practicals implemented
* [x] End-to-end compiler pipeline built
* [x] Understanding of compiler internals achieved

---

## Nova v1 Completion

```txt
Language Design        ✓
Lexer                  ✓
Parser                 ✓
AST                    ✓
Semantic Analysis      ✓
TAC                    ✓
Quadruples             ✓
Optimization           ✓
Runtime Environment    ✓
Code Generation        ✓
Virtual Machine        ✓
Documentation          ✓

Nova v1 Status: COMPLETED
```

---

## Project Completion Estimate

```txt
Compiler Pipeline      : 100%
Runtime & VM           : 100%
Documentation          : 95%
GitHub Packaging       : 90%

Overall Project Nova v1: ~95%
```

