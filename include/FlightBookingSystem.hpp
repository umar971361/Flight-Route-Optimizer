/**
 * @file FlightBookingSystem.hpp
 * @brief Priority queue-based flight booking system
 */

 #ifndef FLIGHT_BOOKING_SYSTEM_HPP
 #define FLIGHT_BOOKING_SYSTEM_HPP
 
 #include "Graph.hpp"
 #include <string>
 #include <vector>
 #include <queue>
 #include <unordered_map>
 #include <memory>
 #include <ctime>
 #include <functional>
 
 namespace FlightRouteOptimizer {
 
 /**
  * @brief Structure representing a passenger
  */
 struct Passenger {
     std::string id;          // Passenger ID (e.g., passport number)
     std::string firstName;   // First name
     std::string lastName;    // Last name
     std::string email;       // Email address
     std::string phone;       // Phone number
     
     // Constructor
     Passenger(const std::string& id, const std::string& firstName, 
               const std::string& lastName, const std::string& email,
               const std::string& phone)
         : id(id), firstName(firstName), lastName(lastName), 
           email(email), phone(phone) {}
     
     // Default constructor
     Passenger() = default;
 };
 
 /**
  * @brief Structure representing a booking
  */
 struct Booking {
     std::string bookingId;         // Unique booking identifier
     Passenger passenger;           // Passenger information
     std::vector<std::string> flightNumbers; // Flight numbers in the booking
     std::time_t bookingTime;       // Time when the booking was made
     double totalCost;              // Total cost of the booking
     int priority;                  // Booking priority (higher = more important)
     bool confirmed;                // Whether the booking is confirmed
     
     // Constructor
     Booking(const std::string& bookingId, const Passenger& passenger,
             const std::vector<std::string>& flightNumbers, std::time_t bookingTime,
             double totalCost, int priority = 0)
         : bookingId(bookingId), passenger(passenger), flightNumbers(flightNumbers),
           bookingTime(bookingTime), totalCost(totalCost), priority(priority),
           confirmed(false) {}
     
     // Default constructor
     Booking() = default;
     
     // Comparison operators for priority queue
     bool operator<(const Booking& other) const {
         // Higher priority value means higher priority
         return priority < other.priority;
     }
     
     bool operator>(const Booking& other) const {
         // Higher priority value means higher priority
         return priority > other.priority;
     }
 };
 
 /**
  * @brief Enum representing booking status
  */
 enum class BookingStatus {
     PENDING,    // Booking is pending confirmation
     CONFIRMED,  // Booking is confirmed
     CANCELLED,  // Booking is cancelled
     WAITLISTED  // Booking is waitlisted due to unavailable seats
 };
 
 /**
  * @brief Class for managing flight bookings using a priority queue
  */
 class FlightBookingSystem {
 public:
     /**
      * @brief Constructs a booking system with a reference to the flight graph
      * @param graph Reference to the flight graph
      */
     FlightBookingSystem(Graph& graph);
     
     /**
      * @brief Destructor
      */
     ~FlightBookingSystem();
     
     /**
      * @brief Create a new booking
      * @param passenger Passenger information
      * @param flightNumbers Vector of flight numbers to book
      * @param priority Booking priority (higher = more important)
      * @return Booking ID if successful, empty string otherwise
      */
     std::string createBooking(const Passenger& passenger,
                              const std::vector<std::string>& flightNumbers,
                              int priority = 0);
     
     /**
      * @brief Create a booking based on a path
      * @param passenger Passenger information
      * @param path Path object containing flight numbers
      * @param priority Booking priority (higher = more important)
      * @return Booking ID if successful, empty string otherwise
      */
     std::string createBookingFromPath(const Passenger& passenger,
                                      const Path& path,
                                      int priority = 0);
     
     /**
      * @brief Confirm a booking
      * @param bookingId Booking ID
      * @return true if confirmed successfully, false otherwise
      */
     bool confirmBooking(const std::string& bookingId);
     
     /**
      * @brief Cancel a booking
      * @param bookingId Booking ID
      * @return true if cancelled successfully, false otherwise
      */
     bool cancelBooking(const std::string& bookingId);
     
     /**
      * @brief Get booking status
      * @param bookingId Booking ID
      * @return Booking status
      */
     BookingStatus getBookingStatus(const std::string& bookingId) const;
     
     /**
      * @brief Get booking details
      * @param bookingId Booking ID
      * @return Booking object if found, nullptr otherwise
      */
     const Booking* getBooking(const std::string& bookingId) const;
     
     /**
      * @brief Get all bookings for a passenger
      * @param passengerId Passenger ID
      * @return Vector of booking IDs
      */
     std::vector<std::string> getPassengerBookings(const std::string& passengerId) const;
     
     /**
      * @brief Process the next booking in the queue
      * @return true if a booking was processed, false if queue is empty
      */
     bool processNextBooking();
     
     /**
      * @brief Get the number of pending bookings
      * @return Number of pending bookings
      */
     size_t getPendingBookingsCount() const;
     
     /**
      * @brief Check if a flight has available seats
      * @param flightNumber Flight number
      * @param numSeats Number of seats required
      * @return true if seats are available, false otherwise
      */
     bool checkAvailability(const std::string& flightNumber, int numSeats = 1) const;
 
 private:
     // Reference to the flight graph
     Graph& graph;
     
     // Map of booking IDs to Booking objects
     std::unordered_map<std::string, Booking> bookings;
     
     // Map of passenger IDs to their booking IDs
     std::unordered_map<std::string, std::vector<std::string>> passengerBookings;
     
     // Priority queue for pending bookings
     std::priority_queue<Booking, std::vector<Booking>, std::greater<Booking>> pendingBookings;
     
     // Counter for generating booking IDs
     int bookingIdCounter;
     
     // Helper method to generate a unique booking ID
     std::string generateBookingId();
     
     // Helper method to check if there are enough seats available for all flights
     bool checkAvailabilityForAllFlights(const std::vector<std::string>& flightNumbers, int numSeats = 1) const;
     
     // Helper method to update available seats for multiple flights
     bool updateAvailableSeatsForAllFlights(const std::vector<std::string>& flightNumbers, int seats);
 };
 
 } // namespace FlightRouteOptimizer
 
 #endif // FLIGHT_BOOKING_SYSTEM_HPP