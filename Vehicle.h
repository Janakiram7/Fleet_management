#pragma once
#include <iostream>
#include <mutex>

class Vehicle {
private:
    int id;
    double speed;
    double temperature;
    double fuel;
    mutable std::mutex mtx;
public:
    Vehicle(int id, double speed, double temperature, double fuel);
    Vehicle(const Vehicle&) = delete;
    Vehicle& operator=(const Vehicle&) = delete;
    Vehicle(Vehicle&&) = delete;
    Vehicle& operator=(Vehicle&&) = delete;
    int getId() const;
    double getSpeed() const;
    double getTemperature() const;
    double getFuel() const;
    void printInfo() const;
    void updateStatus(double newSpeed, double newTemp, double newFuel);
    void simulateActivity();
};
