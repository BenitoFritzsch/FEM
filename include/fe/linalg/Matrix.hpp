#pragma once

#include "../src/Utilities/standard_includes.cc"

namespace fe {

using Vector = std::vector<double>;

/// Dense, row-major matrix of doubles.
class Matrix {
public:
    Matrix(std::size_t rows, std::size_t cols);

    // Element access is inline: it is called in the innermost loops.
    double& operator()(std::size_t i, std::size_t j) {
        assert(i < rows_ && j < cols_);
        return data_[i * cols_ + j];
    }
    double operator()(std::size_t i, std::size_t j) const {
        assert(i < rows_ && j < cols_);
        return data_[i * cols_ + j];
    }

    std::size_t rows() const noexcept { return rows_; }
    std::size_t cols() const noexcept { return cols_; }

    /// Matrix-vector product y = A * x.
    Vector multiply(const Vector& x) const;

private:
    std::size_t rows_;
    std::size_t cols_;
    std::vector<double> data_;
};

}  // namespace fe
