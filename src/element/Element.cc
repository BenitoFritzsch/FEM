/**
 * @file Element.cc
 * @brief Element definition class
 * @author Benito Fritzsch
 */

#include "fe/element/Element.hpp"

/**
 * @brief Computes the internal nodal forces for the element.
 * @param nodes A vector of Node objects representing the nodes of the element.
 * @param u A Vector representing the nodal displacements.
 * @return A Vector representing the internal nodal forces for the element.
 */
std::vector<double> Element::internalForces(const std::vector<Node>& nodes, const std::vector<double>& u) const {
    const std::vector<int> d = dofs();
    std::vector<double> ue(d.size());
    for (size_t i = 0; i < d.size(); ++i) {
        ue[i] = u.at(static_cast<size_t>(d[i]));
    }
    return stiffness(nodes).multiply(ue);
};