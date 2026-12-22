# N-Dimensional Array (`NDArray`)

Implementation of an N-dimensional array in C++ backed strictly by a flat 1D raw array (no STL containers for storage) using **Row-Major** layout.

---

## Offset & Memory Address Calculation

Given dimensions $(d_0, d_1, \dots, d_{N-1})$, the Row-Major strides are precomputed as:

$$\text{stride}[N - 1] = 1, \qquad \text{stride}[k] = \text{stride}[k + 1] \times d_{k + 1}$$

For any valid index tuple $(i_0, i_1, \dots, i_{N-1})$, the flat 1D offset and exact memory address are:

$$\text{offset} = \sum_{k=0}^{N-1} i_k \cdot \text{stride}[k]$$

$$\text{Address} = \text{BaseAddress} + \text{offset} \times \text{sizeof}(T)$$

## Operations & Validation

- **`assign(indices, numIndices, value)`**: validates input and writes to `data[offset]` in $O(N)$.
- **`read(indices, numIndices)`**: validates input and returns `data[offset]` in $O(N)$.
- **`printAddressInfo(indices, numIndices)`**: displays the stride expansion, flat offset, byte offset, and element memory address.
- **Exception Handling**: throws standard C++ exceptions (`std::invalid_argument`, `std::out_of_range`, `std::overflow_error`) on invalid dimensions, mismatched index counts, or out-of-bounds indices.

---

## How to Compile & Run

```bash
g++ -std=c++17 -O2 -Wall -Wextra ndarray.cpp -o ndarray
./ndarray
```

Example:

```text
Enter number of dimensions (N): 3
Enter 3 dimension sizes: 2 3 4
Created 3D array with 24 elements.

1) assign
2) read
3) address & offset
0) exit
Choice: 1
Enter 3 indices and value: 1 2 3 42.5
Assigned successfully (offset = 23).
```
