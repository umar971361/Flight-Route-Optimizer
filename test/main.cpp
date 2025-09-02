/**
 * @file Main.cpp
 * @brief Test program for the FlightRouteOptimizer library
*/

#include "../include/Graph.hpp"
#include "../include/FlightBookingSystem.hpp"
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

using namespace FlightRouteOptimizer;


// Helper function to print a path
void printPath(const Path& path) {
    if (path.airportCodes.empty()) {
        std::cout << "No path found!" << std::endl;
        return;
    }
    
    std::cout << "Path: ";
    for (size_t i = 0; i < path.airportCodes.size(); ++i) {
        std::cout << path.airportCodes[i];
        if (i < path.airportCodes.size() - 1) {
            std::cout << " --(" << path.flightNumbers[i] << ")--> ";
        }
    }
    std::cout << std::endl;
    
    std::cout << "Total cost: $" << std::fixed << std::setprecision(2) << path.totalCost << std::endl;
    
    int hours = path.totalDuration / 60;
    int minutes = path.totalDuration % 60;
    std::cout << "Total duration: " << hours << "h " << minutes << "m" << std::endl;
}

void printBooking(const Booking* booking) {
    if (!booking) {
        std::cout << "Booking not found!" << std::endl;
        return;
    }
    
    std::cout << "Booking ID: " << booking->bookingId << std::endl;
    std::cout << "Passenger: " << booking->passenger.firstName << " " 
              << booking->passenger.lastName << " (" << booking->passenger.id << ")" << std::endl;
    
    std::cout << "Flights: ";
    for (size_t i = 0; i < booking->flightNumbers.size(); ++i) {
        std::cout << booking->flightNumbers[i];
        if (i < booking->flightNumbers.size() - 1) {
            std::cout << ", ";
        }
    }
    std::cout << std::endl;
    
    std::cout << "Total cost: $" << std::fixed << std::setprecision(2) << booking->totalCost << std::endl;
    std::cout << "Status: " << (booking->confirmed ? "Confirmed" : "Pending") << std::endl;
    std::cout << std::endl;
}


int main() {
    // Create a graph
    Graph graph;
    
    // Add airports
    graph.addAirport({"JFK", "John F. Kennedy International Airport", "New York", "USA"});
    graph.addAirport({"LAX", "Los Angeles International Airport", "Los Angeles", "USA"});
    graph.addAirport({"ORD", "O'Hare International Airport", "Chicago", "USA"});
    graph.addAirport({"MIA", "Miami International Airport", "Miami", "USA"});
    graph.addAirport({"DFW", "Dallas/Fort Worth International Airport", "Dallas", "USA"});
    graph.addAirport({"SFO", "San Francisco International Airport", "San Francisco", "USA"});
    
    // Add flights
    graph.addFlight({"AA100", "AA", "JFK", "LAX", 300.0, 360, 150});  // 6h, $300
    graph.addFlight({"AA101", "AA", "LAX", "JFK", 320.0, 330, 150});  // 5.5h, $320
    graph.addFlight({"DL200", "DL", "JFK", "ORD", 150.0, 120, 120});  // 2h, $150
    graph.addFlight({"DL201", "DL", "ORD", "LAX", 200.0, 240, 120});  // 4h, $200
    graph.addFlight({"UA300", "UA", "LAX", "MIA", 350.0, 300, 180});  // 5h, $350
    graph.addFlight({"UA301", "UA", "MIA", "JFK", 200.0, 180, 180});  // 3h, $200
    graph.addFlight({"AA102", "AA", "ORD", "MIA", 220.0, 180, 150});  // 3h, $220
    graph.addFlight({"AA103", "AA", "MIA", "ORD", 240.0, 180, 150});  // 3h, $240
    graph.addFlight({"DL202", "DL", "SFO", "ORD", 260.0, 240, 120});  // 4h, $260
    graph.addFlight({"DL203", "DL", "ORD", "SFO", 280.0, 240, 120});  // 4h, $280
    graph.addFlight({"UA302", "UA", "DFW", "SFO", 230.0, 210, 180});  // 3.5h, $230
    graph.addFlight({"UA303", "UA", "SFO", "DFW", 250.0, 210, 180});  // 3.5h, $250
    graph.addFlight({"AA104", "AA", "DFW", "JFK", 270.0, 180, 150});  // 3h, $270
    graph.addFlight({"AA105", "AA", "JFK", "DFW", 290.0, 180, 150});  // 3h, $290
    
    std::cout << "================== Flight Route Optimizer Test ==================" << std::endl;
    
    // Test Bellman-Ford algorithm for finding the cheapest path
    std::cout << "Finding the cheapest path from JFK to LAX using Bellman-Ford..." << std::endl;
    Path cheapestPath = graph.findPathBellmanFord("JFK", "LAX", OptimizationCriteria::COST);
    printPath(cheapestPath);
    std::cout << std::endl;
    
    // Test Bellman-Ford algorithm for finding the fastest path
    std::cout << "Finding the fastest path from JFK to LAX using Bellman-Ford..." << std::endl;
    Path fastestPath = graph.findPathBellmanFord("JFK", "LAX", OptimizationCriteria::DURATION);
    printPath(fastestPath);
    std::cout << std::endl;
    
    // Create a booking system
    FlightBookingSystem bookingSystem(graph);
    
    // Create a passenger
    Passenger passenger1("P12345", "John", "Doe", "john.doe@example.com", "555-1234");
    
    // Create a booking for the cheapest path
    std::cout << "Creating a booking for the cheapest path..." << std::endl;
    std::string bookingId1 = bookingSystem.createBookingFromPath(passenger1, cheapestPath);
    
    if (!bookingId1.empty()) {
        std::cout << "Booking created with ID: " << bookingId1 << std::endl;
        
        // Confirm the booking
        if (bookingSystem.confirmBooking(bookingId1)) {
            std::cout << "Booking confirmed!" << std::endl;
        } else {
            std::cout << "Failed to confirm booking!" << std::endl;
        }
        
        // Get booking details
        const Booking* booking1 = bookingSystem.getBooking(bookingId1);
        printBooking(booking1);
    } else {
        std::cout << "Failed to create booking!" << std::endl;
    }
    
    // Create another passenger
    Passenger passenger2("P67890", "Jane", "Smith", "jane.smith@example.com", "555-5678");
    
    // Create a booking for direct flight
    std::cout << "Creating a booking for a direct flight (JFK to LAX)..." << std::endl;
    std::string bookingId2 = bookingSystem.createBooking(passenger2, {"AA100"});
    
    if (!bookingId2.empty()) {
        std::cout << "Booking created with ID: " << bookingId2 << std::endl;
        
        // Check booking status
        BookingStatus status = bookingSystem.getBookingStatus(bookingId2);
        std::cout << "Booking status: ";
        switch (status) {
            case BookingStatus::PENDING:
                std::cout << "PENDING";
                break;
            case BookingStatus::CONFIRMED:
                std::cout << "CONFIRMED";
                break;
            case BookingStatus::CANCELLED:
                std::cout << "CANCELLED";
                break;
            case BookingStatus::WAITLISTED:
                std::cout << "WAITLISTED";
                break;
        }
        std::cout << std::endl;
        
        // Process the booking through the priority queue
        if (bookingSystem.processNextBooking()) {
            std::cout << "Booking processed from queue!" << std::endl;
        } else {
            std::cout << "Failed to process booking from queue!" << std::endl;
        }
        
        // Get updated booking details
        const Booking* booking2 = bookingSystem.getBooking(bookingId2);
        printBooking(booking2);
    } else {
        std::cout << "Failed to create booking!" << std::endl;
    }
    
    // Test the Floyd-Warshall algorithm for finding all pairs shortest paths
    std::cout << "Finding all pairs shortest paths using Floyd-Warshall..." << std::endl;
    auto allPaths = graph.findAllPathsFloydWarshall(OptimizationCriteria::COST);
    
    // Print some specific paths
    std::cout << "Path from ORD to SFO:" << std::endl;
    if (allPaths.find("ORD") != allPaths.end() && allPaths["ORD"].find("SFO") != allPaths["ORD"].end()) {
        printPath(allPaths["ORD"]["SFO"]);
    } else {
        std::cout << "No path found!" << std::endl;
    }
    std::cout << std::endl;
    
    std::cout << "Path from MIA to DFW:" << std::endl;
    if (allPaths.find("MIA") != allPaths.end() && allPaths["MIA"].find("DFW") != allPaths["MIA"].end()) {
        printPath(allPaths["MIA"]["DFW"]);
    } else {
        std::cout << "No path found!" << std::endl;
    }
    std::cout << std::endl;
    
    // Cancel a booking
    std::cout << "Cancelling booking " << bookingId1 << "..." << std::endl;
    if (bookingSystem.cancelBooking(bookingId1)) {
        std::cout << "Booking cancelled!" << std::endl;
    } else {
        std::cout << "Failed to cancel booking!" << std::endl;
    }
    
    // Check if the booking was cancelled
    if (!bookingSystem.getBooking(bookingId1)) {
        std::cout << "Booking no longer exists in the system." << std::endl;
    }
    
    // Print the number of pending bookings
    std::cout << "Number of pending bookings: " << bookingSystem.getPendingBookingsCount() << std::endl;
    
    return 0;
}
