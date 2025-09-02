/**
 * @file Graph.cpp
 * @brief Implementation of the Graph class
*/

#include "../include/Graph.hpp"
#include <queue>
#include <algorithm>
#include <iostream>

namespace FlightRouteOptimizer
{

    Graph::Graph(){}
    Graph::~Graph(){}

    bool Graph::addAirport(const Airport& airport){
        //check if airoirt already exists
        if(airports.find(airport.code)!=airports.end()){
            return false;   //airport already exists
        }

        //add airport
        airports[airport.code] = airport;
        adjacencyList[airport.code] = std::vector<std::string>();
        return true;
    }

    bool Graph::addFlight(const Flight& flight){
        //check if source and destination airport eixst
        if(airports.find(flight.fromAirport) == airports.end()||
            airports.find(flight.toAirport)==airports.end()){
                return false;   //source or destination airport not found
            }

        //check if flight number already exist
        if(flights.find(flight.flightNumber )!= flights.end()){
            return false;
        }
        // Add flight
        flights[flight.flightNumber] = flight;
        
        // Update adjacency list
        adjacencyList[flight.fromAirport].push_back(flight.flightNumber);
        
        return true;
    }

    const Airport* Graph::getAirport(const std::string& code) const {
        auto it = airports.find(code);
        if (it == airports.end()) {
            return nullptr;  // Airport not found
        }
        return &(it->second);
    }
    
    const Flight* Graph::getFlight(const std::string& flightNumber) const {
        auto it = flights.find(flightNumber);
        if (it == flights.end()) {
            return nullptr;  // Flight not found
        }
        return &(it->second);
    }

    std::vector<const Flight*> Graph::getFlightsFrom(const std::string& airportCode) const {
        std::vector<const Flight*> result;
        
        auto it = adjacencyList.find(airportCode);
        if (it == adjacencyList.end()) {
            return result;  // Airport not found
        }
        
        for (const auto& flightNumber : it->second) {
            result.push_back(&flights.at(flightNumber));
        }
        
        return result;
    }
    
    double Graph::getWeight(const Flight& flight, OptimizationCriteria criteria) const {
        switch (criteria) {
            case OptimizationCriteria::COST:
                return flight.cost;
            case OptimizationCriteria::DURATION:
                return static_cast<double>(flight.duration);
            case OptimizationCriteria::BALANCED:
                // Normalize and combine cost and duration
                // This is a simple balanced approach - could be more sophisticated
                return flight.cost * 0.5 + flight.duration * 0.5;
            default:
                return flight.cost;
        }
    }

    Path Graph::reconstructPath(const std::string& fromAirport, 
        const std::string& toAirport,
        const std::unordered_map<std::string, std::string>& predecessors,
        const std::unordered_map<std::string, std::string>& flightUsed) const
    {
        Path path;

        //start from the destination
        std::string current = toAirport;

        //check if destination is reachable
        if(predecessors.find(current) == predecessors.end() && current != fromAirport){
            //no path exists
            return path;
        }

        //reconstruct the path in reverse
        while(current!=fromAirport){
            //add the current airport to path
            path.airportCodes.push_back(current);

            //get the flight used to reach this airport
            std::string flightNumber = flightUsed.at(current);
            path.flightNumbers.push_back(flightNumber);

            //update total cost and duration
            const Flight& flight = flights.at(flightNumber);
            path.totalCost += flight.cost;
            path.totalDuration += flight.duration;

            //move to previouse airport
            current = predecessors.at(current);
        }

        //add the starting airport
        path.airportCodes.push_back(fromAirport);

        //reverse the path to get the correct order
        std::reverse(path.airportCodes.begin(),path.airportCodes.end());
        std::reverse(path.flightNumbers.begin(),path.flightNumbers.end());

        return path;
    }

    Path Graph::findPathBellmanFord(const std::string& fromAirport, 
        const std::string& toAirport,
        OptimizationCriteria criteria) const
    {
        // Check if source and destination airports exist
        if (airports.find(fromAirport) == airports.end() || 
        airports.find(toAirport) == airports.end()) {
            return Path();  // Return empty path
        }   
        // Initialize distances
        std::unordered_map<std::string, double> distance;
        std::unordered_map<std::string, std::string> predecessor;
        std::unordered_map<std::string, std::string> flightUsed;

        // Set all distances to infinity
        for (const auto& airport : airports) {
            distance[airport.first] = std::numeric_limits<double>::infinity();
        }
        
        // Distance to the source is 0
        distance[fromAirport] = 0;
        
        // Relax edges repeatedly
        const size_t V = airports.size();

        // We need at most |V| - 1 iterations
        for (size_t i = 0; i < V - 1; ++i) {
            for (const auto& flight : flights) {
                const std::string& u = flight.second.fromAirport;
                const std::string& v = flight.second.toAirport;
                double weight = getWeight(flight.second, criteria);
                
                // Check if the flight has available seats
                if (flight.second.availableSeats <= 0) {
                    continue;  // Skip flights with no available seats
                }
                
                // Relax edge if a shorter path is found
                if (distance[u] != std::numeric_limits<double>::infinity() && 
                    distance[u] + weight < distance[v]) {
                    distance[v] = distance[u] + weight;
                    predecessor[v] = u;
                    flightUsed[v] = flight.first;
                }
            }
        }
        // Check for negative weight cycles
        for (const auto& flight : flights) {
            const std::string& u = flight.second.fromAirport;
            const std::string& v = flight.second.toAirport;
            double weight = getWeight(flight.second, criteria);
            
            if (distance[u] != std::numeric_limits<double>::infinity() && 
                distance[u] + weight < distance[v]) {
                std::cerr << "Graph contains negative weight cycle" << std::endl;
                return Path();  // Return empty path
            }
        }
        
        // Reconstruct the path
        return reconstructPath(fromAirport, toAirport, predecessor, flightUsed);
    }

    std::unordered_map<std::string, std::unordered_map<std::string, Path>> 
    Graph::findAllPathsFloydWarshall(OptimizationCriteria criteria) const {
        // Result map: from_airport -> to_airport -> path
        std::unordered_map<std::string, std::unordered_map<std::string, Path>> result;
        
        // Get all airport codes
        std::vector<std::string> airportCodes;
        for (const auto& airport : airports) {
            airportCodes.push_back(airport.first);
        }
        
        // Initialize distances and next matrices
        std::unordered_map<std::string, 
                        std::unordered_map<std::string, double>> dist;
        std::unordered_map<std::string, 
                        std::unordered_map<std::string, std::string>> next;
        std::unordered_map<std::string, 
                        std::unordered_map<std::string, std::string>> flightUsed;
        
        // Initialize all pairs distances to infinity
        for (const auto& from : airportCodes) {
            for (const auto& to : airportCodes) {
                dist[from][to] = std::numeric_limits<double>::infinity();
                next[from][to] = "";
            }
            // Distance to self is 0
            dist[from][from] = 0;
        }
        
        // Initialize direct flights
        for (const auto& flight : flights) {
            const std::string& from = flight.second.fromAirport;
            const std::string& to = flight.second.toAirport;
            double weight = getWeight(flight.second, criteria);
            
            // Only consider flights with available seats
            if (flight.second.availableSeats > 0) {
                // Update if this flight provides a shorter path
                if (weight < dist[from][to]) {
                    dist[from][to] = weight;
                    next[from][to] = to;
                    flightUsed[from][to] = flight.first;
                }
            }
        }
        
        // Floyd-Warshall algorithm
        for (const auto& k : airportCodes) {
            for (const auto& i : airportCodes) {
                for (const auto& j : airportCodes) {
                    if (dist[i][k] != std::numeric_limits<double>::infinity() && 
                        dist[k][j] != std::numeric_limits<double>::infinity() && 
                        dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next[i][j] = next[i][k];
                        
                        // We need to keep track of flights used for the first step
                        if (i != k) {
                            flightUsed[i][j] = flightUsed[i][k];
                        } else {
                            flightUsed[i][j] = flightUsed[k][j];
                        }
                    }
                }
            }
        }
        
        // Reconstruct paths for all pairs
        for (const auto& from : airportCodes) {
            for (const auto& to : airportCodes) {
                if (from == to || dist[from][to] == std::numeric_limits<double>::infinity()) {
                    continue;  // Skip self-loops and unreachable destinations
                }
                
                // Reconstruct path
                Path path;
                path.airportCodes.push_back(from);
                
                std::string current = from;
                while (current != to) {
                    std::string nextAirport = next[current][to];
                    std::string flightNum = flightUsed[current][nextAirport];
                    
                    path.flightNumbers.push_back(flightNum);
                    path.airportCodes.push_back(nextAirport);
                    
                    // Update total cost and duration
                    const Flight& flight = flights.at(flightNum);
                    path.totalCost += flight.cost;
                    path.totalDuration += flight.duration;
                    
                    current = nextAirport;
                }
                
                result[from][to] = path;
            }
        }
        
        return result;
    }

    bool Graph::updateAvailableSeats(const std::string& flightNumber, int seats) {
        auto it = flights.find(flightNumber);
        if (it == flights.end()) {
            return false;  // Flight not found
        }
        
        // Update available seats
        it->second.availableSeats += seats;
        
        // Ensure available seats doesn't exceed capacity
        if (it->second.availableSeats > it->second.capacity) {
            it->second.availableSeats = it->second.capacity;
        }
        
        // Ensure available seats doesn't go below 0
        if (it->second.availableSeats < 0) {
            it->second.availableSeats = 0;
        }
        
        return true;
    }
    
    std::vector<std::string> Graph::getAllAirportCodes() const {
        std::vector<std::string> codes;
        for (const auto& airport : airports) {
            codes.push_back(airport.first);
        }
        return codes;
    }
    
    std::vector<std::string> Graph::getAllFlightNumbers() const {
        std::vector<std::string> numbers;
        for (const auto& flight : flights) {
            numbers.push_back(flight.first);
        }
        return numbers;
    }
    

} // namespace FlightRouteOptimizer
