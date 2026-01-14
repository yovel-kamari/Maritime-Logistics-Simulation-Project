#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <memory>
#include "Port.h"
#include "Edge.h"

class ContainerGraph {
public:
    // Adds a container edge from source to destination.
    void addEdge(const std::string& from, const std::string& to, int containers);
    // Prints the graph with container weight
    void print(std::ostream& out) const;

private:
    // Retrieves an existing port or creates it if not found
    std::shared_ptr<Port> getOrCreatePort(const std::string& name);
    // Maps port names to shared Port objects (no duplicates)
    std::unordered_map<std::string, std::shared_ptr<Port>> ports;
    // Adjacency list: for each port name, a list of outgoing edges (destination, container count)
    std::unordered_map<std::string, std::vector<Edge>> outEdges;
    // Maintains the order in which ports were added
    std::vector<std::string> insertionOrder;
};


