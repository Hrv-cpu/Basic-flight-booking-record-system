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
#include "DataReader.cpp"
#include "Booking.h"
#include "Flight.h"

/* 
Print itinerary Function
Description:  Generates and prints formatted flight itineraries for each passenger
              request. Prints either a full itinerary or a single date's flights
              depending on whether a date was provided alongside a passenger ID in requests.txt.
Parameters:   requests - map of passenger ID keys to requested date values (empty string if no date available)
              flights  - vector of Flight objects containing flght code, destination and duration data
              bookings - nested map grouping Booking objects by passenger ID and date
*/
void printItinerary(std::map<std::string, std::string> requests, std::vector<Flight> flights, std::map<std::string, std::map<std::string, std::vector<Booking>>> bookings) {
    int overallFlights = 0; // variable that tracks total flights across all dates for a passenger
    int totalFlights = 0;   // variable that tracks total flights for a passenger on a specific date

    // For loop iterates through each pair in requests map, loaded from requests.txt
    for (auto requestPair : requests) {

        std::string reqPassengerId = requestPair.first;     // Initialising variable for the key in the requests map using .first 
        std::string reqPassengerDate = requestPair.second;  // Initialising variable for the value in the requests map using .second

        // Print passenger ID at the start of the itinerary as required
        std::cout << "\nPassenger ID: " << reqPassengerId;
        overallFlights = 0; // Reset overall flight counter for each passenger

        // bookings loop 1: Iterate through inner bookings map, dates booked by the requested passenger
        for (auto datePair : bookings[reqPassengerId]) {

            std::string date = datePair.first; // Initialising variable for the 

            // If a specific date was requested, skip all non- matching dates
            if (reqPassengerDate != "" && reqPassengerDate != date) continue;

            std::cout << "\n  Date " << date << ":";
            totalFlights = 0; // Reset daily flight counter for each date

            // Loop 2: Iterate through all bookings made on this specific date
            for (auto booking : datePair.second) {
                // Search the flights vector for matching flight metadata (destination & duration)
                for (auto flight : flights) {
                    if (flight.getFlightCode() == booking.getFlightCode()) {
                        flight.displayFlight(booking.getSeatClass());
                        totalFlights += 1;
                        overallFlights += 1;
                        break; // Exit inner search once matching flight is displayed
                    }
                }
            }

            // Print total flights for the current date
            std::cout << "\n  Total Flights: " << totalFlights << "\n";
        }

        // Only output Overall Flights when printing a full itinerary (no date specified)
        if (reqPassengerDate == "") {
            std::cout << "\n  Overall Flights: " << overallFlights;
        }
    }
}

// Function: readRequests
// Purpose:  Parses passenger itinerary requests from a text file.
// Params:   requestFile - path/filename of the requests input file
// Returns:  A map associating each passenger ID with an optional date filter
std::map<std::string, std::string> readRequests(std::string requestFile) {
  
    std::map<std::string, std::string> requests;
    std::string reqPassengerIdInput, reqDateInput, requestLine;

    // Open input file stream and check if the file opened successfully
    std::ifstream in(requestFile);
    if (!in.is_open()) {
        std::cout << "Error opening file: " << requestFile << "\n--Check if file exists--\n";
    }

    // Parse each line for <passenger_id> and optional [date]
    while (std::getline(in, requestLine)) {

        std::stringstream ss(requestLine);

        ss >> reqPassengerIdInput >> reqDateInput;
        requests.insert({reqPassengerIdInput, reqDateInput});
        
    }
    in.close();

    return requests;
}

// Function: main
// Purpose:  Loads input files and executes the itinerary generator.
int main() {

    // Read requests, flights, and bookings, then print the formatted itineraries
    printItinerary(readRequests("requests.txt"), readFlights("flights.txt"), readBookings("bookings.txt"));

    return 0;
}