# Expression Calculator (Infix, Postfix & Prefix)

A stack-based mathematical expression converter and evaluator in C++, implemented using a custom dynamic array-based `Stack<T>`.

---

## Features

- **Custom `Stack<T>`**: dynamic array-backed stack with `push`, `pop`, `peek`, and underflow protection.
- **Conversions**:
  - **Infix $\to$ Postfix** via the Shunting-Yard algorithm.
  - **Infix $\to$ Prefix** via reverse, modified Shunting-Yard (flipped associativity), and reverse.
  - Supports both numeric expressions and symbolic variables (e.g. `a + b * c`).
- **Evaluation**:
  - Evaluates both **Postfix** (left-to-right scan) and **Prefix** (right-to-left scan) using `Stack<double>`.
  - Supports `+`, `-`, `*`, `/`, right-associative `^`, parentheses, decimals, and unary minus.
- **Error Handling**: validates empty input, invalid characters, mismatched parentheses, malformed syntax, and division by zero.

---

## How to Compile & Run

```bash
g++ -std=c++17 -O2 -Wall -Wextra calculator.cpp -o calculator
./calculator
```

Example:

```text
> (10 - 3) - 2 * (4 + 5)
Postfix : 10 3 - 2 4 5 + * -
Prefix  : - - 10 3 * 2 + 4 5
Result (Postfix): -11
Result (Prefix) : -11
```
