#include "TimeGraph.h"
#include <iostream>
#include <algorithm>
#include <numeric>

// Returns an existing port or creates it if missing
std::shared_ptr<Port> TimeGraph::getOrCreatePort(const std::string& name) {
    auto it = portRegistry.find(name);
    if (it == portRegistry.end()) {
        std::shared_ptr<Port> port(new Port(name));
        portRegistry[name] = port;
        insertionOrder.push_back(name);
        return port;
    }
    return it->second;
}
// Adds a travel time from 'from' to 'to'; appends to existing edge if found
void TimeGraph::addEdge(const std::string& from, const std::string& to, int travelTimeMinutes) {
    // Ensure both ports exist in the registry
    std::shared_ptr<Port> fromPort = getOrCreatePort(from);
    std::shared_ptr<Port> toPort = getOrCreatePort(to);

    std::vector<std::pair<std::shared_ptr<Port>, std::vector<int> > >& outgoingEdges = edges[from];
    // If an edge to 'toPort' exists, add the new travel time to its list of times and exit
    for (auto & edge : outgoingEdges) {
        if (edge.first == toPort) {
            edge.second.push_back(travelTimeMinutes);
            return;
        }
    }
    // Create a new edge to 'toPort' with the first travel time
    std::vector<int> times;
    times.push_back(travelTimeMinutes);
    outgoingEdges.emplace_back(toPort, times);
}
// Returns all direct destinations from a given port with average travel times
std::vector<std::pair<std::string, int> > TimeGraph::directOutbound(const std::string& port) const {
    std::vector<std::pair<std::string, int> > result;
    auto edgeListIt = edges.find(port);
    if (edgeListIt != edges.end()) {
        const std::vector<std::pair<std::shared_ptr<Port>, std::vector<int> > >& outgoingEdges = edgeListIt->second;
        for (const auto & edge : outgoingEdges) {
            const std::vector<int>& times = edge.second;
            if (!times.empty()) {
                // Compute the average of all recorded times for this edge
                int sum = std::accumulate(times.begin(), times.end(), 0);
                int avg = sum / static_cast<int>(times.size());
                result.emplace_back(edge.first->getName(), avg);
            }
        }
    }
    return result;
}

bool TimeGraph::portExists(const std::string& port) const {
    return portRegistry.find(port) != portRegistry.end();
}

// Prints the graph: each port followed by its destinations and average times
void TimeGraph::print(std::ostream& out) const {
    // Print ports in insertion order
    for (const auto & from : insertionOrder) {
        out << from << ": ";

        // Get a list of outgoing edges from 'from'
        auto outgoingIt = edges.find(from);
        if (outgoingIt != edges.end()) {
            // Each edge: destination port and list of travel times
            std::vector<std::pair<std::shared_ptr<Port>, std::vector<int> > > outgoingEdges = outgoingIt->second;

            for (size_t i = 0; i < outgoingEdges.size(); ++i) {
                const std::string& name = outgoingEdges[i].first->getName();
                const std::vector<int>& times = outgoingEdges[i].second;
                // Compute average travel time for this edge
                int avg = std::accumulate(times.begin(), times.end(), 0) / static_cast<int>(times.size());
                out << name << "(" << avg << ")";
                if (i + 1 < outgoingEdges.size()) out << ", ";
            }
        }

        out << "\n";
    }
}
// Returns port names in insertion order
const std::vector<std::string>& TimeGraph::getPortNames() const {
    return insertionOrder;
}

