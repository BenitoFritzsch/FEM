#include "fe/linalg/Matrix.hpp"

namespace fe {

Matrix::Matrix(std::size_t rows, std::size_t cols)
    : rows_(rows), cols_(cols), data_(rows * cols, 0.0) {}

Vector Matrix::multiply(const Vector& x) const {
    if (x.size() != cols_) {
        throw std::invalid_argument("Matrix::multiply: size mismatch");
    }
    Vector y(rows_, 0.0);
    for (std::size_t i = 0; i < rows_; ++i) {
        for (std::size_t j = 0; j < cols_; ++j) {
            y[i] += (*this)(i, j) * x[j];
        }
    }
    return y;
}

}  // namespace fe
