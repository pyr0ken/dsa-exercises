# Expression Calculator (Infix, Postfix & Prefix)

A stack-based mathematical expression converter and evaluator written in modern C++17 with **zero STL containers** (built entirely on a custom dynamic `Stack<T>` and `ArrayList<T>`).

## Features

- **Custom Stack (`stack.hpp`):** Raw-array dynamic `Stack<T>` with Rule-of-Five memory management and `StackException` on underflow.
- **Full Conversions:**
  - **Infix $\to$ Postfix** (Shunting-Yard algorithm with optional step-by-step stack trace)
  - **Infix $\to$ Prefix** (Reverse $\to$ Modified Shunting-Yard with flipped associativity $\to$ Reverse)
  - **Postfix $\to$ Infix** and **Prefix $\to$ Infix**
  - Supports both **numeric** and **symbolic** expressions (e.g., `x - y - z * (a + b)`).
- **Dual Evaluation:**
  - **Postfix Evaluation** (left-to-right stack scan)
  - **Prefix Evaluation** (right-to-left stack scan with `lhs` popped before `rhs`)
- **Operators & Precedence:**
  - `+`, `-` (precedence 1, left-associative)
  - `*`, `/`, `%` (precedence 2, left-associative)
  - Unary `-` (`neg`, precedence 3, right-associative — correctly handles `-3^2 = -9`, `(-3)^2 = 9`, `2^-3 = 0.125`, `-(3+4) = -7`)
  - `^` (precedence 4, right-associative — `2^3^2 = 512`)
- **Strict Validation & Error Handling (`CalculatorException`):**
  - Mismatched/unclosed parentheses, empty input, invalid characters, consecutive operators/operands, division/modulo by zero, and symbolic evaluation guard.

## Compile & Run

```bash
cd 05-stack/expression_calculator

# Interactive CLI
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o calculator_cli
./calculator_cli

# Automated Unit Tests
g++ -std=c++17 -O2 -Wall -Wextra test_calculator.cpp -o test_calculator
./test_calculator
```
