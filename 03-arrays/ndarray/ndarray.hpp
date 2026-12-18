#ifndef DSA_NDARRAY_HPP
#define DSA_NDARRAY_HPP

#include <cstddef>
#include <cstdint>
#include <exception>
#include <initializer_list>
#include <iomanip>
#include <limits>
#include <ostream>
#include <string>

namespace dsa {

// ============================================================================
// Memory Layout Policy
// ============================================================================
enum class MemoryLayout {
    RowMajor,    // C / C++ / Java order: last axis changes fastest
    ColumnMajor  // Fortran / MATLAB order: first axis changes fastest
};

// ============================================================================
// Exception Hierarchy for NDArray
// ============================================================================
class NDArrayException : public std::exception {
protected:
    std::string message_;
public:
    explicit NDArrayException(const std::string& msg) : message_(msg) {}
    const char* what() const noexcept override { return message_.c_str(); }
};

class InvalidDimensionException : public NDArrayException {
public:
    explicit InvalidDimensionException(const std::string& msg)
        : NDArrayException("InvalidDimensionException: " + msg) {}
};

class DimensionMismatchException : public NDArrayException {
public:
    explicit DimensionMismatchException(const std::string& msg)
        : NDArrayException("DimensionMismatchException: " + msg) {}
};

class IndexOutOfBoundsException : public NDArrayException {
public:
    explicit IndexOutOfBoundsException(const std::string& msg)
        : NDArrayException("IndexOutOfBoundsException: " + msg) {}
};

// ============================================================================
// Generic N-Dimensional Array (Raw-Array-Only Storage, Zero STL Containers)
// ============================================================================
template <typename T>
class NDArray {
private:
    size_t rank_;           // Number of dimensions (N)
    size_t totalSize_;      // Total number of elements: d_0 * d_1 * ... * d_{N-1}
    size_t* shape_;         // Raw array of dimension sizes [d_0, d_1, ..., d_{N-1}]
    size_t* strides_;       // Raw array of precomputed element strides per axis
    T* data_;               // Flat 1D contiguous raw array holding all elements
    MemoryLayout layout_;   // RowMajor or ColumnMajor

    void allocateAndInit(const int* dims, int numDims, MemoryLayout layout, const T& initialValue) {
        if (dims == nullptr) {
            throw InvalidDimensionException("Dimension array pointer must not be null.");
        }
        if (numDims <= 0) {
            throw InvalidDimensionException(
                "Number of dimensions must be >= 1 (received " + std::to_string(numDims) + ")."
            );
        }

        // Validate every dimension and check for multiplication overflow
        size_t total = 1;
        const size_t maxElements = std::numeric_limits<size_t>::max() / sizeof(T);
        for (int i = 0; i < numDims; ++i) {
            if (dims[i] <= 0) {
                throw InvalidDimensionException(
                    "Dimension " + std::to_string(i) + " must be > 0 (received " +
                    std::to_string(dims[i]) + ")."
                );
            }
            size_t dimVal = static_cast<size_t>(dims[i]);
            if (total > maxElements / dimVal) {
                throw InvalidDimensionException(
                    "Total NDArray byte size overflows addressable memory."
                );
            }
            total *= dimVal;
        }

        rank_ = static_cast<size_t>(numDims);
        totalSize_ = total;
        layout_ = layout;

        shape_ = nullptr;
        strides_ = nullptr;
        data_ = nullptr;

        try {
            shape_ = new size_t[rank_];
            strides_ = new size_t[rank_];
            data_ = new T[totalSize_];
        } catch (...) {
            delete[] shape_;
            delete[] strides_;
            delete[] data_;
            shape_ = nullptr;
            strides_ = nullptr;
            data_ = nullptr;
            rank_ = 0;
            totalSize_ = 0;
            throw;
        }

        for (size_t i = 0; i < rank_; ++i) {
            shape_[i] = static_cast<size_t>(dims[i]);
        }

        computeStrides();

        for (size_t i = 0; i < totalSize_; ++i) {
            data_[i] = initialValue;
        }
    }

    /**
     * Precomputes element strides for O(N) flat offset calculation:
     *
     * Row-Major:
     *   stride[N - 1] = 1
     *   stride[k]     = stride[k + 1] * shape[k + 1]   for k = N-2 down to 0
     *   offset(i_0, ..., i_{N-1}) = sum_{k=0}^{N-1} (i_k * stride[k])
     *
     * Column-Major:
     *   stride[0]     = 1
     *   stride[k]     = stride[k - 1] * shape[k - 1]   for k = 1 up to N-1
     *   offset(i_0, ..., i_{N-1}) = sum_{k=0}^{N-1} (i_k * stride[k])
     */
    void computeStrides() {
        if (layout_ == MemoryLayout::RowMajor) {
            strides_[rank_ - 1] = 1;
            for (size_t k = rank_ - 1; k > 0; --k) {
                strides_[k - 1] = strides_[k] * shape_[k];
            }
        } else {
            strides_[0] = 1;
            for (size_t k = 1; k < rank_; ++k) {
                strides_[k] = strides_[k - 1] * shape_[k - 1];
            }
        }
    }

    void validateIndices(const int* indices, int numDims) const {
        if (indices == nullptr) {
            throw DimensionMismatchException("Index array pointer must not be null.");
        }
        if (numDims < 0 || static_cast<size_t>(numDims) != rank_) {
            throw DimensionMismatchException(
                "Expected " + std::to_string(rank_) + " indices, but got " +
                std::to_string(numDims) + "."
            );
        }
        for (size_t k = 0; k < rank_; ++k) {
            if (indices[k] < 0 || static_cast<size_t>(indices[k]) >= shape_[k]) {
                throw IndexOutOfBoundsException(
                    "Axis " + std::to_string(k) + " index " + std::to_string(indices[k]) +
                    " is out of bounds [0, " + std::to_string(shape_[k] - 1) + "]."
                );
            }
        }
    }

public:
    // Construct from raw C-style dimension array
    NDArray(const int* dims, int numDims,
            MemoryLayout layout = MemoryLayout::RowMajor,
            const T& initialValue = T())
        : rank_(0), totalSize_(0), shape_(nullptr), strides_(nullptr),
          data_(nullptr), layout_(layout) {
        allocateAndInit(dims, numDims, layout, initialValue);
    }

    // Construct from initializer list: e.g., NDArray<int>({2, 3, 4})
    NDArray(std::initializer_list<int> dims,
            MemoryLayout layout = MemoryLayout::RowMajor,
            const T& initialValue = T())
        : rank_(0), totalSize_(0), shape_(nullptr), strides_(nullptr),
          data_(nullptr), layout_(layout) {
        if (dims.size() == 0) {
            throw InvalidDimensionException("Dimension list must not be empty.");
        }
        int n = static_cast<int>(dims.size());
        int* rawDims = new int[n];
        int idx = 0;
        for (int d : dims) rawDims[idx++] = d;
        try {
            allocateAndInit(rawDims, n, layout, initialValue);
        } catch (...) {
            delete[] rawDims;
            throw;
        }
        delete[] rawDims;
    }

    // Copy constructor (deep copy)
    NDArray(const NDArray& other)
        : rank_(other.rank_), totalSize_(other.totalSize_),
          shape_(nullptr), strides_(nullptr), data_(nullptr), layout_(other.layout_) {
        if (rank_ > 0) {
            shape_ = new size_t[rank_];
            strides_ = new size_t[rank_];
            data_ = new T[totalSize_];
            for (size_t i = 0; i < rank_; ++i) {
                shape_[i] = other.shape_[i];
                strides_[i] = other.strides_[i];
            }
            for (size_t i = 0; i < totalSize_; ++i) {
                data_[i] = other.data_[i];
            }
        }
    }

    // Copy assignment (copy-and-swap idiom for strong exception safety)
    NDArray& operator=(const NDArray& other) {
        if (this == &other) return *this;
        NDArray copy(other);
        swap(copy);
        return *this;
    }

    // Move constructor
    NDArray(NDArray&& other) noexcept
        : rank_(other.rank_), totalSize_(other.totalSize_),
          shape_(other.shape_), strides_(other.strides_),
          data_(other.data_), layout_(other.layout_) {
        other.rank_ = 0;
        other.totalSize_ = 0;
        other.shape_ = nullptr;
        other.strides_ = nullptr;
        other.data_ = nullptr;
    }

    // Move assignment
    NDArray& operator=(NDArray&& other) noexcept {
        if (this == &other) return *this;
        delete[] shape_;
        delete[] strides_;
        delete[] data_;
        rank_ = other.rank_;
        totalSize_ = other.totalSize_;
        shape_ = other.shape_;
        strides_ = other.strides_;
        data_ = other.data_;
        layout_ = other.layout_;
        other.rank_ = 0;
        other.totalSize_ = 0;
        other.shape_ = nullptr;
        other.strides_ = nullptr;
        other.data_ = nullptr;
        return *this;
    }

    ~NDArray() {
        delete[] shape_;
        delete[] strides_;
        delete[] data_;
    }

    void swap(NDArray& other) noexcept {
        size_t tr = rank_; rank_ = other.rank_; other.rank_ = tr;
        size_t tt = totalSize_; totalSize_ = other.totalSize_; other.totalSize_ = tt;
        size_t* ts = shape_; shape_ = other.shape_; other.shape_ = ts;
        size_t* tst = strides_; strides_ = other.strides_; other.strides_ = tst;
        T* td = data_; data_ = other.data_; other.data_ = td;
        MemoryLayout tl = layout_; layout_ = other.layout_; other.layout_ = tl;
    }

    // ========================================================================
    // Offset & Memory Address Computation (Core Requirement 2.3)
    // ========================================================================

    // Compute flat 1D element offset from N-dimensional indices
    size_t computeOffset(const int* indices, int numDims) const {
        validateIndices(indices, numDims);
        size_t offset = 0;
        for (size_t k = 0; k < rank_; ++k) {
            offset += static_cast<size_t>(indices[k]) * strides_[k];
        }
        return offset;
    }

    size_t computeOffset(std::initializer_list<int> indices) const {
        int n = static_cast<int>(indices.size());
        if (n == 0) {
            throw DimensionMismatchException("Index list must not be empty.");
        }
        int* raw = new int[n];
        int p = 0;
        for (int v : indices) raw[p++] = v;
        size_t offset = 0;
        try {
            offset = computeOffset(raw, n);
        } catch (...) {
            delete[] raw;
            throw;
        }
        delete[] raw;
        return offset;
    }

    // Exact byte offset from base address: offset * sizeof(T)
    size_t computeByteOffset(const int* indices, int numDims) const {
        return computeOffset(indices, numDims) * sizeof(T);
    }

    size_t computeByteOffset(std::initializer_list<int> indices) const {
        return computeOffset(indices) * sizeof(T);
    }

    // Exact memory address of element: baseAddress + offset
    const T* elementAddress(const int* indices, int numDims) const {
        return data_ + computeOffset(indices, numDims);
    }

    const T* elementAddress(std::initializer_list<int> indices) const {
        return data_ + computeOffset(indices);
    }

    const T* baseAddress() const noexcept { return data_; }

    // ========================================================================
    // Primary Access Methods: assign & read (Core Requirement 1)
    // ========================================================================

    void assign(const int* indices, int numDims, const T& value) {
        size_t offset = computeOffset(indices, numDims);
        data_[offset] = value;
    }

    void assign(std::initializer_list<int> indices, const T& value) {
        size_t offset = computeOffset(indices);
        data_[offset] = value;
    }

    T read(const int* indices, int numDims) const {
        size_t offset = computeOffset(indices, numDims);
        return data_[offset];
    }

    T read(std::initializer_list<int> indices) const {
        size_t offset = computeOffset(indices);
        return data_[offset];
    }

    // ========================================================================
    // Metadata & Inspection Helpers
    // ========================================================================

    size_t rank() const noexcept { return rank_; }
    size_t totalSize() const noexcept { return totalSize_; }
    size_t totalBytes() const noexcept { return totalSize_ * sizeof(T); }
    MemoryLayout layout() const noexcept { return layout_; }

    size_t dimSize(size_t axis) const {
        if (axis >= rank_) {
            throw IndexOutOfBoundsException(
                "Axis " + std::to_string(axis) + " out of bounds [0, " +
                std::to_string(rank_ - 1) + "]."
            );
        }
        return shape_[axis];
    }

    size_t stride(size_t axis) const {
        if (axis >= rank_) {
            throw IndexOutOfBoundsException(
                "Axis " + std::to_string(axis) + " out of bounds [0, " +
                std::to_string(rank_ - 1) + "]."
            );
        }
        return strides_[axis];
    }

    void fill(const T& value) {
        for (size_t i = 0; i < totalSize_; ++i) {
            data_[i] = value;
        }
    }

    // Prints full step-by-step Offset & Memory Address breakdown
    void explainAddress(const int* indices, int numDims, std::ostream& out) const {
        size_t elemOffset = computeOffset(indices, numDims);
        size_t byteOff = elemOffset * sizeof(T);
        uintptr_t baseAddr = reinterpret_cast<uintptr_t>(data_);
        uintptr_t targetAddr = reinterpret_cast<uintptr_t>(data_ + elemOffset);

        out << "Layout      : "
            << (layout_ == MemoryLayout::RowMajor ? "Row-Major" : "Column-Major") << "\n";
        out << "Shape       : [";
        for (size_t k = 0; k < rank_; ++k) out << shape_[k] << (k + 1 < rank_ ? ", " : "");
        out << "]\n";
        out << "Strides     : [";
        for (size_t k = 0; k < rank_; ++k) out << strides_[k] << (k + 1 < rank_ ? ", " : "");
        out << "]\n";
        out << "Offset Calc : ";
        for (size_t k = 0; k < rank_; ++k) {
            out << "(" << indices[k] << " * " << strides_[k] << ")";
            if (k + 1 < rank_) out << " + ";
        }
        out << " = " << elemOffset << " elements\n";
        out << "Byte Offset : " << elemOffset << " * sizeof(T)=" << sizeof(T)
            << " = " << byteOff << " bytes\n";
        out << "Base Addr   : 0x" << std::hex << baseAddr << std::dec << "\n";
        out << "Target Addr : 0x" << std::hex << targetAddr << std::dec
            << " (Base + " << byteOff << ")\n";
        out << "Value       : " << data_[elemOffset] << "\n";
    }
};

} // namespace dsa

#endif // DSA_NDARRAY_HPP
