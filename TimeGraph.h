#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <memory>
#include "Port.h"

// A directed graph where each edge stores a list of travel times
// For each (from → to) pair, we maintain all recorded travel durations
class TimeGraph {
public:
    void addEdge(const std::string& from, const std::string& to, int travelTimeMinutes);

    // Returns direct outbound connections from a port with average travel time
    std::vector<std::pair<std::string, int>> directOutbound(const std::string& port) const;

    // Checks if a port exists in the graph
    bool portExists(const std::string& port) const;

    // Prints the graph with average travel times for each edge
    void print(std::ostream& out) const;

    // Returns all port names in insertion order
    const std::vector<std::string>& getPortNames() const;

private:
    // Retrieves an existing port or creates it if missing
    std::shared_ptr<Port> getOrCreatePort(const std::string& name);

    // Registry of all ports by name, Ensures each port is created only once
    std::unordered_map<std::string, std::shared_ptr<Port>> portRegistry;

    // Adjacency list: for each source port name, stores a list of destination ports,
    // where each destination is paired with a list of all recorded travel times.
    // Used to build the actual graph structure.
    std::unordered_map<std::string, std::vector<std::pair<std::shared_ptr<Port>, std::vector<int>>>> edges;

    // Maintains insertion order of ports (for consistent output)
    std::vector<std::string> insertionOrder;
};


