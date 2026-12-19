/**
 * @file Model.hpp
 * @brief Model definition class
 * @author Benito Fritzsch
 */

#pragma once

#include "fe/element/Element.hpp"

class Model {
public:
    static constexpr int kDofsPerNode = 1;

    int addNode(double x);

    void addElement(std::unique_ptr<Element> element);

    void fixDof(int dof, double value = 0.0);

    void addLoad(int dof, double force);

    int numNodes() const noexcept { return static_cast<int>(nodes_.size()); }
    int numDofs() const noexcept { return numNodes() * kDofsPerNode; }

    const std::vector<Node>& nodes() const noexcept { return nodes_; }
    const std::vector<std::unique_ptr<Element>>& elements() const noexcept { return elements_; }
    const std::map<int, double>& prescribedDofs() const noexcept { return prescribed_; }
    const std::vector<double>& loads() const noexcept { return loads_; }
    bool isPrescribed(int dof) const { return prescribed_.count(dof) > 0; }

private:
    void checkDof(int dof) const;

    std::vector<Node> nodes_;
    std::vector<std::unique_ptr<Element>> elements_;
    std::map<int, double> prescribed_;
    std::vector<double> loads_;
};