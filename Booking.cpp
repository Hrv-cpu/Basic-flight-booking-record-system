/*
============================================================================
Description:  Booking.cpp implements the Booking class methods, storing passenger
              flight booking details.
============================================================================
*/
#include "Booking.h"
#include <string>

/*
Booking constructor
Description:  Initialises a Booking object with the passenger ID, flight code, date, and seat class.
Parameters:   passengerId - unique identifier for the passenger
              flightCode  - identifier code for the booked flight
              date        - date of the flight in YYYY-MM-DD format
              seatClass   - passenger's booked seat class (e.g., Economy, Business)
*/
Booking::Booking(std::string passengerId, std::string flightCode, std::string date, std::string seatClass) {
    passengerId_ = passengerId;
    flightCode_ = flightCode;
    date_ = date;
    seatClass_ = seatClass;
}

// Getter methods for booking details
std::string Booking::getPassengerId() const {
    return passengerId_;
}
std::string Booking::getFlightCode() const {
    return flightCode_;
}
std::string Booking::getDate() const {
    return date_;
}
std::string Booking::getSeatClass() const {
    return seatClass_;
}