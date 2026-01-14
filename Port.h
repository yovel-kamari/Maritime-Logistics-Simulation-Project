#pragma once
#include <string>
#include <vector>
#include <memory>

// Represents a port (node) in the graph
class Port {
public:
    explicit Port(std::string  name);
    std::string getName() const;

private:
    std::string name;
};
