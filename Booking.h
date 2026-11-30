#ifndef BOOKINGCLASS_H
#define BOOKINGCLASS_H
#include <string>

class Booking {
    private:
        std::string passengerId_;
        std::string flightCode_;
        std::string date_;
        std::string seatClass_;

    public:
        Booking(std::string passengerId, std::string flightCode, std::string date, std::string seatClass);

        std::string getPassengerId() const;
        std::string getFlightCode() const;
        std::string getDate() const;
        std::string getSeatClass() const;
};

#endif