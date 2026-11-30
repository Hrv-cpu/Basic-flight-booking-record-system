#include "Booking.h"
#include <string>

Booking::Booking(std::string passengerId, std::string flightCode, std::string date, std::string seatClass) {
    passengerId_ = passengerId;
    flightCode_ = flightCode;
    date_ = date;
    seatClass_ = seatClass;
}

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