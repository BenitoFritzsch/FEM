/**
 * @file Element.hpp
 * @brief Element definition class
 * @author Benito Fritzsch
 */

#pragma once

#include "../src/utilities/standard_includes.cc"

class Matrix;
class Node;
class Vector;

class Element {
protected:
    // Constructor
    Element() = default;

public:
    // Destructor
    virtual ~Element() = default;

    // Global degrees of freedom for the element
    virtual std::vector<int> dofs() const = 0;

    // Element stiffness matrix
    virtual Matrix stiffness(const std::vector<Node> nodes) const = 0;

    // Intenal nodal forces for the element
    Vector internalForces(const std::vector<Node>& nodes, const Vector& u) const;

};