#include "ContainerGraph.h"
#include <algorithm>
#include <iostream>
#include <string>

// Returns an existing port or creates it if not found
std::shared_ptr<Port> ContainerGraph::getOrCreatePort(const std::string& name) {
    auto it = ports.find(name);
    if (it == ports.end()) {
        std::shared_ptr<Port> port(new Port(name));
        ports[name] = port;
        insertionOrder.push_back(name);
        return port;
    }
    return it->second;
}

// Adds an edge from 'from' to 'to' with a container count.
void ContainerGraph::addEdge(const std::string& from, const std::string& to, int containers) {
    // Ensure both ports exist in the registry
    std::shared_ptr<Port> fromPort = getOrCreatePort(from);
    std::shared_ptr<Port> toPort = getOrCreatePort(to);
    // Adds an edge
    std::vector<Edge>& edges = outEdges[from];
    edges.emplace_back(toPort, containers);
}


// Print ports in insertion order
void ContainerGraph::print(std::ostream& out) const {
    for (const auto & name : insertionOrder) {
        out << name << ": ";

        // Find a list of outgoing edges for this port
        auto edgeIt = outEdges.find(name);
        if (edgeIt != outEdges.end()) {
            std::vector<Edge> edges = edgeIt->second;

            // Print each edge: destination name and container count
            for (size_t i = 0; i < edges.size(); ++i) {
                out << edges[i].destination->getName() << "(" << edges[i].weight << ")";
                if (i + 1 < edges.size()) out << ", ";
            }
        }

        out << "\n";
    }
}
