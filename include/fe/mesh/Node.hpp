/**
 * @file Node.hpp
 * @brief Node definition class
 * @author Benito Fritzsch
 */

#pragma once

#include "../src/utilities/standard_includes.cc"

class Node {
private:
    int id_;    // unique identifier of the node
    double x_;  // x-coordinate of the node
    
public:
    // Constructor
    explicit Node(int id, double x) noexcept;
    // Getter methods
    int get_id() const noexcept { return id_; }
    double get_x() const noexcept { return x_; }
};