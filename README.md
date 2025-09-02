# Flight Route Optimizer

A C++ library for finding optimal flight routes and managing flight bookings.

## Overview

This library provides functionality for modeling flight networks as graphs, finding the cheapest or fastest routes between airports, and managing flight bookings using a priority queue-based system.

### Key Features

- Represent airports as nodes and flights as edges in a graph
- Find optimal routes using Bellman-Ford or Floyd-Warshall algorithms
- Optimize for cost, duration, or a balanced approach
- Manage flight bookings with a priority queue system
- Support for booking confirmation, cancellation, and waitlisting

## Project Structure

```
FlightRouteOptimizer/
│
├── include/
│   ├── Graph.hpp                # Header file for the Graph class
│   ├── FlightBookingSystem.hpp  # Header file for Flight Booking System
│
├── src/
│   ├── Graph.cpp                # Implementations for Graph algorithms
│   ├── FlightBookingSystem.cpp  # Implementations for Flight Booking System
│
├── test/
│   └── Main.cpp                 # A sample main file to test the library
│
├── CMakeLists.txt               # CMake build configuration file
└── README.md                    # This file
```

## Class Descriptions

### Graph

The `Graph` class represents a network of airports and flights. It provides methods for:

- Adding airports and flights
- Finding the optimal path between two airports using the Bellman-Ford algorithm
- Finding all pairs shortest paths using the Floyd-Warshall algorithm
- Optimizing routes based on cost, duration, or a balanced approach

### FlightBookingSystem

The `FlightBookingSystem` class manages flight bookings. It provides methods for:

- Creating and managing bookings
- Confirming and canceling bookings
- Checking flight availability
- Processing bookings using a priority queue

## How to Build

### Prerequisites

- CMake 3.10 or higher
- C++14 compatible compiler

### Build Instructions

```bash
# Create a build directory
mkdir build && cd build

# Configure and build
cmake ..
make

# Run tests
./FlightRouteOptimizerTest
```

## Usage Examples

### Finding the Optimal Route

```cpp
#include "Graph.hpp"
using namespace FlightRouteOptimizer;

// Create a graph
Graph graph;

// Add airports
graph.addAirport({"JFK", "John F. Kennedy International Airport", "New York", "USA"});
graph.addAirport({"LAX", "Los Angeles International Airport", "Los Angeles", "USA"});

// Add flights
graph.addFlight({"AA100", "AA", "JFK", "LAX", 300.0, 360, 150});  // 6h, $300

// Find the cheapest path
Path cheapestPath = graph.findPathBellmanFord("JFK", "LAX", OptimizationCriteria::COST);

// Find the fastest path
Path fastestPath = graph.findPathBellmanFord("JFK", "LAX", OptimizationCriteria::DURATION);
```

### Managing Bookings

```cpp
#include "FlightBookingSystem.hpp"
using namespace FlightRouteOptimizer;

// Create a graph and booking system
Graph graph;
// ... add airports and flights ...
FlightBookingSystem bookingSystem(graph);

// Create a passenger
Passenger passenger("P12345", "John", "Doe", "john.doe@example.com", "555-1234");

// Create a booking
std::string bookingId = bookingSystem.createBooking(passenger, {"AA100"});

// Confirm the booking
bookingSystem.confirmBooking(bookingId);

// Check booking status
BookingStatus status = bookingSystem.getBookingStatus(bookingId);

// Get booking details
const Booking* booking = bookingSystem.getBooking(bookingId);

// Cancel the booking
bookingSystem.cancelBooking(bookingId);
```

## Algorithms

### Bellman-Ford

The Bellman-Ford algorithm is used to find the shortest paths from a single source vertex to all other vertices in a weighted graph. It can handle graphs with negative weight edges and detect negative weight cycles.

Time complexity: O(V * E), where V is the number of vertices and E is the number of edges.

### Floyd-Warshall

The Floyd-Warshall algorithm is used to find the shortest paths between all pairs of vertices in a weighted graph. It can handle graphs with negative weight edges, but not negative weight cycles.

Time complexity: O(V^3), where V is the number of vertices.

## License

This project is licensed under the MIT License - see the LICENSE file for details.