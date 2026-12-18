#include "ndarray.hpp"

#include <iostream>
#include <limits>
#include <string>

using namespace dsa;

static void clearBadInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static void printMenu() {
    std::cout << "\n--- NDArray Interactive CLI ---\n"
              << "1) assign(indices..., value)\n"
              << "2) read(indices...)\n"
              << "3) explainAddress(indices...)  [Offset & Memory Address]\n"
              << "4) show array info (shape, strides, base address)\n"
              << "5) fill(value)\n"
              << "0) exit\n"
              << "Select option: ";
}

int main() {
    std::cout << "=== N-Dimensional Array (NDArray) ===\n";

    int numDims = 0;
    std::cout << "Enter number of dimensions (N >= 1): ";
    if (!(std::cin >> numDims)) {
        std::cerr << "Error: Invalid numeric input for number of dimensions.\n";
        return 1;
    }

    if (numDims <= 0) {
        std::cerr << "InvalidDimensionException: Number of dimensions must be >= 1.\n";
        return 1;
    }

    int* dims = new int[numDims];
    std::cout << "Enter " << numDims << " dimension sizes (space-separated): ";
    for (int i = 0; i < numDims; ++i) {
        if (!(std::cin >> dims[i])) {
            std::cerr << "Error: Invalid numeric input for dimension " << i << ".\n";
            delete[] dims;
            return 1;
        }
    }

    int layoutChoice = 1;
    std::cout << "Select memory layout (1 = Row-Major, 2 = Column-Major): ";
    if (!(std::cin >> layoutChoice) || (layoutChoice != 1 && layoutChoice != 2)) {
        std::cerr << "Error: Invalid layout choice. Expected 1 or 2.\n";
        delete[] dims;
        return 1;
    }
    MemoryLayout layout = (layoutChoice == 1) ? MemoryLayout::RowMajor : MemoryLayout::ColumnMajor;

    NDArray<double>* arr = nullptr;
    try {
        arr = new NDArray<double>(dims, numDims, layout, 0.0);
    } catch (const NDArrayException& ex) {
        std::cerr << ex.what() << "\n";
        delete[] dims;
        return 1;
    }
    delete[] dims;

    std::cout << "\nCreated " << arr->rank() << "D array (" << arr->totalSize()
              << " elements, " << arr->totalBytes() << " bytes) at base address "
              << arr->baseAddress() << ".\n";

    int* idxBuf = new int[arr->rank()];
    int choice = -1;

    while (true) {
        printMenu();
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            clearBadInput();
            std::cerr << "Error: Please enter a valid menu number.\n";
            continue;
        }
        if (choice == 0) break;

        try {
            if (choice == 1) {
                std::cout << "Enter " << arr->rank() << " indices followed by value: ";
                for (size_t k = 0; k < arr->rank(); ++k) {
                    if (!(std::cin >> idxBuf[k])) {
                        clearBadInput();
                        throw InvalidDimensionException("Non-integer index entered.");
                    }
                }
                double val = 0.0;
                if (!(std::cin >> val)) {
                    clearBadInput();
                    throw InvalidDimensionException("Invalid numeric value entered.");
                }
                arr->assign(idxBuf, static_cast<int>(arr->rank()), val);
                std::cout << "Assigned successfully (flat offset = "
                          << arr->computeOffset(idxBuf, static_cast<int>(arr->rank())) << ").\n";
            } else if (choice == 2) {
                std::cout << "Enter " << arr->rank() << " indices: ";
                for (size_t k = 0; k < arr->rank(); ++k) {
                    if (!(std::cin >> idxBuf[k])) {
                        clearBadInput();
                        throw InvalidDimensionException("Non-integer index entered.");
                    }
                }
                double val = arr->read(idxBuf, static_cast<int>(arr->rank()));
                std::cout << "Value = " << val << "\n";
            } else if (choice == 3) {
                std::cout << "Enter " << arr->rank() << " indices: ";
                for (size_t k = 0; k < arr->rank(); ++k) {
                    if (!(std::cin >> idxBuf[k])) {
                        clearBadInput();
                        throw InvalidDimensionException("Non-integer index entered.");
                    }
                }
                arr->explainAddress(idxBuf, static_cast<int>(arr->rank()), std::cout);
            } else if (choice == 4) {
                std::cout << "Rank        : " << arr->rank() << "\n"
                          << "Layout      : "
                          << (arr->layout() == MemoryLayout::RowMajor ? "Row-Major" : "Column-Major") << "\n"
                          << "Shape       : [";
                for (size_t k = 0; k < arr->rank(); ++k)
                    std::cout << arr->dimSize(k) << (k + 1 < arr->rank() ? ", " : "");
                std::cout << "]\nStrides     : [";
                for (size_t k = 0; k < arr->rank(); ++k)
                    std::cout << arr->stride(k) << (k + 1 < arr->rank() ? ", " : "");
                std::cout << "]\nTotal Size  : " << arr->totalSize() << " elements ("
                          << arr->totalBytes() << " bytes)\n"
                          << "Base Address: " << arr->baseAddress() << "\n";
            } else if (choice == 5) {
                std::cout << "Enter fill value: ";
                double val = 0.0;
                if (!(std::cin >> val)) {
                    clearBadInput();
                    throw InvalidDimensionException("Invalid numeric fill value.");
                }
                arr->fill(val);
                std::cout << "Filled all " << arr->totalSize() << " elements with " << val << ".\n";
            } else {
                std::cerr << "Unknown option: " << choice << "\n";
            }
        } catch (const NDArrayException& ex) {
            std::cerr << ex.what() << "\n";
        }
    }

    delete[] idxBuf;
    delete arr;
    return 0;
}
