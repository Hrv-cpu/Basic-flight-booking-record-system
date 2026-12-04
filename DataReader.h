/*
============================================================================
Description:  DataReader header declares the file parsing functions used to load
              flight and booking records from input text files.
============================================================================
*/
#ifndef DATAREADER_H
#define DATAREADER_H

#include <string>
#include <vector>
#include <map>
#include "Flight.h"
#include "Booking.h"

// Reads flight records from flightFile and returns a vector of Flight objects
std::vector<Flight> readFlights(std::string flightFile);

// Reads booking records from bookingFile and returns a nested map grouped by passenger ID and date
std::map<std::string, std::map<std::string, std::vector<Booking>>> readBookings(std::string bookingFile);

#endif