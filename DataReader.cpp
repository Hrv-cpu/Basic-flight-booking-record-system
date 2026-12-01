#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include "Booking.h"
#include "Flight.h"

std::vector<Flight> readFlights(std::string flightFile) {

    std::vector<Flight> flights;
    std::string line, flightCode, destination;
    int duration = 0;

    std::ifstream in(flightFile);
    if (!in.is_open()) {
        std::cout << "Error opening file: " << flightFile << "\n--Check if file exists--\n";
    }

    while(std::getline(in, line)) {

        if (line == "") {
            continue;
        }
        std::stringstream ss(line);
        
        ss >> flightCode >> destination >> duration;
        flights.emplace_back(flightCode, destination, duration);

    }
    in.close();

    return flights;
}

std::map<std::string, std::map<std::string, std::vector<Booking>>> readBookings(std::string bookingFile) {

    std::map<std::string, std::map<std::string, std::vector<Booking>>> bookings;
    std::string line, passengerId, flightCode, date, seatClass;

    std::ifstream in(bookingFile);
    if (!in.is_open()) {
        std::cout << "Error opening file: " << bookingFile << "\n--Check if file exists--\n";
    }

    while(std::getline(in, line)) {

        if (line == "") {
            continue;
        }
        std::stringstream ss(line);
    
        ss >> passengerId >> flightCode >> date >> seatClass;
        bookings[passengerId][date].emplace_back(passengerId, flightCode, date, seatClass);

    }
    in.close();

    return bookings;
}