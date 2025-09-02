/**
 * @file FlightBookingSystem.cpp
 * @brief Implementation of the FlightBookingSystem class
*/

#include "../include/FlightBookingSystem.hpp"
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>

namespace FlightRouteOptimizer
{
    FlightBookingSystem::FlightBookingSystem(Graph& graph):graph(graph), bookingIdCounter(1){}
    
    FlightBookingSystem::~FlightBookingSystem(){}

    std::string FlightBookingSystem::generateBookingId() {
        
        std::time_t now = std::time(nullptr);
        std::tm* timeInfo = std::localtime(&now);

        std::stringstream ss;
        ss << "BOOK-"
        << (timeInfo->tm_year + 1900)
        << std::setfill('0') << std::setw(2) << (timeInfo->tm_mon + 1)
        << std::setfill('0') << std::setw(2) << timeInfo->tm_mday
        << "-"
        << std::setfill('0') << std::setw(4) << bookingIdCounter++;
        
        return ss.str();
    }

    bool FlightBookingSystem::checkAvailabilityForAllFlights(
        const std::vector<std::string>& flightNumbers, int numSeats) const {
        
        for (const auto& flightNumber : flightNumbers) {
            if (!checkAvailability(flightNumber, numSeats)) {
                return false;
            }
        }
        
        return true;
    }

    bool FlightBookingSystem::updateAvailableSeatsForAllFlights(
        const std::vector<std::string>& flightNumbers, int seats) {
        
        // First check if all flights can be updated
        if (seats < 0) {  // Only check for bookings (removing seats)
            for (const auto& flightNumber : flightNumbers) {
                const Flight* flight = graph.getFlight(flightNumber);
                if (!flight || flight->availableSeats < -seats) {
                    return false;  // Not enough seats available
                }
            }
        }
        
        // Update all flights
        for (const auto& flightNumber : flightNumbers) {
            if (!graph.updateAvailableSeats(flightNumber, seats)) {
                return false;
            }
        }
        
        return true;
    }

    std::string FlightBookingSystem::createBooking(
        const Passenger& passenger,
        const std::vector<std::string>& flightNumbers,
        int priority) {
        
        // Check if flights exist and have available seats
        if (!checkAvailabilityForAllFlights(flightNumbers)) {
            return "";  // Not enough seats available
        }
        
        // Calculate total cost
        double totalCost = 0.0;
        for (const auto& flightNumber : flightNumbers) {
            const Flight* flight = graph.getFlight(flightNumber);
            if (flight) {
                totalCost += flight->cost;
            }
        }
        
        // Generate booking ID
        std::string bookingId = generateBookingId();
        
        // Create booking
        Booking booking(bookingId, passenger, flightNumbers, std::time(nullptr), totalCost, priority);
        
        // Add booking to the maps
        bookings[bookingId] = booking;
        passengerBookings[passenger.id].push_back(bookingId);
        
        // Add booking to the priority queue
        pendingBookings.push(booking);
        
        return bookingId;
    }

    
    std::string FlightBookingSystem::createBookingFromPath(
        const Passenger& passenger,
        const Path& path,
        int priority) {
        
        return createBooking(passenger, path.flightNumbers, priority);
    }
    

    bool FlightBookingSystem::confirmBooking(const std::string& bookingId) {
        auto it = bookings.find(bookingId);
        if (it == bookings.end() || it->second.confirmed) {
            return false;  // Booking not found or already confirmed
        }
        
        // Update available seats
        if (!updateAvailableSeatsForAllFlights(it->second.flightNumbers, -1)) {
            return false;  // Failed to update available seats
        }
        
        // Mark booking as confirmed
        it->second.confirmed = true;
        
        return true;
    }

    bool FlightBookingSystem::cancelBooking(const std::string& bookingId) {
        auto it = bookings.find(bookingId);
        if (it == bookings.end()) {
            return false;  // Booking not found
        }
        
        // If booking was confirmed, free up seats
        if (it->second.confirmed) {
            updateAvailableSeatsForAllFlights(it->second.flightNumbers, 1);
        }
        
        // Remove booking from passenger's bookings
        auto passengerIt = passengerBookings.find(it->second.passenger.id);
        if (passengerIt != passengerBookings.end()) {
            auto& bookingIds = passengerIt->second;
            bookingIds.erase(std::remove(bookingIds.begin(), bookingIds.end(), bookingId), bookingIds.end());
        }
        
        // Remove booking
        bookings.erase(it);
        
        // Note: We can't easily remove from the priority queue, so we'll just ignore it
        // and filter it out when processing the queue
        
        return true;
    }

    BookingStatus FlightBookingSystem::getBookingStatus(const std::string& bookingId) const {
        auto it = bookings.find(bookingId);
        if (it == bookings.end()) {
            // Booking not found, consider it cancelled
            return BookingStatus::CANCELLED;
        }
        
        if (it->second.confirmed) {
            return BookingStatus::CONFIRMED;
        }
        
        // Check if all flights have enough seats
        if (checkAvailabilityForAllFlights(it->second.flightNumbers)) {
            return BookingStatus::PENDING;
        } else {
            return BookingStatus::WAITLISTED;
        }
    }
    
    const Booking* FlightBookingSystem::getBooking(const std::string& bookingId) const {
        auto it = bookings.find(bookingId);
        if (it == bookings.end()) {
            return nullptr;  // Booking not found
        }
        
        return &(it->second);
    }
    
    std::vector<std::string> FlightBookingSystem::getPassengerBookings(const std::string& passengerId) const {
        auto it = passengerBookings.find(passengerId);
        if (it == passengerBookings.end()) {
            return {};  // No bookings found
        }
        
        return it->second;
    }
    
    bool FlightBookingSystem::processNextBooking() {
        // Skip already confirmed or cancelled bookings
        while (!pendingBookings.empty()) {
            Booking booking = pendingBookings.top();
            pendingBookings.pop();
            
            auto it = bookings.find(booking.bookingId);
            if (it == bookings.end() || it->second.confirmed) {
                // Booking was removed or already confirmed, skip it
                continue;
            }
            
            // Try to confirm the booking
            if (confirmBooking(booking.bookingId)) {
                return true;  // Successfully processed a booking
            }
        }
        
        return false;  // No more pending bookings to process
    }
    
    size_t FlightBookingSystem::getPendingBookingsCount() const {
        return pendingBookings.size();
    }
    
    bool FlightBookingSystem::checkAvailability(const std::string& flightNumber, int numSeats) const {
        const Flight* flight = graph.getFlight(flightNumber);
        if (!flight) {
            return false;  // Flight not found
        }
        
        return flight->availableSeats >= numSeats;
    }


} // namespace FlightRouteOptimizer
