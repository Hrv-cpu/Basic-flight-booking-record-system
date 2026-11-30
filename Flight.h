#ifndef FLIGHT_H
#define FLIGHT_H
#include <string>

class Flight {
    private:
        std::string flightCode_;
        std::string destination_;
        int duration_;

    public:
        Flight(std::string flightCode, std::string destination, int duration);

        void displayFlight(std::string seatClass) const;
        
        std::string getFlightCode() const;
        std::string getDestination() const;
        int getDuration() const;
};

#endif