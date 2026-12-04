/*
============================================================================
Description:  Flight.cpp implements the Flight class methods, storing flight metadata
              and formatting flight details for itinerary output.
============================================================================
*/
#include "Flight.h"
#include <iostream>

/*
Flight constructor
Description:  Initialises a Flight object with its flight code, destination, and duration.
Parameters:   flightCode  - unique identifier code for the flight
              destination - flight destination (with underscores instead of spaces)
              duration    - flight duration in minutes
*/
Flight::Flight(std::string flightCode, std::string destination, int duration) {
    flightCode_ = flightCode;
    destination_ = destination;
    duration_ = duration;
}

// Getter methods for flight metadata
std::string Flight::getFlightCode() const {
    return flightCode_;
}
std::string Flight::getDestination() const {
    return destination_;
}
int Flight::getDuration() const {
    return duration_;
}

/*
Display flight function
Description:  Formats the destination by replacing underscores with spaces and prints
              the indented flight summary line.
Parameters:   seatClass - passenger's booked seat class (e.g., Economy, Business)
*/
void Flight::displayFlight(std::string seatClass) const {
    std::string formattedDestination = destination_;

    // Replace underscores with spaces for clean display output (e.g., New_York -> New York)
    for (char &c : formattedDestination) {
        if (c == '_') {
            c = ' ';
        }
    }

    // Print flight line indented with 4 spaces to match coursework formatting rules
    std::cout << "\n    " << flightCode_ << " " << formattedDestination << " (" << duration_ << " mins): " << seatClass;
}