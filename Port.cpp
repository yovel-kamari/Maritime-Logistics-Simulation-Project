#include "Port.h"

#include <utility>

// Constructor: uses move semantics to efficiently initialize the port name
Port::Port(std::string  name) : name(std::move(name)) {}

std::string Port::getName() const {
    return name;
}
