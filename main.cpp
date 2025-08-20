#include "Vehicle.h"
#include "FleetManager.h"
#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <atomic>

extern std::mutex coutMutex;  // from FleetManager.cpp

void runMultiThreaded(FleetManager& fleet) {
    using namespace std::chrono;
    std::vector<std::thread> threads;
    std::atomic<bool> running{true};

    auto& vehicles = const_cast<std::vector<std::unique_ptr<Vehicle>>&>(fleet.getVehicles());
    for (size_t i = 0; i < vehicles.size(); ++i) {
        threads.emplace_back([v = vehicles[i].get()]() {
            try {
                v->simulateActivity();
            } catch (const std::exception& ex) {
                std::lock_guard<std::mutex> lock(coutMutex);
                std::cerr << "Exception in vehicle thread: " << ex.what() << '\n';
            }
        });
    }

    std::thread monitor([&fleet, &running]() {
        auto start = std::chrono::steady_clock::now();
        try {
            while (running) {
                auto result = fleet.aggregateData();
                {
                    std::lock_guard<std::mutex> lock(coutMutex);
                    std::cout << "[Monitor] Avg Speed: " << result.avgSpeed
                              << ", Avg Temp: " << result.avgTemp
                              << ", Avg Fuel: " << result.avgFuel << '\n';
                }
                fleet.checkAlertsThreadSafe();
                std::this_thread::sleep_for(std::chrono::milliseconds(1000));
                if (duration_cast<seconds>(steady_clock::now() - start).count() > 10) break;
            }
        } catch (const std::exception& ex) {
            std::lock_guard<std::mutex> lock(coutMutex);
            std::cerr << "Exception in monitor thread: " << ex.what() << '\n';
        }
    });

    std::this_thread::sleep_for(std::chrono::seconds(10));
    running = false;
    for (auto& t : threads) t.join();
    monitor.join();
}

void runSingleThreaded(FleetManager& fleet) {
    using namespace std::chrono;
    auto start = steady_clock::now();
    auto& vehicles = const_cast<std::vector<std::unique_ptr<Vehicle>>&>(fleet.getVehicles());
    for (size_t i = 0; i < vehicles.size(); ++i) {
        try {
            vehicles[i]->simulateActivity();
        } catch (const std::exception& ex) {
            std::lock_guard<std::mutex> lock(coutMutex);
            std::cerr << "Exception in single-thread vehicle: " << ex.what() << '\n';
        }
        auto result = fleet.aggregateData();
        {
            std::lock_guard<std::mutex> lock(coutMutex);
            std::cout << "[Single] Avg Speed: " << result.avgSpeed
                      << ", Avg Temp: " << result.avgTemp
                      << ", Avg Fuel: " << result.avgFuel << '\n';
        }
        fleet.checkAlertsThreadSafe();
    }
    auto end = steady_clock::now();
    std::lock_guard<std::mutex> lock(coutMutex);
    std::cout << "Single-threaded execution time: " 
              << duration_cast<milliseconds>(end - start).count() << " ms\n";
}

int main() {
    FleetManager fleet;
    try {
        fleet.loadFromCSV("vehicles.csv");
    } catch (const std::exception& ex) {
        std::lock_guard<std::mutex> lock(coutMutex);
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }

    auto start_single = std::chrono::steady_clock::now();
    for (int i = 0; i < 1000; ++i) {
        fleet.aggregateData();
    }
    auto end_single = std::chrono::steady_clock::now();
    auto single_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_single - start_single).count();
    {
        std::lock_guard<std::mutex> lock(coutMutex);
        std::cout << "[Single-thread] Aggregation Time: " << single_ms << " ms\n";
    }

    auto start_mt = std::chrono::steady_clock::now();
    runMultiThreaded(fleet);
    auto bench_mt_start = std::chrono::steady_clock::now();
    for (int i = 0; i < 1000; ++i) {
        fleet.aggregateData();
    }
    auto bench_mt_end = std::chrono::steady_clock::now();
    auto multi_ms = std::chrono::duration_cast<std::chrono::milliseconds>(bench_mt_end - bench_mt_start).count();
    auto end_mt = std::chrono::steady_clock::now();

    {
        std::lock_guard<std::mutex> lock(coutMutex);
        std::cout << "[Multi-thread] Aggregation Time: " << multi_ms << " ms\n";
        std::cout << "Multi-threaded execution time: "
                  << std::chrono::duration_cast<std::chrono::milliseconds>(end_mt - start_mt).count() << " ms\n";
        std::cout << "\n--- Benchmark Conclusion ---\n";
        if (single_ms < multi_ms) {
            std::cout << "Single-threaded aggregation was faster in this run.\n";
        } else if (multi_ms < single_ms) {
            std::cout << "Multi-threaded aggregation was faster in this run.\n";
        } else {
            std::cout << "Aggregation times were similar for both modes.\n";
        }
    }

    return 0;
}