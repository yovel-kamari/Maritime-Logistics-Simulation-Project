#include "Edge.h"

// Constructor: initializes destination using move semantics for efficiency
Edge::Edge(std::shared_ptr<Port> dest, int w)
        : destination(std::move(dest)), weight(w) {}
