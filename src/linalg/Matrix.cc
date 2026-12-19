#include "fe/linalg/Matrix.hpp"

/**
 * @brief Constructs a Matrix with the given number of rows and columns, initializing all elements to zero.
 * @param rows The number of rows in the matrix.
 * @param cols The number of columns in the matrix.
 */
Matrix::Matrix(std::size_t rows, std::size_t cols)
    : rows_(rows), cols_(cols), data_(rows * cols, 0.0) {}

/**
 * @brief Computes the matrix-vector product y = A * x.
 * @param x A vector representing the input vector to be multiplied by the matrix.
 * @return A vector representing the result of the matrix-vector multiplication.
 * @throws std::invalid_argument if the size of the input vector x does not match the
 */
std::vector<double> Matrix::multiply(const std::vector<double>& x) const {
    if (x.size() != cols_) {
        throw std::invalid_argument("Matrix::multiply: size mismatch");
    }
    std::vector<double> y(rows_, 0.0);
    for (std::size_t i = 0; i < rows_; ++i) {
        for (std::size_t j = 0; j < cols_; ++j) {
            y[i] += (*this)(i, j) * x[j];
        }
    }
    return y;
}
