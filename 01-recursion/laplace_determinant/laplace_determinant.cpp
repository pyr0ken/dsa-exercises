#include <iostream>
#include <stdexcept>
#include <vector>

using Matrix = std::vector<std::vector<double>>;

/**
 * @brief Constructs the (n - 1) x (n - 1) minor matrix by removing
 *        row `skipRow` and column `skipCol`.
 */
Matrix buildMinor(const Matrix& matrix, std::size_t skipRow, std::size_t skipCol) {
    const std::size_t n = matrix.size();
    Matrix minor;
    minor.reserve(n - 1);

    for (std::size_t r = 0; r < n; ++r) {
        if (r == skipRow) {
            continue;
        }
        std::vector<double> row;
        row.reserve(n - 1);
        for (std::size_t c = 0; c < n; ++c) {
            if (c == skipCol) {
                continue;
            }
            row.push_back(matrix[r][c]);
        }
        minor.push_back(std::move(row));
    }
    return minor;
}

/**
 * @brief Computes the determinant of an n x n matrix using recursive
 *        Laplace (cofactor) expansion along the first row.
 *
 * Time Complexity:  O(n!)
 * Space Complexity: O(n^3) due to minor submatrices on the recursion stack.
 */
double determinantLaplace(const Matrix& matrix) {
    const std::size_t n = matrix.size();
    if (n == 0) {
        throw std::invalid_argument("Matrix must be non-empty.");
    }
    if (n == 1) {
        return matrix[0][0];
    }

    double det = 0.0;
    for (std::size_t col = 0; col < n; ++col) {
        if (matrix[0][col] == 0.0) {
            continue;
        }
        const double sign = (col % 2 == 0) ? 1.0 : -1.0;
        const Matrix minor = buildMinor(matrix, 0, col);
        det += sign * matrix[0][col] * determinantLaplace(minor);
    }
    return det;
}

int main() {
    std::size_t n = 0;
    std::cout << "Enter matrix size (n): ";
    if (!(std::cin >> n) || n == 0) {
        std::cerr << "Invalid matrix size. Expected a positive integer.\n";
        return 1;
    }

    Matrix matrix(n, std::vector<double>(n));
    std::cout << "Enter the " << n << "x" << n << " matrix elements:\n";
    for (std::size_t r = 0; r < n; ++r) {
        for (std::size_t c = 0; c < n; ++c) {
            if (!(std::cin >> matrix[r][c])) {
                std::cerr << "Invalid matrix element.\n";
                return 1;
            }
        }
    }

    std::cout << "Determinant: " << determinantLaplace(matrix) << '\n';
    return 0;
}
