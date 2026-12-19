/**
 * @file Model.cc
 * @brief Model definition class implementation
 * @author Benito Fritzsch
 */

#include "fe/model/Model.hpp"

/**
 * @brief Adds a node to the model.
 * @param x The x-coordinate of the node.
 * @return The index of the newly added node.
 */
int Model::addNode(double x) {
    nodes_.emplace_back(x);
    loads_.resize(static_cast<std::size_t>(numDofs()), 0.0);
    return numNodes() - 1;
}

/**
 * @brief Adds an element to the model.
 * @param element A unique pointer to the element to be added.
 */
void Model::addElement(std::unique_ptr<Element> element) {
    if (!element) {
        throw std::invalid_argument("Element pointer is null.");
    }

    for (int dof : element->dofs()) {
        checkDof(dof);
    }

    elements_.push_back(std::move(element));
}

/**
 * @brief Fixes a degree of freedom (DOF) in the model.
 * @param dof The index of the DOF to be fixed.
 * @param value The value to which the DOF is fixed (default is 0.0).
 */
void Model::fixDof(int dof, double value) {
    checkDof(dof);
    prescribed_[dof] = value;
}

/**
 * @brief Adds a load to a degree of freedom (DOF) in the model.
 * @param dof The index of the DOF to which the load is applied.
 * @param force The magnitude of the load.
 */
void Model::addLoad(int dof, double force) {
    checkDof(dof);
    loads_[static_cast<std::size_t>(dof)] += force;
}

/**
 * @brief Checks if a degree of freedom (DOF) index is valid.
 * @param dof The index of the DOF to be checked.
 * @throws std::out_of_range if the DOF index is invalid.
 */
void Model::checkDof(int dof) const {
    if (dof < 0 || dof >= numDofs()) {
        throw std::out_of_range("DOF index is out of range.");
    }
}