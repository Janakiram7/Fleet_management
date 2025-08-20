#include "Vehicle.h"
#include <iostream>
#include <thread>
#include <random>
#include <chrono>


extern std::mutex coutMutex;  ///< Global mutex for safe printing (shared with FleetManager)

Vehicle::Vehicle(int id, double speed, double temperature, double fuel)
    : id(id), speed(speed), temperature(temperature), fuel(fuel) {}
    // Initialize vehicle with given parameters

int Vehicle::getId() const {
    // Return vehicle ID
    return id;
}

double Vehicle::getSpeed() const {
    std::lock_guard<std::mutex> lock(mtx); // Lock for thread-safe read
    return speed;
}

double Vehicle::getTemperature() const {
    std::lock_guard<std::mutex> lock(mtx); // Lock for thread-safe read
    return temperature;
}

double Vehicle::getFuel() const {
    std::lock_guard<std::mutex> lock(mtx); // Lock for thread-safe read
    return fuel;
}

void Vehicle::printInfo() const {
    std::lock_guard<std::mutex> lock(coutMutex); // Lock for safe printing
    std::cout << "-------------------------\n"
              << "Vehicle ID: " << id << '\n'
              << "Speed: " << speed << " km/h\n"
              << "Temperature: " << temperature << " C\n"
              << "Fuel: " << fuel << " L\n"
              << "-------------------------\n";
}

void Vehicle::updateStatus(double newSpeed, double newTemp, double newFuel) {
    std::lock_guard<std::mutex> lock(mtx); // Lock for thread-safe update
    speed = newSpeed;        // Update speed
    temperature = newTemp;  // Update temperature
    fuel = newFuel;         // Update fuel
}

void Vehicle::simulateActivity() {
    // Simulate random changes in vehicle status in a loop
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> speedDist(0.0, 150.0); // Speed range
    std::uniform_real_distribution<> tempDist(70.0, 120.0); // Temperature range
    std::uniform_real_distribution<> fuelDist(0.0, 60.0);   // Fuel range
    for (int i = 0; i < 10; ++i) {
        double newSpeed = speedDist(gen); // Generate random speed
        double newTemp = tempDist(gen);   // Generate random temperature
        double newFuel = fuelDist(gen);   // Generate random fuel
        updateStatus(newSpeed, newTemp, newFuel); // Update status
        printInfo(); // Print updated info
        std::this_thread::sleep_for(std::chrono::milliseconds(500)); // Sleep for 0.5s
    }
}
