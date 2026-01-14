#pragma once
#include <memory>
#include "Port.h"

struct Edge {
    std::shared_ptr<Port> destination; // Target port of this edge
    int weight; // Travel time or number of containers

    Edge(std::shared_ptr<Port> dest, int w);
};
