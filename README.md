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
│       ├── ndarray.cpp                 # N-Dimensional Array (raw 1D array storage)
│       └── README.md                   # Offset formula & usage
├── 05-stack/
│   └── expression_calculator/
│       ├── calculator.cpp              # Infix -> Postfix / Prefix converter & evaluator
│       └── README.md                   # Features & usage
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

### 03. Arrays Project: N-Dimensional Array (`NDArray`)

An N-dimensional array (`NDArray<T>`) backed strictly by a flat 1D raw array with Row-Major layout:
- **Primary Access Methods:** `assign` and `read` in $O(N)$ time.
- **Offset & Memory Address Calculation:** Explicit Row-Major stride/offset computation and memory address display (`computeOffset`, `elementAddress`, `printAddressInfo`).
- **Exception Handling:** Input validation for invalid dimensions, mismatched index counts, and out-of-bounds indices.
- See [03-arrays/ndarray/README.md](03-arrays/ndarray/README.md) for details.

### 04. Stack Mini-Project: Expression Calculator (Infix, Postfix & Prefix)

A stack-based mathematical expression converter and evaluator using a custom dynamic `Stack<T>`:
- **Conversions:** Infix $\to$ Postfix and Infix $\to$ Prefix (supports numeric and symbolic expressions).
- **Evaluators:** Left-to-right Postfix evaluator and right-to-left Prefix evaluator supporting `+`, `-`, `*`, `/`, right-associative `^`, parentheses, decimals, and unary minus.
- **Error Handling:** Detects empty input, invalid characters, mismatched parentheses, malformed syntax, and division by zero.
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

# 03. NDArray
cd 03-arrays/ndarray
g++ -std=c++17 -O2 -Wall -Wextra ndarray.cpp -o ndarray
./ndarray

# 04. Expression Calculator
cd 05-stack/expression_calculator
g++ -std=c++17 -O2 -Wall -Wextra calculator.cpp -o calculator
./calculator
```
