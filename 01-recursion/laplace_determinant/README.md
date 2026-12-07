# Laplace Expansion Determinant

Recursive implementation of the matrix determinant using **Laplace (cofactor) expansion** along the first row:

$$\det(A) = \sum_{j=0}^{n-1} (-1)^{j} \, a_{0,j} \, \det(M_{0,j})$$

where $M_{0,j}$ is the $(n-1) \times (n-1)$ minor matrix obtained by removing row $0$ and column $j$.

---

## Complexity Analysis

### 1. Time Complexity: $\Theta(n!)$

In the worst case (a dense matrix with no zero entries in the expansion row), computing $\det(A)$ for an $n \times n$ matrix makes $n$ recursive calls of size $n - 1$, and each call builds a minor matrix of size $(n - 1) \times (n - 1)$ in $\Theta(n^2)$ time:

$$T(n) = n \cdot T(n - 1) + c \cdot n^3, \qquad T(1) = \Theta(1)$$

Expanding the recurrence:

$$\begin{aligned}
T(n) &= c \cdot n^3 + n \cdot T(n-1) \\
     &= c \cdot n^3 + c \cdot n(n-1)^3 + n(n-1) \cdot T(n-2) \\
     &= c \sum_{k=2}^{n} \frac{n!}{k!} \cdot k^3 + n! \cdot T(1)
\end{aligned}$$

Since $\sum_{k=2}^{n} \frac{k^3}{k!}$ converges to a constant ($\sum_{k=1}^{\infty} \frac{k^3}{k!} = 5e$), the total work is bounded by:

$$T(n) = \Theta(n!)$$

Even if minor construction were avoided (e.g., via column bitmasks/index tracking, reducing per-level overhead to $O(n)$), the recurrence $T(n) = n \cdot T(n - 1) + O(n)$ still yields $\Theta(n!)$ recursive calls.

### 2. Space Complexity: $O(n^3)$

- **Recursion Stack Depth:** $O(n)$ frames, from size $n$ down to $1$.
- **Submatrix Allocations:** At depth $k$ (matrix size $n - k$), `buildMinor` allocates a $(n - k - 1) \times (n - k - 1)$ matrix, occupying $O((n - k)^2)$ space on the active call path.
- **Total Peak Memory:**

$$S(n) = \sum_{k=1}^{n} k^2 = \frac{n(n+1)(2n+1)}{6} = O(n^3)$$

> **Note:** Passing column-exclusion masks instead of copying minor matrices reduces space complexity to $O(n)$ (recursion stack only), though time complexity remains $\Theta(n!)$. For large matrices in practice, LU / Gaussian elimination computes the determinant in $O(n^3)$ time and $O(n^2)$ (or $O(1)$ in-place) space.

---

## How to Compile & Run

```bash
g++ -std=c++17 -O2 laplace_determinant.cpp -o laplace_determinant
./laplace_determinant
```

Example:

```text
Enter matrix size (n): 3
Enter the 3x3 matrix elements:
6 1 1
4 -2 5
2 8 7
Determinant: -306
```
