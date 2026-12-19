/**
 * @file BarElement.hpp
 * @brief BarElement class definition
 * @author Benito Fritzsch
 */

#pragma once

#include "Element.hpp"

class BarElement : public Element {
public:
    // Constructor
    BarElement(int node1, int node2, double youngsModulus, double area);

    std::vector<int> dofs() const override;

    Matrix stiffness(const std::vector<Node> nodes) const override;

private:
    int node1_;             // Index of the first node of the bar element
    int node2_;             // Index of the second node of the bar element
    double E_;              // Young's modulus of the bar element
    double A_;              // Cross-sectional area of the bar element
}; 