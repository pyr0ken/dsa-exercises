#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

/**
 * @brief N-Dimensional Array backed strictly by a flat 1D raw array
 *        using Row-Major memory layout.
 */
template <typename T>
class NDArray {
private:
    int rank_;
    std::size_t totalSize_;
    int* dims_;
    std::size_t* strides_;
    T* data_;

public:
    NDArray(const int* dims, int numDims)
        : rank_(0), totalSize_(0), dims_(nullptr), strides_(nullptr), data_(nullptr) {
        if (dims == nullptr || numDims <= 0) {
            throw std::invalid_argument("Number of dimensions must be at least 1.");
        }

        std::size_t total = 1;
        const std::size_t maxElements = std::numeric_limits<std::size_t>::max() / sizeof(T);
        for (int i = 0; i < numDims; ++i) {
            if (dims[i] <= 0) {
                throw std::invalid_argument(
                    "Dimension " + std::to_string(i) + " must be positive."
                );
            }
            const std::size_t dimSize = static_cast<std::size_t>(dims[i]);
            if (total > maxElements / dimSize) {
                throw std::overflow_error("Requested array size exceeds memory limit.");
            }
            total *= dimSize;
        }

        rank_ = numDims;
        totalSize_ = total;
        try {
            dims_ = new int[rank_];
            strides_ = new std::size_t[rank_];
            data_ = new T[totalSize_]();
        } catch (...) {
            delete[] dims_;
            delete[] strides_;
            delete[] data_;
            throw;
        }

        for (int i = 0; i < rank_; ++i) {
            dims_[i] = dims[i];
        }

        // Precompute Row-Major strides:
        // stride[N - 1] = 1
        // stride[k]     = stride[k + 1] * dims[k + 1]
        strides_[rank_ - 1] = 1;
        for (int i = rank_ - 2; i >= 0; --i) {
            strides_[i] = strides_[i + 1] * static_cast<std::size_t>(dims_[i + 1]);
        }
    }

    ~NDArray() {
        delete[] dims_;
        delete[] strides_;
        delete[] data_;
    }

    NDArray(const NDArray&) = delete;
    NDArray& operator=(const NDArray&) = delete;

    /**
     * @brief Validates indices and computes the 1D Row-Major offset:
     *        offset = sum(indices[k] * strides[k]) for k = 0 .. N-1.
     */
    std::size_t computeOffset(const int* indices, int numIndices) const {
        if (indices == nullptr) {
            throw std::invalid_argument("Indices array cannot be null.");
        }
        if (numIndices != rank_) {
            throw std::invalid_argument(
                "Expected " + std::to_string(rank_) + " indices, got " +
                std::to_string(numIndices) + "."
            );
        }

        std::size_t offset = 0;
        for (int i = 0; i < rank_; ++i) {
            if (indices[i] < 0 || indices[i] >= dims_[i]) {
                throw std::out_of_range(
                    "Index " + std::to_string(indices[i]) + " out of range [0, " +
                    std::to_string(dims_[i] - 1) + "] at dimension " + std::to_string(i) + "."
                );
            }
            offset += static_cast<std::size_t>(indices[i]) * strides_[i];
        }
        return offset;
    }

    void assign(const int* indices, int numIndices, const T& value) {
        const std::size_t offset = computeOffset(indices, numIndices);
        data_[offset] = value;
    }

    T read(const int* indices, int numIndices) const {
        const std::size_t offset = computeOffset(indices, numIndices);
        return data_[offset];
    }

    const T* elementAddress(const int* indices, int numIndices) const {
        return data_ + computeOffset(indices, numIndices);
    }

    void printAddressInfo(const int* indices, int numIndices) const {
        const std::size_t offset = computeOffset(indices, numIndices);
        std::cout << "Offset calculation: ";
        for (int i = 0; i < rank_; ++i) {
            if (i > 0) std::cout << " + ";
            std::cout << indices[i] << "*" << strides_[i];
        }
        std::cout << " = " << offset << "\n";
        std::cout << "Base address    : " << static_cast<const void*>(data_) << "\n";
        std::cout << "Byte offset     : " << offset << " * " << sizeof(T)
                  << " = " << (offset * sizeof(T)) << " bytes\n";
        std::cout << "Element address : " << static_cast<const void*>(data_ + offset) << "\n";
    }

    int rank() const { return rank_; }
    std::size_t totalSize() const { return totalSize_; }
};

void clearBadInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    int n = 0;
    std::cout << "Enter number of dimensions (N): ";
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Error: Number of dimensions must be a positive integer.\n";
        return 1;
    }

    int* dims = new int[n];
    std::cout << "Enter " << n << " dimension sizes: ";
    for (int i = 0; i < n; ++i) {
        if (!(std::cin >> dims[i])) {
            std::cerr << "Error: Invalid dimension size.\n";
            delete[] dims;
            return 1;
        }
    }

    NDArray<double>* arr = nullptr;
    try {
        arr = new NDArray<double>(dims, n);
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        delete[] dims;
        return 1;
    }
    delete[] dims;

    std::cout << "Created " << arr->rank() << "D array with "
              << arr->totalSize() << " elements.\n";

    int* idx = new int[n];
    int choice = -1;

    while (true) {
        std::cout << "\n1) assign\n2) read\n3) address & offset\n0) exit\nChoice: ";
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            clearBadInput();
            std::cerr << "Error: Invalid menu option.\n";
            continue;
        }
        if (choice == 0) break;

        try {
            if (choice == 1) {
                std::cout << "Enter " << n << " indices and value: ";
                for (int i = 0; i < n; ++i) {
                    if (!(std::cin >> idx[i])) {
                        clearBadInput();
                        throw std::invalid_argument("Invalid integer index.");
                    }
                }
                double value = 0.0;
                if (!(std::cin >> value)) {
                    clearBadInput();
                    throw std::invalid_argument("Invalid numeric value.");
                }
                arr->assign(idx, n, value);
                std::cout << "Assigned successfully (offset = "
                          << arr->computeOffset(idx, n) << ").\n";
            } else if (choice == 2) {
                std::cout << "Enter " << n << " indices: ";
                for (int i = 0; i < n; ++i) {
                    if (!(std::cin >> idx[i])) {
                        clearBadInput();
                        throw std::invalid_argument("Invalid integer index.");
                    }
                }
                const double value = arr->read(idx, n);
                std::cout << "Value = " << value << "\n";
            } else if (choice == 3) {
                std::cout << "Enter " << n << " indices: ";
                for (int i = 0; i < n; ++i) {
                    if (!(std::cin >> idx[i])) {
                        clearBadInput();
                        throw std::invalid_argument("Invalid integer index.");
                    }
                }
                arr->printAddressInfo(idx, n);
            } else {
                std::cerr << "Error: Unknown option.\n";
            }
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << "\n";
        }
    }

    delete[] idx;
    delete arr;
    return 0;
}
