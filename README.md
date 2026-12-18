# Data Structures & Algorithm Design Exercises

A collection of implementations and exercise solutions for the Data Structures & Algorithms course at Kharazmi University.

---

## Repository Structure

```text
dsa-exercises/
├── 01-recursion/
│   ├── duplicate_string/
│   │   └── duplicate_string.cpp        # Recursive duplicate string checker
│   └── laplace_determinant/
│       ├── laplace_determinant.cpp     # Recursive Laplace expansion determinant
│       └── README.md                   # Complexity analysis & usage
├── 03-arrays/
│   └── ndarray/
│       ├── ndarray.hpp                 # Generic N-Dimensional Array (raw array storage)
│       ├── main.cpp                    # Interactive NDArray CLI
│       ├── test_ndarray.cpp            # Unit tests (layouts, addresses, exceptions)
│       └── README.md
├── 05-stack/
│   └── expression_calculator/
│       ├── stack.hpp                   # Custom dynamic Stack<T> & ArrayList<T>
│       ├── calculator.hpp              # Infix <-> Postfix / Prefix converter & evaluator
│       ├── main.cpp                    # Interactive Calculator CLI
│       ├── test_calculator.cpp         # Unit tests (precedence, unary ops, errors)
│       └── README.md
├── .gitignore
└── README.md
```

---

## Exercises & Projects

### 01. Recursion: Duplicate String

A string $s$ is defined as **Duplicate** if:
1. Strings of length 0 are Duplicate ($\varepsilon \in \text{Duplicate}$).
2. $s$ is of the form $s_1 s_1$ (formed by repeating a root substring $s_1$).
3. If the first character of $s_1$ is removed, the remainder of $s_1$ is also Duplicate.

#### Examples:
- **Duplicate:** `ALLALL`, `HTMMTMMHTMMTMM`
- **Not Duplicate:** `ALILIALILI`, `HPOPOHPOPO`, `POP`

### 02. Recursion: Laplace Expansion Determinant

Computes the determinant of an $n \times n$ matrix recursively using Laplace (cofactor) expansion along the first row:

$$\det(A) = \sum_{j=0}^{n-1} (-1)^j \, a_{0,j} \, \det(M_{0,j})$$

- **Time Complexity:** $\Theta(n!)$
- **Space Complexity:** $O(n^3)$ (due to minor submatrices allocated along the recursion stack)
- See [01-recursion/laplace_determinant/README.md](01-recursion/laplace_determinant/README.md) for the full derivation.

### 03. Arrays Project: Generic N-Dimensional Array (`NDArray`)

A generic N-dimensional array (`NDArray<T>`) backed strictly by a flat contiguous raw 1D array (zero STL containers):
- **Primary Access Methods:** `assign(indices, value)` and `read(indices)` in $O(N)$ time.
- **Explicit Offset & Memory Address Calculation:** Supports both **Row-Major** and **Column-Major** layouts with precomputed strides, `computeOffset()`, `computeByteOffset()`, `elementAddress()`, and step-by-step `explainAddress()`.
- **Exception Handling:** Full input validation via `InvalidDimensionException`, `DimensionMismatchException`, and `IndexOutOfBoundsException`.
- See [03-arrays/ndarray/README.md](03-arrays/ndarray/README.md) for offset formulas and usage.

### 04. Stack Mini-Project: Expression Calculator (Infix, Postfix & Prefix)

A stack-based mathematical expression converter and evaluator implemented from scratch with a custom dynamic `Stack<T>` (no `std::stack` or `std::vector`):
- **Conversions:** Infix $\to$ Postfix (with optional stack trace), Infix $\to$ Prefix, Postfix $\to$ Infix, and Prefix $\to$ Infix — supports both numeric and symbolic expressions (e.g., `x - y - z * (a + b)`).
- **Evaluators:** Left-to-right Postfix evaluator and right-to-left Prefix evaluator supporting `+`, `-`, `*`, `/`, `%`, right-associative `^`, parentheses, floating-point numbers, and unary minus.
- **Error Handling:** Detects empty input, invalid characters, mismatched parentheses, malformed syntax, and division/modulo by zero via `CalculatorException`.
- See [05-stack/expression_calculator/README.md](05-stack/expression_calculator/README.md) for details.

---

## How to Compile & Run

Using standard `g++`:

```bash
# 01. Duplicate String
cd 01-recursion/duplicate_string
g++ -std=c++17 -O2 duplicate_string.cpp -o duplicate_string
./duplicate_string

# 02. Laplace Determinant
cd 01-recursion/laplace_determinant
g++ -std=c++17 -O2 laplace_determinant.cpp -o laplace_determinant
./laplace_determinant

# 03. NDArray (CLI & Unit Tests)
cd 03-arrays/ndarray
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o ndarray_cli && ./ndarray_cli
g++ -std=c++17 -O2 -Wall -Wextra test_ndarray.cpp -o test_ndarray && ./test_ndarray

# 04. Expression Calculator (CLI & Unit Tests)
cd 05-stack/expression_calculator
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o calculator_cli && ./calculator_cli
g++ -std=c++17 -O2 -Wall -Wextra test_calculator.cpp -o test_calculator && ./test_calculator
```
