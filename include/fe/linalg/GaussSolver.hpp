/**
 * @file GaussSolver.hpp
 * @brief Gauss elimination solver class
 * @author Benito Fritzsch
 */

# pragma once

#include "fe/linalg/LinearSolver.hpp"

/// Gaussian elimination with partial pivoting. Simple and dense: fine for learning
/// and small models, not for large ones.
class GaussSolver : public LinearSolver {
public:
    std::vector<double> solve(const Matrix& A, const std::vector<double>& b) const override;
};