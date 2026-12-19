/**
 * @file Matrix.hpp
 * @brief Dense, row-major matrix of doubles.
 * @author Benito Fritzsch
 */

#pragma once

#include "../src/utilities/standard_includes.cc"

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
    std::vector<double> multiply(const std::vector<double>& x) const;

private:
    std::size_t rows_;
    std::size_t cols_;
    std::vector<double> data_;
};
