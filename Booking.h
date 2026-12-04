/*
============================================================================
Description:  Booking header declares the Booking class, representing an individual
              passenger flight booking record.
============================================================================
*/
#ifndef BOOKINGCLASS_H
#define BOOKINGCLASS_H

#include <string>

class Booking {
    private:
        std::string passengerId_; // Unique identifier for the passenger
        std::string flightCode_;  // Identifier code for the booked flight
        std::string date_;        // Date of the flight in YYYY-MM-DD format
        std::string seatClass_;   // Passenger's booked seat class (e.g., Economy, Business)

    public:
        // Constructor
        Booking(std::string passengerId, std::string flightCode, std::string date, std::string seatClass);

        // Getter methods for booking details
        std::string getPassengerId() const;
        std::string getFlightCode() const;
        std::string getDate() const;
        std::string getSeatClass() const;
};

#endif