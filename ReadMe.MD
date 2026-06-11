# Smart Parking Management System — Kigali City

A console-based parking management system built in C++17, designed for managing parking slots, vehicle entries/exits, tariff pricing, and generating detailed reports.

## Features

### Core Functionality
- **Vehicle Entry/Exit Management** — Register vehicles entering and exiting the parking lot
- **Parking Slot Management** — Add, remove, and update parking slots with different vehicle type support
- **Dynamic Tariff System** — Configurable hourly rates for different vehicle types
- **Waiting Queue** — Automatically manages overflow when parking is full
- **Transaction History** — Complete record of all parking transactions with fee calculations

### Reporting
- All slots status overview
- Currently parked vehicles list
- Full transaction history
- Vehicle-specific history lookup
- Daily revenue tracking
- Revenue breakdown by vehicle type
- Slot utilization reports
- System summary dashboard

### Input Validation
- Plate number validation (must contain both letters and numbers)
- Slot ID format validation
- Zone name validation
- Rate input validation
- Comprehensive input sanitization

## Default Tariffs

| Vehicle Type | Rate (RWF/hr) |
|-------------|---------------|
| Motorcycle  | 500           |
| Car         | 1000          |
| Truck       | 2000          |

**Note:** Partial hours are rounded UP (15 min → 1 hr, 1h20 → 2 hr)

## Default Parking Slots

The system initializes with the following default slots:

| Slot ID | Vehicle Type | Zone | Status    |
|---------|-------------|------|-----------|
| M-A01   | Motorcycle  | A    | Available |
| M-A02   | Motorcycle  | A    | Available |
| M-A03   | Motorcycle  | A    | Available |
| C-B01   | Car         | B    | Available |
| C-B02   | Car         | B    | Available |
| C-B03   | Car         | B    | Available |
| C-B04   | Car         | B    | Available |
| T-C01   | Truck       | C    | Available |
| T-C02   | Truck       | C    | Available |

## Compilation

### Requirements
- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)

### Compile Command
```bash
g++ -std=c++17 -o parking_system parking_system.cpp
```

### Run Command
```bash
./parking_system
```

## Usage

### Main Menu Options

1. **Vehicle Entry** — Register a new vehicle entering the parking lot
2. **Vehicle Exit** — Process a vehicle leaving and calculate parking fees
3. **Add Parking Slot** — Create a new parking slot
4. **Update Slot Status** — Manually change a slot's availability status
5. **Remove Parking Slot** — Delete an existing parking slot
6. **Update Tariff** — Modify hourly rates for vehicle types
7. **Reports** — Access various reporting features
8. **Load Demo Data** — Populate system with sample vehicles for testing
0. **Exit System** — Close the application

### Input Formats

#### Plate Number
- Must contain both letters and numbers
- Example: `RAD 123 A`, `RAB001B`, `RAE 999 C`
- Only letters, numbers, and spaces are allowed

#### Slot ID
- 3-10 characters long
- Only letters, numbers, hyphens (-), and underscores (_) allowed
- Example: `M-A01`, `C-B02`, `TRUCK_01`

#### Zone Name
- Maximum 5 characters
- Letters only
- Example: `A`, `B`, `C`, `ZONE1`

#### Vehicle Type
- Accepts full names: `Motorcycle`, `Car`, `Truck`
- Accepts abbreviations: `M`, `C`, `T`

## Data Structures & Algorithms

The system utilizes several C++ Standard Library containers for efficient operations:

| Data Structure | Purpose | Time Complexity |
|---------------|---------|-----------------|
| `unordered_map` | Store parking slots and active vehicles | O(1) avg lookup |
| `map` | Ordered slot listing for reports | O(log n) traversal |
| `queue` | Waiting list when all slots are full | O(1) enqueue/dequeue |
| `vector` | Transaction history log | O(1) append, O(n) search |

## Error Handling

The system includes comprehensive input validation:
- Empty input detection
- Format validation for plate numbers, slot IDs, and zones
- Range validation for numeric inputs
- Clear error messages with helpful hints
- Graceful handling of edge cases

## Recent Fixes

### Fixed: Plate Number Input Bug
**Issue:** When entering a plate number, the system would incorrectly display "Plate number cannot be empty" even when input was provided.

**Root Cause:** `cin.ignore()` was called after the prompt, clearing the input buffer before `getline()` could read the user's input.

**Solution:** Moved `cin.ignore()` to execute before the prompt to clear any leftover newline characters from previous menu selections.

## Example Session

```
============================================================
  SMART PARKING MANAGEMENT SYSTEM
============================================================
  Kigali City — initialising...
  [OK] Slot M-A01 added successfully (Zone A, Motorcycle, Status: Available).
  [OK] Slot M-A02 added successfully (Zone A, Motorcycle, Status: Available).
  ...
  [SYSTEM] Default slots loaded.

  Default Tariffs:
  Motorcycle : 500 RWF/hr
  Car        : 1000 RWF/hr
  Truck      : 2000 RWF/hr
------------------------------------------------------------

============================================================
  MAIN MENU
============================================================
  1.  Vehicle Entry
  2.  Vehicle Exit
  3.  Add Parking Slot
  4.  Update Slot Status
  5.  Remove Parking Slot
  6.  Update Tariff
  7.  Reports
  8.  Load Demo Data
  0.  Exit System
------------------------------------------------------------
  Choice: 1

============================================================
  VEHICLE ENTRY
============================================================

  Plate Number (e.g. RAD 123 A): RAD 123 A
  Vehicle Type (Motorcycle/Car/Truck): Car
  [OK] Vehicle RAD 123 A registered.
  Assigned Slot : C-B01 (Zone B)
  Entry Time    : 2026-06-10 11:00:00
```

## License

This project is provided as-is for educational and demonstration purposes.

## Author

Smart Parking Management System - Kigali City
Built with C++17 and Standard Library containers