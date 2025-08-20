# Fleet Manager System

## Introduction

Fleet Manager System is a modern C++ application for managing a fleet of vehicles. It loads vehicle data from CSV files, computes fleet-wide statistics (average speed, temperature, fuel), and generates alerts for critical conditions (overheating, low fuel). The system supports concurrency using threads for vehicle simulation and uses mutexes for safe data access. Comprehensive unit and integration tests are provided using `<cassert>`.

## System Requirements

- C++ compiler: g++ 11 or higher recommended
- Visual Studio Code (VS Code)
  - [C/C++ extension by Microsoft](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools)
  - [CMake Tools](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cmake-tools)
- Git (optional)
- Operating System: Windows, Linux, or macOS

## Project Structure

- `Vehicle.h` / `Vehicle.cpp`  
  Vehicle class: stores id, speed, temperature, fuel; provides alerts and simulation.
- `FleetManager.h` / `FleetManager.cpp`  
  Fleet management: aggregates statistics, generates alerts, loads CSV data.
- `main.cpp`  
  Entry point: loads data, prints averages, checks alerts, runs concurrency demo.
- `test_vehicle.cpp`  
  Unit and integration tests using `<cassert>`.
- `vehicles.csv`  
  Sample dataset for testing and demonstration.

## Explanation of Classes/Functions

### Vehicle Class
- **Members:** `id`, `speed`, `temperature`, `fuel`
- **Constructor:** Initializes all fields
- **Getters:** Access each field
- **Alerts:** `checkAlerts()` prints warnings for overheating (>110°C) and low fuel (<15)
- **Simulation:** `simulateActivity()` updates vehicle status in a thread-safe manner

### FleetManager Class
- **loadFromCSV(filename):** Loads vehicles from a CSV file
- **aggregateData():** Computes average speed, temperature, and fuel
- **checkAlerts():** Prints alerts for all vehicles
- **Concurrency:** Uses threads for simulation and mutex for synchronization

### Testing
- **test_vehicle.cpp:** Unit tests for alerts, averages, and edge cases using `<cassert>`

## Sample Input/Output

### Sample `vehicles.csv`
```csv
1,80.5,95.0,45.0
2,60.0,88.5,32.0
3,120.0,112.0,50.0
4,75.0,90.0,14.0
5,90.0,100.0,40.0
```

### Example Console Output
```
--- Fleet Statistics ---
Average Speed: 85.1 km/h
Average Temperature: 97.1 C
Average Fuel: 36.2 L

--- Alerts ---
Vehicle ID 3: Critical Overheating
Vehicle ID 4: Low Fuel Warning
```

## How to Build and Run

### Compile (Linux/macOS)
```sh
g++ -std=c++17 -Wall -Wextra -o fleet_manager main.cpp Vehicle.cpp FleetManager.cpp
```

### Compile (Windows, PowerShell)
```powershell
g++ -std=c++17 -Wall -Wextra -o fleet_manager main.cpp Vehicle.cpp FleetManager.cpp
```

### Run the Program
```sh
./fleet_manager vehicles.csv
```

### Run Unit Tests
```sh
g++ -std=c++17 -Wall -Wextra -o test_vehicle test_vehicle.cpp Vehicle.cpp FleetManager.cpp
./test_vehicle
```

---

For more details, see the source code and comments in each file.
