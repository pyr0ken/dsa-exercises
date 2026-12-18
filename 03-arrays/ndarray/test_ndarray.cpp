#include "ndarray.hpp"

#include <cassert>
#include <cstdint>
#include <iostream>
#include <sstream>

using namespace dsa;

template <typename ExType, typename Fn>
static void expectThrow(Fn fn, const char* label) {
    bool threw = false;
    try {
        fn();
    } catch (const ExType&) {
        threw = true;
    }
    if (!threw) {
        std::cerr << "FAILED expected exception for: " << label << "\n";
        std::abort();
    }
}

static void testRowMajorAndAddresses() {
    // 3D array with shape [2, 3, 4] -> Row-Major strides = [12, 4, 1]
    NDArray<int> arr({2, 3, 4}, MemoryLayout::RowMajor, 0);
    assert(arr.rank() == 3);
    assert(arr.totalSize() == 24);
    assert(arr.stride(0) == 12 && arr.stride(1) == 4 && arr.stride(2) == 1);

    int counter = 1;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 3; ++j) {
            for (int k = 0; k < 4; ++k) {
                size_t expectedOffset = static_cast<size_t>(i * 12 + j * 4 + k);
                assert(arr.computeOffset({i, j, k}) == expectedOffset);
                assert(arr.computeByteOffset({i, j, k}) == expectedOffset * sizeof(int));

                // Exact pointer arithmetic verification
                uintptr_t expectedAddr =
                    reinterpret_cast<uintptr_t>(arr.baseAddress()) + expectedOffset * sizeof(int);
                uintptr_t actualAddr =
                    reinterpret_cast<uintptr_t>(arr.elementAddress({i, j, k}));
                assert(actualAddr == expectedAddr);

                arr.assign({i, j, k}, counter++);
            }
        }
    }

    counter = 1;
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 3; ++j) {
            for (int k = 0; k < 4; ++k) {
                assert(arr.read({i, j, k}) == counter++);
            }
        }
    }

    // Verify explainAddress formatting runs cleanly
    std::ostringstream oss;
    int idx[3] = {1, 2, 3};
    arr.explainAddress(idx, 3, oss);
    assert(oss.str().find("23 elements") != std::string::npos);
}

static void testColumnMajor() {
    // 3D array [2, 3, 4] -> Column-Major strides = [1, 2, 6]
    NDArray<double> arr({2, 3, 4}, MemoryLayout::ColumnMajor, -1.0);
    assert(arr.stride(0) == 1 && arr.stride(1) == 2 && arr.stride(2) == 6);
    assert(arr.computeOffset({1, 2, 3}) == static_cast<size_t>(1 * 1 + 2 * 2 + 3 * 6)); // 23
    assert(arr.computeOffset({1, 0, 2}) == static_cast<size_t>(1 * 1 + 0 * 2 + 2 * 6)); // 13

    arr.assign({1, 0, 2}, 99.5);
    assert(arr.read({1, 0, 2}) == 99.5);
    assert(arr.read({0, 0, 0}) == -1.0);
}

static void testHigherDimensionsAndRuleOfFive() {
    // 5D array [2, 2, 2, 2, 2]
    NDArray<int> a({2, 2, 2, 2, 2});
    assert(a.totalSize() == 32);
    a.assign({1, 0, 1, 1, 0}, 777);
    assert(a.computeOffset({1, 0, 1, 1, 0}) == 16 + 0 + 4 + 2 + 0);
    assert(a.read({1, 0, 1, 1, 0}) == 777);

    // Deep copy isolation
    NDArray<int> b = a;
    b.assign({1, 0, 1, 1, 0}, 888);
    assert(a.read({1, 0, 1, 1, 0}) == 777);
    assert(b.read({1, 0, 1, 1, 0}) == 888);

    // Move constructor
    NDArray<int> c = static_cast<NDArray<int>&&>(b);
    assert(c.read({1, 0, 1, 1, 0}) == 888);
}

static void testExceptions() {
    // Invalid construction
    expectThrow<InvalidDimensionException>([] { NDArray<int> x(nullptr, 2); }, "null dims");
    expectThrow<InvalidDimensionException>([] { int d[1] = {3}; NDArray<int> x(d, 0); }, "0 dims");
    expectThrow<InvalidDimensionException>([] { NDArray<int> x({2, 0, 4}); }, "zero dim size");
    expectThrow<InvalidDimensionException>([] { NDArray<int> x({2, -3, 4}); }, "negative dim size");
    expectThrow<InvalidDimensionException>([] { NDArray<int> x({}); }, "empty initializer list");

    NDArray<int> arr({2, 3, 4});

    // Dimension mismatch
    expectThrow<DimensionMismatchException>([&] { arr.read(nullptr, 3); }, "null indices");
    expectThrow<DimensionMismatchException>([&] { arr.read({1, 2}); }, "too few indices");
    expectThrow<DimensionMismatchException>([&] { arr.assign({1, 2, 3, 0}, 5); }, "too many indices");

    // Out-of-bounds indices
    expectThrow<IndexOutOfBoundsException>([&] { arr.read({-1, 0, 0}); }, "negative axis 0");
    expectThrow<IndexOutOfBoundsException>([&] { arr.read({2, 0, 0}); }, "upper bound axis 0");
    expectThrow<IndexOutOfBoundsException>([&] { arr.assign({0, 3, 0}, 1); }, "upper bound axis 1");
    expectThrow<IndexOutOfBoundsException>([&] { arr.assign({0, 0, 4}, 1); }, "upper bound axis 2");
    expectThrow<IndexOutOfBoundsException>([&] { (void)arr.dimSize(3); }, "invalid axis dimSize");
    expectThrow<IndexOutOfBoundsException>([&] { (void)arr.stride(3); }, "invalid axis stride");
}

int main() {
    testRowMajorAndAddresses();
    testColumnMajor();
    testHigherDimensionsAndRuleOfFive();
    testExceptions();
    std::cout << "All NDArray unit tests PASSED!\n";
    return 0;
}
