/**
 * @file Graph.hpp
 * @brief Graph data structure for representing airports and flights
*/

#ifndef GRAPH_HPP
#define GRAPH_HPP

#include<string>
#include<vector>
#include<unordered_map>
#include<limits>
#include<memory>

namespace FlightRouteOptimizer
{
    //forward declaration
    struct Airport;
    struct Flight;
    struct Graph;

    /**
     * @brief Structure representing an airport
    */

    struct Airport
    {
        std::string code;       // Airport code (e.g., "JFK", "LAX")
        std::string name;       // Full name of the airport
        std::string city;       // City where the airport is located
        std::string country;    // Country where the airport is located

        // Constructor
        Airport(const std::string& code, const std::string& name, 
            const std::string& city, const std::string& country)
        : code(code), name(name), city(city), country(country) {}

        // Default constructor
        Airport() = default;

        // Equality operator for comparisons
        bool operator==(const Airport& other) const {
            return code == other.code;
        }
    };
    /**
     * @brief Structure representing a flight between two airports
    */

    struct Flight {
        std::string flightNumber;   // Unique flight identifier
        std::string airlineCode;    // Airline code (e.g., "AA", "DL")
        std::string fromAirport;    // Departure airport code
        std::string toAirport;      // Arrival airport code
        double cost;                // Cost of the flight in currency units
        int duration;               // Duration of the flight in minutes
        int capacity;               // Maximum number of passengers
        int availableSeats;         // Number of available seats
        
        // Constructor
        Flight(const std::string& flightNumber, const std::string& airlineCode,
               const std::string& fromAirport, const std::string& toAirport,
               double cost, int duration, int capacity)
            : flightNumber(flightNumber), airlineCode(airlineCode),
              fromAirport(fromAirport), toAirport(toAirport),
              cost(cost), duration(duration), capacity(capacity), 
              availableSeats(capacity) {}
        
        // Default constructor
        Flight() = default;
    };

    /**
     * @brief Path object returned by route finding algorithms
    */

    struct Path {
        std::vector<std::string> airportCodes;  // Sequence of airport codes
        std::vector<std::string> flightNumbers; // Sequence of flight numbers
        double totalCost;                       // Total cost of the path
        int totalDuration;                      // Total duration in minutes
        
        Path() : totalCost(0), totalDuration(0) {}
    };
    
    /**
     * @brief Criteria for optimizing routes
    */
    enum class OptimizationCriteria {
        COST,       // Optimize for lowest cost
        DURATION,   // Optimize for shortest duration
        BALANCED    // Balance between cost and duration
    };

    /**
     * @brief Graph class representing a network of airports and flights
    */

    class Graph {
    public:
        /**
         * @brief Constructs an empty graph
         */
        Graph();
        
        /**
         * @brief Destructor
         */
        ~Graph();
        
        /**
         * @brief Add an airport to the graph
         * @param airport Airport object to add
         * @return true if added successfully, false if already exists
         */
        bool addAirport(const Airport& airport);
        
        /**
         * @brief Add a flight to the graph
         * @param flight Flight object to add
         * @return true if added successfully, false if source/destination not found
         */
        bool addFlight(const Flight& flight);
        
        /**
         * @brief Get an airport by its code
         * @param code Airport code
         * @return Airport object if found, nullptr otherwise
         */
        const Airport* getAirport(const std::string& code) const;
        
        /**
         * @brief Get a flight by its number
         * @param flightNumber Flight number
         * @return Flight object if found, nullptr otherwise
         */
        const Flight* getFlight(const std::string& flightNumber) const;
        
        /**
         * @brief Get all flights from a specific airport
         * @param airportCode Airport code
         * @return Vector of flights departing from the specified airport
         */
        std::vector<const Flight*> getFlightsFrom(const std::string& airportCode) const;
        
        /**
         * @brief Find the optimal path between two airports using Bellman-Ford algorithm
         * @param fromAirport Starting airport code
         * @param toAirport Destination airport code
         * @param criteria Optimization criteria (cost or duration)
         * @return Path object containing the optimal route
         */
        Path findPathBellmanFord(const std::string& fromAirport, 
                                const std::string& toAirport,
                                OptimizationCriteria criteria = OptimizationCriteria::COST) const;
        
        /**
         * @brief Find all pairs shortest paths using Floyd-Warshall algorithm
         * @param criteria Optimization criteria (cost or duration)
         * @return Map of maps containing shortest paths between all airport pairs
         */
        std::unordered_map<std::string, 
                            std::unordered_map<std::string, Path>> 
        findAllPathsFloydWarshall(OptimizationCriteria criteria = OptimizationCriteria::COST) const;
        
        /**
         * @brief Update available seats for a flight
         * @param flightNumber Flight number
         * @param seats Number of seats to add (positive) or remove (negative)
         * @return true if updated successfully, false otherwise
         */
        bool updateAvailableSeats(const std::string& flightNumber, int seats);
        
        /**
         * @brief Get all airports in the graph
         * @return Vector of all airport codes
         */
        std::vector<std::string> getAllAirportCodes() const;
        
        /**
         * @brief Get all flights in the graph
         * @return Vector of all flight numbers
         */
        std::vector<std::string> getAllFlightNumbers() const;
    
    private:
        // Maps airport codes to Airport objects
        std::unordered_map<std::string, Airport> airports;
        
        // Maps flight numbers to Flight objects
        std::unordered_map<std::string, Flight> flights;
        
        // Adjacency list: airport code -> list of outgoing flights
        std::unordered_map<std::string, std::vector<std::string>> adjacencyList;
        
        // Helper method to get weight (cost or duration) based on criteria
        double getWeight(const Flight& flight, OptimizationCriteria criteria) const;
        
        // Helper method to reconstruct path from predecessors
        Path reconstructPath(const std::string& fromAirport, 
                            const std::string& toAirport,
                            const std::unordered_map<std::string, std::string>& predecessors,
                            const std::unordered_map<std::string, std::string>& flightUsed) const;
    };
        
} // namespace FlightRouteOptimizer
        



#endif // GRAPH_HPP