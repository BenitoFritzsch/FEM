/**
 * @file Node.cc
 * @brief Implementation of the Node class.
 * @author Benito Fritzsch
 */

#include "fe/mesh/Node.hpp"

/**
 * @brief Constructs a Node object with the given identifier and x-coordinate.
 * @param id Unique identifier of the node.
 * @param x X-coordinate of the node.
 */
Node::Node(int id, double x) noexcept : id_(id), x_(x) {}

/**
 * @brief Returns the unique identifier of the node.
 * @return The unique identifier of the node.
 */
int Node::get_id() const noexcept {
    return id_;
}

/**
 * @brief Returns the x-coordinate of the node.
 * @return The x-coordinate of the node.
 */
double Node::get_x() const noexcept {
    return x_;
}
