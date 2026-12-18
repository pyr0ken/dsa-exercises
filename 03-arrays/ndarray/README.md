# NDArray — Generic N-Dimensional Array in C++

A clean, zero-STL-container implementation of an **N-Dimensional Array (`NDArray<T>`)** backed strictly by a single contiguous raw 1D array, supporting both **Row-Major** and **Column-Major** memory layouts, explicit **Offset / Memory Address** computation, and full exception handling.

## Key Design Highlights

1. **Raw-Array-Only Storage:** Uses strictly primitive dynamic arrays (`T* data_`, `size_t* shape_`, `size_t* strides_`) with Rule-of-Five memory management (no `std::vector` or STL containers).
2. **Primary Access Methods:**
   - `assign(indices, value)` — validates indices, computes flat offset, writes value in $O(N)$.
   - `read(indices)` — validates indices, computes flat offset, returns value in $O(N)$.
3. **Explicit Offset & Memory Address Formula:**
   - **Row-Major (default):**
     $$\text{stride}[N-1] = 1, \quad \text{stride}[k] = \prod_{j=k+1}^{N-1} d_j$$
   - **Column-Major:**
     $$\text{stride}[0] = 1, \quad \text{stride}[k] = \prod_{j=0}^{k-1} d_j$$
   - **Flat Element Offset & Exact Memory Address:**
     $$\text{offset}(i_0, \dots, i_{N-1}) = \sum_{k=0}^{N-1} i_k \cdot \text{stride}[k]$$
     $$\text{Addr}(i_0, \dots, i_{N-1}) = \text{BaseAddr} + \text{offset} \times \text{sizeof}(T)$$
   - Inspectable at runtime via `computeOffset()`, `computeByteOffset()`, `elementAddress()`, and `explainAddress()`.
4. **Exception & Input Validation:**
   - `InvalidDimensionException` — null pointer, $N \le 0$, non-positive axis size, or size overflow.
   - `DimensionMismatchException` — null index pointer or wrong number of indices.
   - `IndexOutOfBoundsException` — negative index or index $\ge d_k$ on any axis $k$.

## Compile & Run

```bash
cd 03-arrays/ndarray

# Interactive CLI
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o ndarray_cli
./ndarray_cli

# Automated Unit Tests
g++ -std=c++17 -O2 -Wall -Wextra test_ndarray.cpp -o test_ndarray
./test_ndarray
```
