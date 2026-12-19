/**
 * @file GaussSolver.cc
 * @brief Implementation of the Gauss elimination solver for linear systems.
 * @author Benito Fritzsch
 */

#include "fe/linalg/GaussSolver.hpp"

/**
 * @brief Solves the linear system A x = b using Gaussian elimination.
 * @param A The coefficient matrix of the linear system.
 * @param b The right-hand side vector of the linear system.
 * @return A vector representing the solution x of the linear system.
 */
std::vector<double> GaussSolver::solve(const Matrix& A, const std::vector<double>& b) const {
    const std::size_t n = A.rows();
    if (A.cols() != n || b.size() != n) {
        throw std::invalid_argument("Matrix A must be square and vector b must have the same size as A.");
    }

    Matrix A_copy = A;
    std::vector<double> b_copy = b;

    double scale = 0.0;
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < n; ++j)
            scale = std::max(scale, std::abs(A_copy(i, j)));
    
    const double tol = 1e-12 * scale;

    for (std::size_t k = 0; k < n; ++k) {
        std::size_t p = k;
        for (std::size_t i = k + 1; i < n; ++i) {
            if (std::abs(A_copy(i, k)) > std::abs(A_copy(p, k))) {
                p = i;
            }
        }
        if (std::abs(A_copy(p, k)) < tol) {
            throw std::runtime_error("Matrix is singular or nearly singular.");
        }
        if (p != k) {
            for (std::size_t j = k; j < n; ++j) {
                std::swap(A_copy(k, j), A_copy(p, j));
            }
            std::swap(b_copy[k], b_copy[p]);
        }
        for (std::size_t i = k + 1; i < n; ++i) {
            const double factor = A_copy(i, k) / A_copy(k, k);
            for (std::size_t j = k; j < n; ++j) {
                A_copy(i, j) -= factor * A_copy(k, j);
            }
            b_copy[i] -= factor * b_copy[k];
        }
    }

    std::vector<double> x(n);
    for (std::size_t i = n; i-- > 0;) {
        double sum = b_copy[i];
        for (std::size_t j = i + 1; j < n; ++j) {
            sum -= A_copy(i, j) * x[j];
        }
        x[i] = sum / A_copy(i, i);
    }
    return x;
}