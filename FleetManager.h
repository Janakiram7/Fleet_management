
#pragma once
#include "Vehicle.h"
#include <vector>
#include <memory>
#include <string>
#include <mutex>

/**
 * @brief Manages a fleet of vehicles, providing aggregation, alerts, and CSV loading.
 * Thread-safe for concurrent access and updates.
 */
class FleetManager {
private:
    std::vector<std::unique_ptr<Vehicle>> vehicles; ///< List of vehicles in the fleet
    mutable std::mutex mtx; ///< Mutex for thread-safe access to vehicles
public:
    /**
     * @brief Load vehicles from a CSV file.
     * @param filename Path to CSV file
     */
    void loadFromCSV(const std::string& filename);

    /**
     * @brief Compute average speed of all vehicles.
     * @return double Average speed in km/h
     */
    double averageSpeed() const;

    /**
     * @brief Compute average temperature of all vehicles.
     * @return double Average temperature in Celsius
     */
    double averageTemperature() const;

    /**
     * @brief Compute average fuel of all vehicles.
     * @return double Average fuel in liters
     */
    double averageFuel() const;

    /**
     * @brief Print alerts for all vehicles (overheating, low fuel).
     */
    void checkAlerts() const;

    /**
     * @brief Get a const reference to the vehicles vector.
     * @return const std::vector<std::unique_ptr<Vehicle>>&
     */
    const std::vector<std::unique_ptr<Vehicle>>& getVehicles() const;

    /**
     * @brief Direct access to vehicles for testing purposes.
     * @return std::vector<std::unique_ptr<Vehicle>>&
     */
    std::vector<std::unique_ptr<Vehicle>>& accessVehiclesForTest();

    /**
     * @brief Aggregated results for fleet statistics.
     */
    struct AggregateResult {
        double avgSpeed; ///< Average speed
        double avgTemp;  ///< Average temperature
        double avgFuel;  ///< Average fuel
    };

    /**
     * @brief Compute all averages in a thread-safe manner.
     * @return AggregateResult Struct with averages
     */
    AggregateResult aggregateData() const;

    /**
     * @brief Print alerts for all vehicles in a thread-safe manner.
     */
    void checkAlertsThreadSafe() const;
};
