#pragma once

#include <string>
#include <vector>
#include <ctime>

// ShippingLog tracks all shipments to compute port balance by time.

// Represents a shipping event from one port to another
struct Event {
    std::string from;
    std::string to;
    std::tm departure;
    std::tm arrival;
    int quantity;
};

class ShippingLog {
    // Stores all shipping events
    std::vector<Event> events;

public:
    void addEvent(const std::string& from, const std::string& to,
                  const std::tm& departure, const std::tm& arrival, int quantity);

    // Computes net container balance at a port until a given time
    int calculateBalance(const std::string& port, const std::tm& time) const;
};

