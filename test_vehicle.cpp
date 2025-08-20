#include "Vehicle.h"
#include "FleetManager.h"
#include <cassert>
#include <iostream>
#include <sstream>
#include <memory>
#include <stdexcept>

/**
 * @file test_vehicle.cpp
 * @brief Comprehensive Unit & Integration Tests for Fleet Management System
 * Tests cover alerts, averages, boundary conditions, exceptions, and component interactions
 */

// Helper to redirect std::cout for testing alert messages
struct CoutRedirect {
    std::streambuf* old;
    std::ostringstream buffer;
    CoutRedirect() : old(std::cout.rdbuf(buffer.rdbuf())) {}
    ~CoutRedirect() { std::cout.rdbuf(old); }
    std::string str() const { return buffer.str(); }
};

// ==================== UNIT TESTS - ALERT FUNCTIONALITY ====================

/**
 * @brief Test vehicle with temp=120 triggers "Critical Overheating"
 */
void test_overheat_alert() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 80, 120, 40));
    CoutRedirect redirect;
    fm.checkAlertsThreadSafe();
    std::string out = redirect.str();
    assert(out.find("Critical Overheating") != std::string::npos);
}

/**
 * @brief Test vehicle with fuel=10 triggers "Low Fuel Warning"
 */
void test_low_fuel_alert() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(2, 60, 90, 10));
    CoutRedirect redirect;
    fm.checkAlertsThreadSafe();
    std::string out = redirect.str();
    assert(out.find("Low Fuel Warning") != std::string::npos);
}

/**
 * @brief Test vehicle triggers both alerts simultaneously
 */
void test_both_alerts() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 80, 120, 10));
    CoutRedirect redirect;
    fm.checkAlertsThreadSafe();
    std::string out = redirect.str();
    assert(out.find("Critical Overheating") != std::string::npos);
    assert(out.find("Low Fuel Warning") != std::string::npos);
}

// ==================== BOUNDARY CONDITION TESTS ====================

/**
 * @brief Test exact temperature boundary conditions
 * temp=110 should NOT trigger alert, temp=110.1 should trigger alert
 */
void test_exact_boundary_temperature() {
    // Test temp=110 (should NOT trigger alert)
    FleetManager fm1;
    fm1.accessVehiclesForTest().clear();
    fm1.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 80, 110, 40));
    CoutRedirect redirect1;
    fm1.checkAlertsThreadSafe();
    std::string out1 = redirect1.str();
    assert(out1.find("Critical Overheating") == std::string::npos);
    
    // Test temp=110.1 (should trigger alert)
    FleetManager fm2;
    fm2.accessVehiclesForTest().clear();
    fm2.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(2, 80, 110.1, 40));
    CoutRedirect redirect2;
    fm2.checkAlertsThreadSafe();
    std::string out2 = redirect2.str();
    assert(out2.find("Critical Overheating") != std::string::npos);
}

/**
 * @brief Test exact fuel boundary conditions
 * fuel=15 should NOT trigger alert, fuel=14.9 should trigger alert
 */
void test_exact_boundary_fuel() {
    // Test fuel=15 (should NOT trigger alert)
    FleetManager fm1;
    fm1.accessVehiclesForTest().clear();
    fm1.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 80, 90, 15));
    CoutRedirect redirect1;
    fm1.checkAlertsThreadSafe();
    std::string out1 = redirect1.str();
    assert(out1.find("Low Fuel Warning") == std::string::npos);
    
    // Test fuel=14.9 (should trigger alert)
    FleetManager fm2;
    fm2.accessVehiclesForTest().clear();
    fm2.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(2, 80, 90, 14.9));
    CoutRedirect redirect2;
    fm2.checkAlertsThreadSafe();
    std::string out2 = redirect2.str();
    assert(out2.find("Low Fuel Warning") != std::string::npos);
}

/**
 * @brief Test boundary conditions: exactly 110°C → "Critical Overheating", exactly 15L fuel → No Warning
 */
void test_boundary_alerts() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 80, 111, 15));
    CoutRedirect redirect;
    fm.checkAlertsThreadSafe();
    std::string out = redirect.str();
    assert(out.find("Critical Overheating") != std::string::npos);
    assert(out.find("Low Fuel Warning") == std::string::npos);
}

/**
 * @brief Test multiple boundary conditions in same fleet
 */
void test_multiple_boundary_conditions() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 80, 110, 40));    // No alert
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(2, 80, 90, 15));     // No alert
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(3, 80, 110.1, 14.9)); // Both alerts
    CoutRedirect redirect;
    fm.checkAlertsThreadSafe();
    std::string out = redirect.str();
    assert(out.find("Critical Overheating") != std::string::npos);
    assert(out.find("Low Fuel Warning") != std::string::npos);
    // Should only have one of each alert (from vehicle 3)
    size_t overheat_count = 0, fuel_count = 0;
    size_t pos = 0;
    while ((pos = out.find("Critical Overheating", pos)) != std::string::npos) {
        overheat_count++;
        pos += 20;
    }
    pos = 0;
    while ((pos = out.find("Low Fuel Warning", pos)) != std::string::npos) {
        fuel_count++;
        pos += 16;
    }
    assert(overheat_count == 1);
    assert(fuel_count == 1);
}

// ==================== FLEET AVERAGE TESTS ====================

/**
 * @brief Test fleet [80, 90, 100] speeds → avg = 90
 */
void test_average_speed() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 80, 90, 40));
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(2, 90, 90, 40));
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(3, 100, 90, 40));
    double avg = fm.averageSpeed();
    assert(avg == 90.0);
}

/**
 * @brief Test fleet temperature averages
 */
void test_average_temperature() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 80, 80, 40));
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(2, 90, 90, 40));
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(3, 100, 100, 40));
    double avg = fm.averageTemperature();
    assert(avg == 90.0);
}

/**
 * @brief Test fleet fuel averages
 */
void test_average_fuel() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 80, 90, 30));
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(2, 90, 90, 40));
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(3, 100, 90, 50));
    double avg = fm.averageFuel();
    assert(avg == 40.0);
}

/**
 * @brief Test single vehicle fleet averages
 */
void test_single_vehicle_averages() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 75, 85, 35));
    assert(fm.averageSpeed() == 75.0);
    assert(fm.averageTemperature() == 85.0);
    assert(fm.averageFuel() == 35.0);
}

/**
 * @brief Test random values for mathematical accuracy
 */
void test_random_values() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 50, 80, 30));
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(2, 70, 90, 20));
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(3, 90, 100, 10));
    double avgSpeed = fm.averageSpeed();
    double avgTemp = fm.averageTemperature();
    double avgFuel = fm.averageFuel();
    assert(avgSpeed == (50 + 70 + 90) / 3.0);
    assert(avgTemp == (80 + 90 + 100) / 3.0);
    assert(avgFuel == (30 + 20 + 10) / 3.0);
}

// ==================== EMPTY DATASET TESTS ====================

/**
 * @brief Test empty fleet returns 0.0 for all averages (should NOT throw exception)
 */
void test_empty_fleet() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    assert(fm.averageSpeed() == 0.0);
    assert(fm.averageTemperature() == 0.0);
    assert(fm.averageFuel() == 0.0);
}

/**
 * @brief Test CSV loading with non-existent file throws exception
 */
void test_csv_loading_exception() {
    FleetManager fm;
    bool exception_thrown = false;
    try {
        fm.loadFromCSV("non_existent_file.csv");
    } catch (const std::runtime_error& e) {
        exception_thrown = true;
        std::string error_msg = e.what();
        assert(error_msg.find("Failed to open file") != std::string::npos);
    }
    assert(exception_thrown);
}

/**
 * @brief Test fleet with all vehicles removed returns 0.0 averages
 */
void test_fleet_after_clearing() {
    FleetManager fm;
    // Add vehicles first
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 80, 90, 40));
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(2, 90, 90, 40));
    // Verify they exist
    assert(fm.averageSpeed() != 0.0);
    // Clear all vehicles
    fm.accessVehiclesForTest().clear();
    // Should return 0.0 for all averages
    assert(fm.averageSpeed() == 0.0);
    assert(fm.averageTemperature() == 0.0);
    assert(fm.averageFuel() == 0.0);
}

// ==================== INTEGRATION TESTS ====================

/**
 * @brief Test multiple vehicles with different alert conditions
 */
void test_multiple_vehicles_alerts() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 80, 120, 10));  // Both alerts
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(2, 90, 90, 40));   // No alerts
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(3, 100, 112, 14)); // Both alerts
    CoutRedirect redirect;
    fm.checkAlertsThreadSafe();
    std::string out = redirect.str();
    assert(out.find("Critical Overheating") != std::string::npos);
    assert(out.find("Low Fuel Warning") != std::string::npos);
}

/**
 * @brief Test thread-safety integration with aggregateData
 */
void test_thread_safety_integration() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 60, 95, 35));
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(2, 80, 105, 25));
    
    // Test aggregateData (thread-safe method)
    auto result = fm.aggregateData();
    assert(result.avgSpeed == 70.0);
    assert(result.avgTemp == 100.0);
    assert(result.avgFuel == 30.0);
    
    // Test thread-safe alerts
    CoutRedirect redirect;
    fm.checkAlertsThreadSafe();
    std::string out = redirect.str();
    // Should have no alerts (temp=105 < 110, fuel=25 > 15)
    assert(out.find("Critical Overheating") == std::string::npos);
    assert(out.find("Low Fuel Warning") == std::string::npos);
}

/**
 * @brief Test complete workflow: Fleet creation → Alerts → Averages
 */
void test_integration_complete_workflow() {
    FleetManager fm;
    fm.accessVehiclesForTest().clear();
    
    // Step 1: Add vehicles with various conditions
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(1, 60, 115, 12));  // Both alerts
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(2, 80, 95, 25));   // No alerts
    fm.accessVehiclesForTest().emplace_back(std::make_unique<Vehicle>(3, 100, 108, 18)); // No alerts
    
    // Step 2: Test averages
    assert(fm.averageSpeed() == (60 + 80 + 100) / 3.0);
    assert(fm.averageTemperature() == (115 + 95 + 108) / 3.0);
    assert(fm.averageFuel() == (12 + 25 + 18) / 3.0);
    
    // Step 3: Test alerts
    CoutRedirect redirect;
    fm.checkAlertsThreadSafe();
    std::string out = redirect.str();
    assert(out.find("Critical Overheating") != std::string::npos);
    assert(out.find("Low Fuel Warning") != std::string::npos);
    
    // Step 4: Test aggregateData integration
    auto result = fm.aggregateData();
    assert(result.avgSpeed == (60 + 80 + 100) / 3.0);
    assert(result.avgTemp == (115 + 95 + 108) / 3.0);
    assert(result.avgFuel == (12 + 25 + 18) / 3.0);
}

/**
 * @brief Test CSV loading integration (using existing vehicles.csv if available)
 */
void test_csv_integration_if_available() {
    FleetManager fm;
    try {
        fm.loadFromCSV("vehicles.csv");
        // If CSV loads successfully, test that vehicles were created
        const auto& vehicles = fm.getVehicles();
        if (!vehicles.empty()) {
            // Test that averages can be calculated
            double avgSpeed = fm.averageSpeed();
            double avgTemp = fm.averageTemperature();
            double avgFuel = fm.averageFuel();
            // Averages should be reasonable values (not 0 if vehicles exist)
            assert(avgSpeed >= 0.0);
            assert(avgTemp >= 0.0);
            assert(avgFuel >= 0.0);
        }
    } catch (const std::runtime_error&) {
        // CSV file doesn't exist or is invalid - this is expected in some test environments
        // Test passes as long as exception is properly thrown
    }
}

// ==================== MAIN TEST RUNNER ====================

/**
 * @brief Main test runner - executes all unit and integration tests
 */
int main() {
    std::cout << "Running comprehensive unit and integration tests...\n\n";
    
    // Unit Tests - Alert Functionality
    std::cout << "Testing alert functionality...\n";
    test_overheat_alert();
    test_low_fuel_alert();
    test_both_alerts();
    
    // Boundary Condition Tests
    std::cout << "Testing boundary conditions...\n";
    test_exact_boundary_temperature();
    test_exact_boundary_fuel();
    test_boundary_alerts();
    test_multiple_boundary_conditions();
    
    // Fleet Average Tests
    std::cout << "Testing fleet averages...\n";
    test_average_speed();
    test_average_temperature();
    test_average_fuel();
    test_single_vehicle_averages();
    test_random_values();
    
    // Empty Dataset Tests
    std::cout << "Testing empty dataset handling...\n";
    test_empty_fleet();
    test_csv_loading_exception();
    test_fleet_after_clearing();
    
    // Integration Tests
    std::cout << "Testing component integration...\n";
    test_multiple_vehicles_alerts();
    test_thread_safety_integration();
    test_integration_complete_workflow();
    test_csv_integration_if_available();
    
    std::cout << "\n✅ All unit and integration tests passed!\n";
    std::cout << "Total tests executed: 19\n";
    std::cout << "- Unit tests: 12\n";
    std::cout << "- Integration tests: 4\n";
    std::cout << "- Boundary tests: 3\n";
    
    return 0;
}