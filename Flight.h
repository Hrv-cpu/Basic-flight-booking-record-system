/*
============================================================================
Description:  Flight header declares the Flight class, storing flight data
              and declaring methods to access and display flight details.
============================================================================
*/
#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>

class Flight {
    private:
        std::string flightCode_;  // Unique identifier code for the flight
        std::string destination_; // Flight destination (with underscores instead of spaces)
        int duration_;            // Flight duration in minutes

    public:
        // Constructor
        Flight(std::string flightCode, std::string destination, int duration);

        // Formats and prints flight details for a booked seat class
        void displayFlight(std::string seatClass) const;
        
        // Getter methods for flight metadata
        std::string getFlightCode() const;
        std::string getDestination() const;
        int getDuration() const;
};

#endif