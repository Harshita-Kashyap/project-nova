# Phase 12 — Optimization

## Overview

Phase 12 introduces optimization passes into the Nova compiler.

The goal of optimization is to improve generated intermediate code without changing program behavior.

Optimization operates on the Quadruple Table generated during Phase 11.

---

# Objectives

Implemented:

* Constant Folding
* Algebraic Simplification
* Common Subexpression Elimination
* Dead Code Elimination
* Peephole Optimization
* Copy Propagation

---

# Compiler Pipeline

Before Phase 12:

```txt
Source
 ↓
Lexer
 ↓
Parser
 ↓
AST
 ↓
Semantic Analysis
 ↓
TAC
 ↓
Quadruples
```

After Phase 12:

```txt
Source
 ↓
Lexer
 ↓
Parser
 ↓
AST
 ↓
Semantic Analysis
 ↓
TAC
 ↓
Quadruples
 ↓
Optimization
```

---

# Constant Folding

Compile-time evaluation of constant expressions.

Example:

Before:

```txt
t1 = 10 + 20
```

After:

```txt
t1 = 30
```

Benefit:

```txt
Removes unnecessary runtime computation.
```

---

# Algebraic Simplification

Applies arithmetic identities.

Examples:

Before:

```txt
t1 = x + 0
t2 = y * 1
t3 = z * 0
```

After:

```txt
t1 = x
t2 = y
t3 = 0
```

Rules Implemented:

```txt
x + 0 → x
0 + x → x
x - 0 → x
x * 1 → x
1 * x → x
x * 0 → 0
0 * x → 0
x / 1 → x
```

---

# Common Subexpression Elimination

Detects repeated computations.

Before:

```txt
t1 = a + b
t2 = a + b
```

After:

```txt
t1 = a + b
t2 = t1
```

Benefit:

```txt
Avoids recomputation.
```

---

# Dead Code Elimination

Removes temporary values that are never used.

Before:

```txt
t1 = a + b
```

If:

```txt
t1
```

is never referenced later, the instruction is removed.

Benefit:

```txt
Reduces code size.
```

---

# Peephole Optimization

Examines small instruction windows and removes redundant instructions.

Example:

Before:

```txt
goto L1
L1:
```

After:

```txt
L1:
```

Benefit:

```txt
Removes unnecessary jumps.
```

---

# Copy Propagation

Propagates copied values forward.

Before:

```txt
t1 = a
b = t1
```

After:

```txt
b = a
```

Benefit:

```txt
Removes unnecessary temporary variables.
```

---

# Example Optimization

Input Nova Program:

```nova
let a = 10 + 20;
let b = a + 0;
let c = b * 1;
let d = c * 0;

print(d);
```

---

# Original Quadruples

```txt
+  10  20  t1
=  t1  -   a

+  a   0   t2
=  t2  -   b

*  b   1   t3
=  t3  -   c

*  c   0   t4
=  t4  -   d

print d
```

---

# Optimized Quadruples

```txt
= 30 - t1
= t1 - a

= a - t2
= t2 - b

= b - t3
= t3 - c

= 0 - t4
= t4 - d

print d
```

---

# Implemented Files

```txt
Optimizer.h
Optimizer.cpp
```

---

# Optimization Order

Implemented pipeline:

```txt
Constant Folding
      ↓
Algebraic Simplification
      ↓
Common Subexpression Elimination
      ↓
Copy Propagation
      ↓
Peephole Optimization
      ↓
Dead Code Elimination
```

---

# Results

Implemented:

```txt
✓ Constant Folding
✓ Algebraic Simplification
✓ Common Subexpression Elimination
✓ Dead Code Elimination
✓ Peephole Optimization
✓ Copy Propagation
```

---

# Phase 12 Status

```txt
Status: COMPLETED
```

---

# Next Phase

```txt
Phase 13 — Runtime Environment
```

Topics:

```txt
Activation Records
Runtime Stack
Variable Storage
Parameter Passing
Function Frames
```

This phase begins the transition from compiler optimization into execution infrastructure.
