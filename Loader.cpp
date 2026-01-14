#include "Loader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <ctime>
#include <vector>

// Loads a shipping route file and updates the graphs and log
bool Loader::loadFile(const std::string& filename,
                      ContainerGraph& containersGraph,
                      TimeGraph& timesGraph,
                      ShippingLog& log,
                      std::ostream& errStream) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        // File could not be opened
        errStream << "ERROR opening/reading the specified file.\n";
        return false;
    }

    std::string line;
    std::string initialPort; // First port in route
    std::string previousPort; // Last port seen (for time edges)
    std::tm initialDeparture = {}; // First departure time
    std::tm previousDeparture = {}; // Last known departure time
    bool firstLine = true;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string part;
        std::vector<std::string> parts;
        // Split line by commas
        while (std::getline(ss, part, ',')) {
            parts.push_back(part);
        }

        // Validate header line (port, departure time)
        if (firstLine) {
            if (parts.size() != 2) {
                errStream << "Invalid input in file " << filename
                          << " at line " << lineNumber << ".\n";
                return false;
            }

            initialPort = parts[0];
            previousPort = parts[0];

            std::istringstream timeStream(parts[1]);
            timeStream >> std::get_time(&initialDeparture, "%d/%m %H:%M");
            if (timeStream.fail()) {
                // Invalid time format in the initial line
                errStream << "Invalid input in file " << filename
                          << " at line " << lineNumber << ".\n";
                return false;
            }
            initialDeparture.tm_year = 2023 - 1900;
            previousDeparture = initialDeparture;

            firstLine = false;
            continue;
        }

        // Validate line must have 4 fields (dest, arrival, qty, departure)
        if (parts.size() != 4) {
            errStream << "Invalid input in file " << filename
                      << " at line " << lineNumber << ".\n";
            return false;
        }

        std::string destPort = parts[0];

        // Parse arrival time
        std::tm arrival = {};
        std::istringstream arrStream(parts[1]);
        arrStream >> std::get_time(&arrival, "%d/%m %H:%M");
        if (arrStream.fail()) {
            errStream << "Invalid input in file " << filename
                      << " at line " << lineNumber << ".\n";
            return false;
        }
        arrival.tm_year = 2023 - 1900;

        // Parse quantity and check for negative values
        int quantity = std::stoi(parts[2]);
        if (quantity < 0) {
            errStream << "Invalid input in file " << filename
                      << " at line " << lineNumber << ".\n";
            return false;
        }

        // Parse departure time
        std::tm departure = {};
        std::istringstream depStream(parts[3]);
        depStream >> std::get_time(&departure, "%d/%m %H:%M");
        if (depStream.fail()) {
            errStream << "Invalid input in file " << filename
                      << " at line " << lineNumber << ".\n";
            return false;
        }
        departure.tm_year = 2023 - 1900;

        // Calculate travel time in minutes (from previousDeparture to current arrival)
        std::time_t tArr = std::mktime(&arrival);
        std::time_t tDep = std::mktime(&previousDeparture);
        int travelTime = static_cast<int>(std::difftime(tArr, tDep) / 60);

        // Check for invalid (negative) travel time
        if (travelTime < 0) {
            errStream << "Invalid input in file " << filename
                      << " at line " << lineNumber << ".\n";
            return false;
        }

        // Add to the container graph
        containersGraph.addEdge(initialPort, destPort, quantity);

        // Add to the time graph
        timesGraph.addEdge(previousPort, destPort, travelTime);

        // Log the shipment
        log.addEvent(initialPort, destPort, initialDeparture, arrival, quantity);

        // Update for the next line
        previousPort = destPort;
        previousDeparture = departure;
    }

    return true;
}
