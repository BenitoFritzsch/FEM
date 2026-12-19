/**
 * @file Element.hpp
 * @brief Element definition class
 * @author Benito Fritzsch
 */

#pragma once

#include "../src/utilities/standard_includes.cc"
#include "fe/mesh/Node.hpp"
#include "fe/linalg/Matrix.hpp"

class Element {
protected:
    // Constructor
    Element() = default;

public:
    // Destructor
    virtual ~Element() = default;

    // Forbid copying and assignment
    Element(const Element&) = delete;
    Element& operator=(const Element&) = delete;

    // Global degrees of freedom for the element
    virtual std::vector<int> dofs() const = 0;

    // Element stiffness matrix
    virtual Matrix stiffness(const std::vector<Node> nodes) const = 0;

    // Intenal nodal forces for the element
    std::vector<double> internalForces(const std::vector<Node>& nodes, const std::vector<double>& u) const;


};