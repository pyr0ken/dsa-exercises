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
├── .gitignore
└── README.md
```

---

## Exercises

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
```

Example usage:

```bash
$ ./duplicate_string
Enter a string: ALLALL
Duplicate

$ ./duplicate_string
Enter a string: POP
Not Duplicate
```

