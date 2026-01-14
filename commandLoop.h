#pragma once

#include <iostream>
#include "ContainerGraph.h"
#include "TimeGraph.h"
#include "ShippingLog.h"

// Handles user commands and interacts with container and time graphs and the shipping log.
void commandLoop(ContainerGraph& containersGraph, TimeGraph& timesGraph, ShippingLog& log, std::ostream& fileOut);


