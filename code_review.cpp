#include <iostream>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <string>

using namespace std;

// ============================
// Vehicle Class
// ============================
class Vehicle {
private:
    int speed;
    int temperature;
    int fuel;

    // Thresholds (constants)
    static const int MAX_TEMPERATURE = 110;
    static const int MIN_FUEL = 15;

public:
    // Constructor
    Vehicle(int spd, int temp, int fuelLevel)
        : speed(spd), temperature(temp), fuel(fuelLevel) {}

    // Getters with const correctness
    int getSpeed() const { return speed; }
    int getTemperature() const { return temperature; }
    int getFuel() const { return fuel; }

    // Function to check alerts
    void checkAlerts() const {
        if (temperature > MAX_TEMPERATURE) {
            cout << "  >> Alert: Critical Overheating!" << endl;
        }
        if (fuel < MIN_FUEL) {
            cout << "  >> Warning: Low Fuel!" << endl;
        }
    }
};

// ============================
// FleetManager Class
// ============================
class FleetManager {
private:
    vector<Vehicle> vehicles;

public:
    // Load vehicles from a file
    void loadFromFile(const string &filename) {
        ifstream file(filename);
        if (!file) {
            throw runtime_error("Error: Could not open file " + filename);
        }

        int spd, temp, fuel;
        while (file >> spd >> temp >> fuel) {
            vehicles.emplace_back(spd, temp, fuel);
        }

        if (vehicles.empty()) {
            throw runtime_error("Error: No vehicle data loaded from " + filename);
        }
    }

    // Display all vehicles
    void displayFleet() const {
        for (size_t i = 0; i < vehicles.size(); ++i) {
            cout << "Vehicle " << i + 1
                 << " | Speed: " << vehicles[i].getSpeed()
                 << " | Temp: " << vehicles[i].getTemperature()
                 << " | Fuel: " << vehicles[i].getFuel()
                 << endl;
            vehicles[i].checkAlerts();
            cout << "---------------------------------" << endl;
        }
    }
};

// ============================
// Main Function
// ============================
int main() {
    FleetManager fleet;

    try {
        fleet.loadFromFile("vehicles.txt"); // File format: speed temp fuel
        fleet.displayFleet();
    }
    catch (const exception &ex) {
        cerr << ex.what() << endl;
        return 1; // Exit with error
    }

    return 0;
}
