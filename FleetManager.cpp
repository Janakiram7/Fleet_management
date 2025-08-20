#include "FleetManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <mutex>

/**
 * @brief Global mutex for safe printing to std::cout and std::cerr.
 * Used to prevent race conditions when printing from multiple threads.
 */
std::mutex coutMutex;

void FleetManager::checkAlerts() const {
    std::lock_guard<std::mutex> lock(mtx); // Lock for thread-safe access to vehicles
    for (const auto& v : vehicles) {
        // Alert for overheating
        if (v->getTemperature() > 110.0) {
            std::lock_guard<std::mutex> lockPrint(coutMutex); // Lock for safe printing
            std::cout << "Vehicle ID " << v->getId() << ": Critical Overheating\n" << std::flush;
        }
        // Alert for low fuel
        if (v->getFuel() < 15.0) {
            std::lock_guard<std::mutex> lockPrint(coutMutex); // Lock for safe printing
            std::cout << "Vehicle ID " << v->getId() << ": Low Fuel Warning\n" << std::flush;
        }
    }
}

void FleetManager::loadFromCSV(const std::string& filename) {
    vehicles.clear(); // Remove any existing vehicles
    std::ifstream file(filename); // Open CSV file
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + filename);
    }
    std::string line;
    int lineNum = 0, skipped = 0;
    while (std::getline(file, line)) {
        ++lineNum;
        std::istringstream ss(line); // Parse line
        std::string idStr, speedStr, tempStr, fuelStr;
        // Read CSV fields
        if (!std::getline(ss, idStr, ',') ||
            !std::getline(ss, speedStr, ',') ||
            !std::getline(ss, tempStr, ',') ||
            !std::getline(ss, fuelStr)) {
            {
                std::lock_guard<std::mutex> lock(coutMutex);
                std::cerr << "Invalid line format at line " << lineNum << ": " << line << '\n';
            }
            ++skipped;
            continue;
        }
        try {
            int id = std::stoi(idStr); // Convert id
            double speed = std::stod(speedStr); // Convert speed
            double temp = std::stod(tempStr); // Convert temperature
            double fuel = std::stod(fuelStr); // Convert fuel
            vehicles.emplace_back(std::make_unique<Vehicle>(id, speed, temp, fuel)); // Add vehicle
        } catch (const std::exception&) {
            std::lock_guard<std::mutex> lock(coutMutex);
            std::cerr << "Conversion error at line " << lineNum << ": " << line << '\n';
            ++skipped;
        }
    }
    if (skipped > 0) {
        std::lock_guard<std::mutex> lock(coutMutex);
        std::cerr << "Skipped " << skipped << " malformed lines.\n";
    }
}

double FleetManager::averageSpeed() const {
    std::lock_guard<std::mutex> lock(mtx); // Lock for thread-safe access
    double sum = 0.0;
    for (const auto& v : vehicles) sum += v->getSpeed(); // Sum speeds
    return vehicles.empty() ? 0.0 : sum / vehicles.size(); // Return average or 0
}

double FleetManager::averageTemperature() const {
    std::lock_guard<std::mutex> lock(mtx); // Lock for thread-safe access
    double sum = 0.0;
    for (const auto& v : vehicles) sum += v->getTemperature(); // Sum temperatures
    return vehicles.empty() ? 0.0 : sum / vehicles.size(); // Return average or 0
}

double FleetManager::averageFuel() const {
    std::lock_guard<std::mutex> lock(mtx); // Lock for thread-safe access
    double sum = 0.0;
    for (const auto& v : vehicles) sum += v->getFuel(); // Sum fuel
    return vehicles.empty() ? 0.0 : sum / vehicles.size(); // Return average or 0
}

FleetManager::AggregateResult FleetManager::aggregateData() const {
    std::lock_guard<std::mutex> lock(mtx); // Lock for thread-safe access
    double sumSpeed = 0.0, sumTemp = 0.0, sumFuel = 0.0;
    size_t count = vehicles.size();
    for (const auto& v : vehicles) {
        sumSpeed += v->getSpeed(); // Sum speeds
        sumTemp += v->getTemperature(); // Sum temperatures
        sumFuel += v->getFuel(); // Sum fuel
    }
    AggregateResult result;
    result.avgSpeed = count ? sumSpeed / count : 0.0; // Compute average speed
    result.avgTemp = count ? sumTemp / count : 0.0;   // Compute average temperature
    result.avgFuel = count ? sumFuel / count : 0.0;   // Compute average fuel
    return result;
}

void FleetManager::checkAlertsThreadSafe() const {
    std::lock_guard<std::mutex> lock(mtx);
    for (const auto& v : vehicles) {
        if (v->getTemperature() > 110.0) {
            std::lock_guard<std::mutex> lockPrint(coutMutex);
            std::cout << "Vehicle ID " << v->getId() << ": Critical Overheating\n" << std::flush;
        }
        if (v->getFuel() < 15.0) {
            std::lock_guard<std::mutex> lockPrint(coutMutex);
            std::cout << "Vehicle ID " << v->getId() << ": Low Fuel Warning\n" << std::flush;
        }
    }
}

const std::vector<std::unique_ptr<Vehicle>>& FleetManager::getVehicles() const {
    return vehicles;
}

std::vector<std::unique_ptr<Vehicle>>& FleetManager::accessVehiclesForTest() {
    return vehicles;
}
