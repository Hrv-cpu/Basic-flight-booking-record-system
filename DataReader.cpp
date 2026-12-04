/*
============================================================================
Description:  DataReader.cpp contains functions to read and parse flight and
              booking records from input text files.
============================================================================
*/
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include "DataReader.h"
#include "Booking.h"
#include "Flight.h"

/*
Read flights file function
Description:   Parses through the flights text file and stores each flight record
               as a Flight object inside a vector.
Parameters:    flightFile - filename of the flights input file
*/
std::vector<Flight> readFlights(std::string flightFile) {

    std::vector<Flight> flights; // initialising vector for Flight objects
    std::string flightCode, destination; // initialising variables to store flight code and destination
    int duration = 0; // initialising variable to store flight duration in minutes

    // Open flights file and check if the file opened successfully
    std::ifstream in(flightFile);
    if (!in.is_open()) {
        std::cout << "Error opening file: " << flightFile << "\n--Check if file exists--\n";
    }

    // Read flight code, destination, and duration from each line and add Flight object to vector
    while (in >> flightCode >> destination >> duration) {
        flights.emplace_back(flightCode, destination, duration);
    }
    in.close();

    return flights;
}

/*
Read bookings file function
Description:   Parses through the bookings text file and groups each Booking object
               into a nested map keyed by passenger ID and booking date.
Parameters:    bookingFile - filename of the bookings input file
*/
std::map<std::string, std::map<std::string, std::vector<Booking>>> readBookings(std::string bookingFile) {

    std::map<std::string, std::map<std::string, std::vector<Booking>>> bookings; // initialising nested map for bookings
    std::string passengerId, flightCode, date, seatClass; // initialising variables to store each field in a booking record

    // Open bookings file and check if the file opened successfully
    std::ifstream in(bookingFile);
    if (!in.is_open()) {
        std::cout << "Error opening file: " << bookingFile << "\n--Check if file exists--\n";
    }

    // Read passenger ID, flight code, date, and seat class from each line
    while (in >> passengerId >> flightCode >> date >> seatClass) {
        // add to bookings map where key is current id and value is the inner map, inner key is date and inner value is booking object vector
        bookings[passengerId][date].emplace_back(passengerId, flightCode, date, seatClass);
    }
    in.close();

    return bookings;
}

