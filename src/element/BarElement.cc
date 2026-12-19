/**
 * @file BarElement.hpp
 * @brief BarElement class definition
 * @author Benito Fritzsch
 */

#include "fe/element/BarElement.hpp"

/**
 * @brief Constructs a BarElement with the given node indices, Young's modulus, and cross-sectional area.
 * @param node1 Index of the first node of the bar element.
 * @param node2 Index of the second node of the bar element.
 * @param youngsModulus Young's modulus of the bar element.
 * @param area Cross-sectional area of the bar element.
 */
BarElement::BarElement(int node1, int node2, double youngsModulus, double area)
    : node1_(node1), node2_(node2), E_(youngsModulus), A_(area) {
        if (node1 == node2) throw std::invalid_argument("BarElement cannot have the same node for both ends.");
        if (E_ <= 0. || A_ <= 0.) throw std::invalid_argument("Young's modulus and cross-sectional area must be positive.");
    }

/**
 * @brief Returns the global degrees of freedom for the bar element.
 * @return A vector of integers representing the global degrees of freedom for the bar element.
 */
std::vector<int> BarElement::dofs() const {
    return {node1_, node2_};
}

/**
 * @brief Computes the stiffness matrix for the bar element.
 * @param nodes A vector of Node objects representing the nodes of the element.
 * @return A Matrix representing the stiffness matrix for the bar element.
 */
Matrix BarElement::stiffness(const std::vector<Node> nodes) const {
    const double L = std::abs(nodes.at(static_cast<size_t>(node2_)).get_x() - nodes.at(static_cast<size_t>(node1_)).get_x());
    if (L <= 0.) throw std::runtime_error("BarElement has zero or negative length.");

    const double k = E_ * A_ / L;
    Matrix K(2, 2);
    K(0, 0) = k; K(0, 1) = -k;
    K(1, 0) = -k; K(1, 1) = k;
    return K;
}
