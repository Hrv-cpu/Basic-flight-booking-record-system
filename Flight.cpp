#include "Flight.h"
#include <iostream>

Flight::Flight(std::string flightCode, std::string destination, int duration) {
    flightCode_ = flightCode;
    destination_ = destination;
    duration_ = duration;
}

std::string Flight::getFlightCode() const {
    return flightCode_;
}
std::string Flight::getDestination() const {
    return destination_;
}
int Flight::getDuration() const {
    return duration_;
}

void Flight::displayFlight(std::string seatClass) const {
    std::cout << "\n    " << flightCode_ << " " << destination_ << " (" << duration_ << " mins): " << seatClass;
}