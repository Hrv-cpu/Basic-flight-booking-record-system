#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <vector>
#include "DataReader.cpp"
#include "Booking.h"
#include "Flight.h"

void printItinerary(std::map<std::string, std::string> requests, std::vector<Flight> flights, std::map<std::string, std::map<std::string, std::vector<Booking>>> bookings) {
    int overallFlights = 0;
    int totalFlights = 0;

    for (auto requestPair : requests) {

        std::string reqPassengerId = requestPair.first;
        std::string reqPassengerDate = requestPair.second;

        std::cout << "\nPassenger ID: " << reqPassengerId;
        overallFlights = 0;

        for (auto datePair : bookings[reqPassengerId]) {

            std::string date = datePair.first;

            if (reqPassengerDate != "" && reqPassengerDate != date) continue;

            std::cout << "\n  Date " << date << ":";
            totalFlights = 0;

            // Loop 2: Inner vector (bookings on this date)
            for (auto booking : datePair.second) {
                for (auto flight : flights) {
                    if (flight.getFlightCode() == booking.getFlightCode()) {
                        flight.displayFlight(booking.getSeatClass());
                        totalFlights += 1;
                        overallFlights += 1;
                        break;
                    }
                }
            }

            std::cout << "\n  Total Flights: " << totalFlights << "\n";
        }

        if (reqPassengerDate == "") {
            std::cout << "\n  Overall Flights: " << overallFlights;
        }
    }
}

std::map<std::string, std::string> readRequests(std::string requestFile) {
  
    std::map<std::string, std::string> requests;
    std::string reqPassengerIdInput, reqDateInput, requestLine;

    std::ifstream in(requestFile);
    if (!in.is_open()) {
        std::cout << "Error opening file: " << requestFile << "\n--Check if file exists--\n";
    }

    while (std::getline(in, requestLine)) {

        std::stringstream ss(requestLine);

        ss >> reqPassengerIdInput >> reqDateInput;
        requests.insert({reqPassengerIdInput, reqDateInput});
        
    }
    in.close();

    return requests;
}

int main() {

    printItinerary(readRequests("requests.txt"), readFlights("flights.txt"), readBookings("bookings.txt"));

    return 0;
}