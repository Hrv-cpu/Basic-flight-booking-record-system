/*
============================================================================
Description:  Main contains the Flight Itinerary Generator and read requests file.
============================================================================
*/
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <vector>
#include "DataReader.h"
#include "Booking.h"
#include "Flight.h"

/* 
Print itinerary Function
Description:  Generates and prints formatted flight itineraries for each passenger
              request. Prints either a full itinerary or a single date's flights
              depending on whether a date was provided alongside a passenger ID in requests.txt.
Parameters:   requests - multimap of passenger ID keys to requested date values (empty string if no date available)
              flights  - vector of Flight objects containing flight code, destination and duration data
              bookings - nested map grouping Booking objects by passenger ID and date
*/
void printItinerary(const std::multimap<std::string, std::string>& requests, const std::vector<Flight>& flights, std::map<std::string, std::map<std::string, std::vector<Booking>>>& bookings) {
    int overallFlights = 0; // Tracks total flights across all dates for a passenger
    int totalFlights = 0;   // Tracks total flights for a passenger on a specific date

    // Iterate through each requested passenger and optional date
    for (const auto& requestPair : requests) {

        std::string reqPassengerId = requestPair.first;
        std::string reqPassengerDate = requestPair.second;

        std::cout << "Passenger ID: " << reqPassengerId;
        overallFlights = 0; // Reset overall flight counter for each passenger

        // Iterate through inner bookings map (date -> vector of bookings) for the requested passenger
        for (const auto &datePair : bookings[reqPassengerId]) {

            std::string date = datePair.first;

            // If a specific date was requested, skip all non-matching dates
            if (reqPassengerDate != "" && reqPassengerDate != date) {continue;}

            std::cout << "\n  Date " << date << ":";

            // Display flight details for each booking made on this date
            for (const auto &booking : datePair.second) {
                for (const auto &flight : flights) {
                    if (flight.getFlightCode() == booking.getFlightCode()) {
                        flight.displayFlight(booking.getSeatClass());
                        break; // Exit inner search once matching flight is displayed
                    }
                }
            }

            totalFlights = datePair.second.size();
            overallFlights += totalFlights;

            std::cout << "\n  Total Flights: " << totalFlights << "\n";
        }

        // Only print overall flights when no specific date is requested
        if (reqPassengerDate == "") {
            std::cout << "\n  Overall Flights: " << overallFlights << "\n";
        }
    }
}

/*
Read requests file function
Description:   Parses through the requests text file and stores each passenger ID
               and optional requested date in a multimap.
Parameters:    requestFile - filename of the requests input file
*/
std::multimap<std::string, std::string> readRequests(std::string requestFile) {
  
    std::multimap<std::string, std::string> requests;
    std::string requestLine;

    // Open requests file and check if the file opened successfully
    std::ifstream in(requestFile);
    if (!in.is_open()) {
        std::cout << "Error opening file: " << requestFile << "\n--Check if file exists--\n";
    }

    // Parse each line for passenger ID and optional [date]
    while (std::getline(in, requestLine)) {
        if (requestLine == "") { // Skip any empty lines
            continue;
        }

        // Reset variables per line so an omitted date never carries over from a previous line
        std::string reqPassengerId = "", reqDate = "";
        std::stringstream ss(requestLine);
        // Note: stringstream is used here (unlike DataReader) because the date field is optional;
        // reading directly from ifstream would mistakenly read the next line's passenger ID as the date.

        ss >> reqPassengerId >> reqDate;
        requests.insert({reqPassengerId, reqDate});
    }
    in.close();

    return requests;
}

// Main function
// Purpose: Loads requests, flights, and bookings data and executes the itinerary generator.
int main() {

    // Read requests, flights, and bookings, then print the formatted itineraries
    std::multimap<std::string, std::string> requests = readRequests("requests.txt");
    std::vector<Flight> flights = readFlights("flights.txt");
    std::map<std::string, std::map<std::string, std::vector<Booking>>> bookings = readBookings("bookings.txt");

    printItinerary(requests, flights, bookings);

    return 0;
}