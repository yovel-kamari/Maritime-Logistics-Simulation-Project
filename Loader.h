#pragma once

#include <string>
#include <iostream>
#include "ContainerGraph.h"
#include "TimeGraph.h"
#include "ShippingLog.h"

// Loads shipping data from a file and updates all graph/log structures.
// Returns false if a file is invalid or cannot be opened.
class Loader {
public:
    static bool loadFile(const std::string& filename,
                         ContainerGraph& containersGraph,
                         TimeGraph& timesGraph,
                         ShippingLog& log,
                         std::ostream& errStream);
};


