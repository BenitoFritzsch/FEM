/**
 * @file LinearSolver.hpp
 * @brief Linear solver interface class
 * @author Benito Fritzsch
 */

#pragma once

#include "../src/utilities/standard_includes.cc"
#include "fe/linalg/Matrix.hpp"

/// Thrown when a linear system has no unique solution
/// (in FE almost always: missing supports).
class SinglarMatrixError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

/// Interface for solvers of A x = b. Lets us swap the algorithm
/// (Gauss, Cholesky, Eigen sparse, ...) without touching the analysis code.
class LinearSolver {
public:
    virtual ~LinearSolver() = default;
    virtual std::vector<double> solve(const Matrix& A, const std::vector<double>& b) const = 0;
};
