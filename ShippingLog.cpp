#include "ShippingLog.h"
#include <ctime>

// Anonymous namespace limits visibility of helper functions to this file only
namespace {
    // Converts a time (tm) into seconds since 1970
    std::time_t safeMktime(std::tm tm) {
        tm.tm_sec = 0;       // Always set seconds to 0
        tm.tm_isdst = -1;    // Let the system decide if daylight saving is used
        return std::mktime(&tm); // Convert tm to time_t
    }
}


// Adds a new shipping event to the internal log
void ShippingLog::addEvent(const std::string &from, const std::string &to,
                           const std::tm &departure, const std::tm &arrival, int quantity) {
    events.push_back({from, to, departure, arrival, quantity});
}

// Computes container balance at 'port' up to time 'until'
int ShippingLog::calculateBalance(const std::string &port, const std::tm &time) const {
    std::time_t t = safeMktime(time);
    int balance = 0;

    for (const auto &e: events) {
        std::time_t departureTime = safeMktime(e.departure);
        std::time_t arrivalTime = safeMktime(e.arrival);

        if (e.to == port && arrivalTime <= t) {
            balance += e.quantity;
        }
        if (e.from == port && departureTime <= t) {
            balance -= e.quantity;
        }
    }

    return balance;
}
