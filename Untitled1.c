
/*
 * ============================================================
 *  SMART PARKING MANAGEMENT SYSTEM — Kigali City
 *  Language  : C++17
 *  Storage   : In-memory data structures (no external DB)
 *  DSA used  :
 *    - unordered_map  ? O(1) avg lookup for slots & vehicles
 *    - map            ? ordered slot listing / reports
 *    - queue          ? waiting list when all slots are full
 *    - vector         ? transaction history log
 *    - struct/class   ? OOP encapsulation
 * ============================================================
 *  DEFAULT TARIFFS
 *    Motorcycle : 500  RWF / hour
 *    Car        : 1000 RWF / hour
 *    Truck      : 2000 RWF / hour
 *  Partial hours are rounded UP (15 min ? 1 hr, 1h20 ? 2 hr)
 * ============================================================
 *  ENHANCEMENTS:
 *    - Comprehensive input validation
 *    - Plate number format validation (must contain both letters and numbers)
 *    - Slot ID validation
 *    - Input sanitization
 *    - Better error messages
 *    - Set initial slot status when configuring slots
 *    - Additional reporting features
 * ============================================================
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <unordered_map>
#include <map>
#include <vector>
#include <queue>
#include <ctime>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <cmath>
#include <cctype>
#include <limits>

using namespace std;

// ---------------------------------------------
//  CONSTANTS
// ---------------------------------------------
constexpr int MAX_INPUT_LENGTH = 50;
constexpr int MAX_PLATE_LENGTH = 20;
constexpr int MIN_PLATE_LENGTH = 3;
constexpr int MAX_SLOT_ID_LENGTH = 10;
constexpr int MIN_SLOT_ID_LENGTH = 3;
constexpr int MAX_ZONE_LENGTH = 5;

// ---------------------------------------------
//  ENUMERATIONS
// ---------------------------------------------
enum class VehicleType { MOTORCYCLE, CAR, TRUCK };
enum class SlotStatus  { AVAILABLE, OCCUPIED };

// ---------------------------------------------
//  INPUT VALIDATOR CLASS
// ---------------------------------------------
class InputValidator {
public:
    // Validate plate number format
    // Rules:
    //   - Must contain BOTH letters and numbers
    //   - Cannot contain only numbers or only letters
    //   - Cannot contain special characters (only alphanumeric and spaces)
    //   - Must be within length limits
    static bool isValidPlateNumber(const string& plate) {
        if (plate.empty()) {
            cout << "  [ERROR] Plate number cannot be empty.\n";
            return false;
        }

        if (plate.length() < MIN_PLATE_LENGTH) {
            cout << "  [ERROR] Plate number is too short (minimum "
                 << MIN_PLATE_LENGTH << " characters).\n";
            return false;
        }

        if (plate.length() > MAX_PLATE_LENGTH) {
            cout << "  [ERROR] Plate number is too long (maximum "
                 << MAX_PLATE_LENGTH << " characters).\n";
            return false;
        }

        bool hasLetter = false;
        bool hasDigit = false;
        bool hasSpecial = false;

        for (char c : plate) {
            if (c == ' ') continue;
            if (isalpha(static_cast<unsigned char>(c))) {
                hasLetter = true;
            } else if (isdigit(static_cast<unsigned char>(c))) {
                hasDigit = true;
            } else {
                hasSpecial = true;
            }
        }

        if (hasSpecial) {
            cout << "  [ERROR] Plate number contains invalid special characters.\n";
            cout << "  [HINT] Only letters, numbers, and spaces are allowed.\n";
            return false;
        }

        if (!hasLetter) {
            cout << "  [ERROR] Plate number must contain at least one letter.\n";
            return false;
        }

        if (!hasDigit) {
            cout << "  [ERROR] Plate number must contain at least one number.\n";
            return false;
        }

        return true;
    }

    // Validate slot ID format
    static bool isValidSlotID(const string& slotID) {
        if (slotID.empty()) {
            cout << "  [ERROR] Slot ID cannot be empty.\n";
            return false;
        }

        if (slotID.length() < MIN_SLOT_ID_LENGTH) {
            cout << "  [ERROR] Slot ID is too short (minimum "
                 << MIN_SLOT_ID_LENGTH << " characters).\n";
            return false;
        }

        if (slotID.length() > MAX_SLOT_ID_LENGTH) {
            cout << "  [ERROR] Slot ID is too long (maximum "
                 << MAX_SLOT_ID_LENGTH << " characters).\n";
            return false;
        }

        for (char c : slotID) {
            if (!isalnum(static_cast<unsigned char>(c)) && c != '-' && c != '_') {
                cout << "  [ERROR] Slot ID contains invalid character: '" << c << "'.\n";
                cout << "  [HINT] Only letters, numbers, hyphens (-), and underscores (_) are allowed.\n";
                return false;
            }
        }

        return true;
    }

    // Validate zone name
    static bool isValidZone(const string& zone) {
        if (zone.empty()) {
            cout << "  [ERROR] Zone name cannot be empty.\n";
            return false;
        }

        if (zone.length() > MAX_ZONE_LENGTH) {
            cout << "  [ERROR] Zone name is too long (maximum "
                 << MAX_ZONE_LENGTH << " characters).\n";
            return false;
        }

        for (char c : zone) {
            if (!isalpha(static_cast<unsigned char>(c))) {
                cout << "  [ERROR] Zone name contains invalid character: '" << c << "'.\n";
                cout << "  [HINT] Only letters are allowed in zone names.\n";
                return false;
            }
        }

        return true;
    }

    // Validate rate input
    static bool isValidRate(double rate) {
        if (rate <= 0) {
            cout << "  [ERROR] Rate must be a positive number greater than zero.\n";
            return false;
        }

        if (rate > 100000) {
            cout << "  [ERROR] Rate seems unreasonably high (maximum 100,000 RWF/hr).\n";
            return false;
        }

        return true;
    }

    // Sanitize input string
    static string sanitizeInput(const string& input) {
        if (input.empty()) return input;
        size_t start = input.find_first_not_of(" \t\n\r");
        size_t end = input.find_last_not_of(" \t\n\r");
        if (start == string::npos) return "";
        return input.substr(start, end - start + 1);
    }

    // Check if input is just whitespace
    static bool isBlankInput(const string& input) {
        return sanitizeInput(input).empty();
    }

    // Get validated integer input
    static int getValidatedInt(const string& prompt, int minVal, int maxVal) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                if (value >= minVal && value <= maxVal) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    return value;
                } else {
                    cout << "  [ERROR] Please enter a number between "
                         << minVal << " and " << maxVal << ".\n";
                }
            } else {
                cout << "  [ERROR] Invalid input. Please enter a valid number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }

    // Get validated double input
    static double getValidatedDouble(const string& prompt, double minVal, double maxVal) {
        double value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                if (value >= minVal && value <= maxVal) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    return value;
                } else {
                    cout << "  [ERROR] Please enter a number between "
                         << minVal << " and " << maxVal << ".\n";
                }
            } else {
                cout << "  [ERROR] Invalid input. Please enter a valid number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }
};

// ---------------------------------------------
//  HELPER UTILITIES
// ---------------------------------------------
string vehicleTypeToString(VehicleType vt) {
    switch (vt) {
        case VehicleType::MOTORCYCLE: return "Motorcycle";
        case VehicleType::CAR:        return "Car";
        case VehicleType::TRUCK:      return "Truck";
    }
    return "Unknown";
}

VehicleType stringToVehicleType(const string& s) {
    string lower = s;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    string cleaned;
    for (char c : lower) {
        if (!isspace(static_cast<unsigned char>(c))) {
            cleaned += c;
        }
    }

    if (cleaned == "motorcycle" || cleaned == "m") return VehicleType::MOTORCYCLE;
    if (cleaned == "car" || cleaned == "c") return VehicleType::CAR;
    if (cleaned == "truck" || cleaned == "t") return VehicleType::TRUCK;

    throw invalid_argument("Invalid vehicle type: '" + s + "'. "
                          "Valid options: Motorcycle/M, Car/C, Truck/T");
}

string slotStatusToString(SlotStatus ss) {
    return (ss == SlotStatus::AVAILABLE) ? "Available" : "Occupied";
}

string timeToString(time_t t) {
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&t));
    return string(buf);
}

int ceilHours(double seconds) {
    if (seconds <= 0) return 1;
    return (int)ceil(seconds / 3600.0);
}

void printSeparator(char c = '-', int n = 60) {
    cout << string(n, c) << "\n";
}

void printHeader(const string& title) {
    printSeparator('=');
    cout << "  " << title << "\n";
    printSeparator('=');
}

// ---------------------------------------------
//  DATA STRUCTURES
// ---------------------------------------------

struct ParkingSlot {
    string      slotID;
    VehicleType supportedType;
    string      zone;
    SlotStatus  status;

    ParkingSlot() {}
    ParkingSlot(string id, VehicleType vt, string z, SlotStatus s = SlotStatus::AVAILABLE)
        : slotID(id), supportedType(vt), zone(z), status(s) {}
};

struct ActiveVehicle {
    string      plateNumber;
    VehicleType vehicleType;
    time_t      entryTime;
    string      assignedSlotID;

    ActiveVehicle() {}
    ActiveVehicle(string plate, VehicleType vt, time_t et, string slot)
        : plateNumber(plate), vehicleType(vt), entryTime(et), assignedSlotID(slot) {}
};

struct ParkingTransaction {
    int         transactionID;
    string      plateNumber;
    VehicleType vehicleType;
    string      slotID;
    string      zone;
    time_t      entryTime;
    time_t      exitTime;
    int         durationHours;
    double      rateUsed;
    double      totalFee;

    void print() const {
        printSeparator();
        cout << "  Transaction #" << transactionID << "\n";
        cout << "  Plate       : " << plateNumber << "\n";
        cout << "  Type        : " << vehicleTypeToString(vehicleType) << "\n";
        cout << "  Slot        : " << slotID << " (Zone " << zone << ")\n";
        cout << "  Entry       : " << timeToString(entryTime) << "\n";
        cout << "  Exit        : " << timeToString(exitTime) << "\n";
        cout << "  Duration    : " << durationHours << " hour(s)\n";
        cout << "  Rate        : " << fixed << setprecision(0) << rateUsed << " RWF/hr\n";
        cout << "  Total Fee   : " << fixed << setprecision(0) << totalFee << " RWF\n";
        printSeparator();
    }
};

// ---------------------------------------------
//  PRICING ENGINE
// ---------------------------------------------
class PricingEngine {
    unordered_map<int, double> rates;
public:
    PricingEngine() {
        rates[(int)VehicleType::MOTORCYCLE] = 500.0;
        rates[(int)VehicleType::CAR]        = 1000.0;
        rates[(int)VehicleType::TRUCK]      = 2000.0;
    }

    double getRate(VehicleType vt) const {
        return rates.at((int)vt);
    }

    bool updateRate(VehicleType vt, double newRate) {
        if (!InputValidator::isValidRate(newRate)) {
            return false;
        }
        rates[(int)vt] = newRate;
        cout << "  [OK] Rate for " << vehicleTypeToString(vt)
             << " updated to " << fixed << setprecision(0) << newRate << " RWF/hr\n";
        return true;
    }

    void printRates() const {
        cout << "  Motorcycle : " << rates.at((int)VehicleType::MOTORCYCLE) << " RWF/hr\n";
        cout << "  Car        : " << rates.at((int)VehicleType::CAR)        << " RWF/hr\n";
        cout << "  Truck      : " << rates.at((int)VehicleType::TRUCK)      << " RWF/hr\n";
    }
};

// ---------------------------------------------
//  SLOT MANAGER
// ---------------------------------------------
class SlotManager {
    unordered_map<string, ParkingSlot> slots;

public:
    bool addSlot(const string& id, VehicleType vt, const string& zone, SlotStatus initialStatus = SlotStatus::AVAILABLE) {
        if (!InputValidator::isValidSlotID(id)) {
            return false;
        }

        if (!InputValidator::isValidZone(zone)) {
            return false;
        }

        if (slots.count(id)) {
            cout << "  [ERROR] Slot ID '" << id << "' already exists. "
                 << "Each slot must have a unique ID.\n";
            return false;
        }
        slots[id] = ParkingSlot(id, vt, zone, initialStatus);
        cout << "  [OK] Slot " << id << " added successfully (Zone " << zone
             << ", " << vehicleTypeToString(vt) << ", Status: " << slotStatusToString(initialStatus) << ").\n";
        return true;
    }

    ParkingSlot* findAvailableSlot(VehicleType vt) {
        for (auto& kv : slots) {
            if (kv.second.supportedType == vt &&
                kv.second.status == SlotStatus::AVAILABLE) {
                return &kv.second;
            }
        }
        return nullptr;
    }

    bool occupySlot(const string& id) {
        if (!slots.count(id)) return false;
        slots[id].status = SlotStatus::OCCUPIED;
        return true;
    }

    bool releaseSlot(const string& id) {
        if (!slots.count(id)) return false;
        slots[id].status = SlotStatus::AVAILABLE;
        return true;
    }

    ParkingSlot* getSlot(const string& id) {
        if (!slots.count(id)) return nullptr;
        return &slots[id];
    }

    void printAvailableSlots() const {
        printHeader("AVAILABLE PARKING SLOTS");
        bool any = false;
        map<string, const ParkingSlot*> sorted;
        for (auto& kv : slots) sorted[kv.first] = &kv.second;

        cout << left << setw(10) << "Slot ID"
             << setw(14) << "Type"
             << setw(10) << "Zone"
             << "Status\n";
        printSeparator();
        for (auto& kv : sorted) {
            const ParkingSlot& s = *kv.second;
            string status = (s.status == SlotStatus::AVAILABLE) ? "Available" : "Occupied";
            cout << left << setw(10) << s.slotID
                 << setw(14) << vehicleTypeToString(s.supportedType)
                 << setw(10) << s.zone
                 << status << "\n";
            if (s.status == SlotStatus::AVAILABLE) any = true;
        }
        if (!any && slots.empty()) cout << "  No slots configured yet.\n";
        printSeparator();
    }

    int totalSlots()     const { return (int)slots.size(); }
    int availableCount() const {
        int c = 0;
        for (auto& kv : slots)
            if (kv.second.status == SlotStatus::AVAILABLE) c++;
        return c;
    }
    int occupiedCount()  const { return totalSlots() - availableCount(); }

    // Get slots by vehicle type
    int countByType(VehicleType vt) const {
        int c = 0;
        for (auto& kv : slots)
            if (kv.second.supportedType == vt) c++;
        return c;
    }

    // Get available slots by vehicle type
    int availableByType(VehicleType vt) const {
        int c = 0;
        for (auto& kv : slots)
            if (kv.second.supportedType == vt && kv.second.status == SlotStatus::AVAILABLE) c++;
        return c;
    }

    // Update slot status manually (for admin purposes)
    bool updateSlotStatus(const string& id, SlotStatus newStatus) {
        if (!slots.count(id)) {
            cout << "  [ERROR] Slot ID '" << id << "' not found.\n";
            return false;
        }
        slots[id].status = newStatus;
        cout << "  [OK] Slot " << id << " status updated to " << slotStatusToString(newStatus) << ".\n";
        return true;
    }

    // Remove a slot
    bool removeSlot(const string& id) {
        if (!slots.count(id)) {
            cout << "  [ERROR] Slot ID '" << id << "' not found.\n";
            return false;
        }
        if (slots[id].status == SlotStatus::OCCUPIED) {
            cout << "  [ERROR] Cannot remove occupied slot. Release the vehicle first.\n";
            return false;
        }
        slots.erase(id);
        cout << "  [OK] Slot " << id << " removed successfully.\n";
        return true;
    }
};

// ---------------------------------------------
//  VEHICLE ENTRY MANAGER
// ---------------------------------------------
class VehicleEntryManager {
    unordered_map<string, ActiveVehicle> activeVehicles;

public:
    bool isParked(const string& plate) const {
        return activeVehicles.count(plate) > 0;
    }

    bool registerEntry(const string& plate, VehicleType vt,
                       const string& slotID, time_t entryTime) {
        if (isParked(plate)) {
            cout << "  [ERROR] Vehicle " << plate << " is already parked.\n";
            return false;
        }
        activeVehicles[plate] = ActiveVehicle(plate, vt, entryTime, slotID);
        return true;
    }

    ActiveVehicle* getActiveVehicle(const string& plate) {
        if (!activeVehicles.count(plate)) return nullptr;
        return &activeVehicles[plate];
    }

    void removeVehicle(const string& plate) {
        activeVehicles.erase(plate);
    }

    void printParkedVehicles() const {
        printHeader("CURRENTLY PARKED VEHICLES");
        if (activeVehicles.empty()) {
            cout << "  No vehicles currently parked.\n";
            printSeparator();
            return;
        }
        cout << left << setw(14) << "Plate"
             << setw(14) << "Type"
             << setw(12) << "Slot"
             << "Entry Time\n";
        printSeparator();
        for (auto& kv : activeVehicles) {
            const ActiveVehicle& v = kv.second;
            cout << left << setw(14) << v.plateNumber
                 << setw(14) << vehicleTypeToString(v.vehicleType)
                 << setw(12) << v.assignedSlotID
                 << timeToString(v.entryTime) << "\n";
        }
        printSeparator();
    }

    int count() const { return (int)activeVehicles.size(); }

    // Get vehicle count by type
    int countByType(VehicleType vt) const {
        int c = 0;
        for (auto& kv : activeVehicles)
            if (kv.second.vehicleType == vt) c++;
        return c;
    }
};

// ---------------------------------------------
//  TRANSACTION HISTORY
// ---------------------------------------------
class TransactionHistory {
    vector<ParkingTransaction> history;
    int nextID = 1;

public:
    ParkingTransaction recordExit(const ActiveVehicle& v,
                                   const ParkingSlot& slot,
                                   time_t exitTime,
                                   double rate) {
        ParkingTransaction tx;
        tx.transactionID  = nextID++;
        tx.plateNumber    = v.plateNumber;
        tx.vehicleType    = v.vehicleType;
        tx.slotID         = slot.slotID;
        tx.zone           = slot.zone;
        tx.entryTime      = v.entryTime;
        tx.exitTime       = exitTime;
        tx.durationHours  = ceilHours(difftime(exitTime, v.entryTime));
        tx.rateUsed       = rate;
        tx.totalFee       = tx.durationHours * rate;
        history.push_back(tx);
        return tx;
    }

    void printFullHistory() const {
        printHeader("FULL TRANSACTION HISTORY");
        if (history.empty()) {
            cout << "  No transactions recorded yet.\n";
            printSeparator();
            return;
        }
        for (auto& tx : history) tx.print();
    }

    void printVehicleHistory(const string& plate) const {
        printHeader("HISTORY FOR PLATE: " + plate);
        bool found = false;
        for (auto& tx : history) {
            if (tx.plateNumber == plate) {
                tx.print();
                found = true;
            }
        }
        if (!found) cout << "  No records found for plate " << plate << ".\n";
        printSeparator();
    }

    double dailyRevenue(time_t date) const {
        double total = 0;
        struct tm* d = localtime(&date);
        int targetDay   = d->tm_mday;
        int targetMonth = d->tm_mon;
        int targetYear  = d->tm_year;

        for (auto& tx : history) {
            struct tm* td = localtime(&tx.exitTime);
            if (td->tm_mday  == targetDay &&
                td->tm_mon   == targetMonth &&
                td->tm_year  == targetYear) {
                total += tx.totalFee;
            }
        }
        return total;
    }

    // Calculate revenue for a specific vehicle type for today
    double dailyRevenueByType(time_t date, VehicleType vt) const {
        double total = 0;
        struct tm* d = localtime(&date);
        int targetDay   = d->tm_mday;
        int targetMonth = d->tm_mon;
        int targetYear  = d->tm_year;

        for (auto& tx : history) {
            if (tx.vehicleType != vt) continue;
            struct tm* td = localtime(&tx.exitTime);
            if (td->tm_mday  == targetDay &&
                td->tm_mon   == targetMonth &&
                td->tm_year  == targetYear) {
                total += tx.totalFee;
            }
        }
        return total;
    }

    // Get revenue breakdown by vehicle type for today
    void printDailyRevenueBreakdown(time_t date) const {
        printHeader("TODAY'S REVENUE BREAKDOWN");
        struct tm* d = localtime(&date);
        char dateStr[20];
        strftime(dateStr, sizeof(dateStr), "%Y-%m-%d", d);
        cout << "  Date: " << dateStr << "\n\n";

        double motoRev = dailyRevenueByType(date, VehicleType::MOTORCYCLE);
        double carRev  = dailyRevenueByType(date, VehicleType::CAR);
        double truckRev = dailyRevenueByType(date, VehicleType::TRUCK);
        double total = motoRev + carRev + truckRev;

        cout << fixed << setprecision(0);
        cout << "  Motorcycle: " << setw(10) << motoRev << " RWF\n";
        cout << "  Car:        " << setw(10) << carRev  << " RWF\n";
        cout << "  Truck:      " << setw(10) << truckRev << " RWF\n";
        printSeparator('-');
        cout << "  TOTAL:      " << setw(10) << total   << " RWF\n";
        printSeparator();
    }

    int totalTransactions() const { return (int)history.size(); }

    // Get average parking duration
    double averageDuration() const {
        if (history.empty()) return 0.0;
        double total = 0;
        for (auto& tx : history) total += tx.durationHours;
        return total / history.size();
    }
};

// ---------------------------------------------
//  WAITING QUEUE
// ---------------------------------------------
struct WaitingEntry {
    string      plate;
    VehicleType vt;
    time_t      requestTime;
};

class WaitingQueue {
    queue<WaitingEntry> q;
public:
    void enqueue(const string& plate, VehicleType vt) {
        q.push({plate, vt, time(nullptr)});
        cout << "  [WAITING] Vehicle " << plate
             << " added to waiting queue. Position: " << q.size() << "\n";
    }

    bool dequeue(WaitingEntry& out) {
        if (q.empty()) return false;
        out = q.front();
        q.pop();
        return true;
    }

    void print() const {
        if (q.empty()) {
            cout << "  Waiting queue is empty.\n";
            return;
        }
        queue<WaitingEntry> copy = q;
        int pos = 1;
        cout << left << setw(6) << "Pos" << setw(14) << "Plate"
             << setw(14) << "Type" << "Requested At\n";
        printSeparator();
        while (!copy.empty()) {
            auto& e = copy.front();
            cout << left << setw(6) << pos++
                 << setw(14) << e.plate
                 << setw(14) << vehicleTypeToString(e.vt)
                 << timeToString(e.requestTime) << "\n";
            copy.pop();
        }
    }

    bool empty() const { return q.empty(); }
    int  size()  const { return (int)q.size(); }

    // Remove a specific vehicle from the queue
    bool remove(const string& plate) {
        if (q.empty()) return false;

        queue<WaitingEntry> temp;
        bool found = false;
        queue<WaitingEntry> copy = q;

        while (!copy.empty()) {
            if (copy.front().plate != plate) {
                temp.push(copy.front());
            } else {
                found = true;
            }
            copy.pop();
        }

        if (found) {
            q = temp;
            cout << "  [OK] Vehicle " << plate << " removed from waiting queue.\n";
        }
        return found;
    }
};

// ---------------------------------------------
//  MAIN PARKING SYSTEM
// ---------------------------------------------
class ParkingSystem {
    SlotManager        slotMgr;
    VehicleEntryManager entryMgr;
    TransactionHistory  history;
    PricingEngine       pricing;
    WaitingQueue        waitQueue;

    void seedDefaultSlots() {
        slotMgr.addSlot("M-A01", VehicleType::MOTORCYCLE, "A");
        slotMgr.addSlot("M-A02", VehicleType::MOTORCYCLE, "A");
        slotMgr.addSlot("M-A03", VehicleType::MOTORCYCLE, "A");
        slotMgr.addSlot("C-B01", VehicleType::CAR, "B");
        slotMgr.addSlot("C-B02", VehicleType::CAR, "B");
        slotMgr.addSlot("C-B03", VehicleType::CAR, "B");
        slotMgr.addSlot("C-B04", VehicleType::CAR, "B");
        slotMgr.addSlot("T-C01", VehicleType::TRUCK, "C");
        slotMgr.addSlot("T-C02", VehicleType::TRUCK, "C");
        cout << "  [SYSTEM] Default slots loaded.\n";
    }

public:
    ParkingSystem() {
        printHeader("SMART PARKING MANAGEMENT SYSTEM");
        cout << "  Kigali City — initialising...\n";
        seedDefaultSlots();
        cout << "\n  Default Tariffs:\n";
        pricing.printRates();
        printSeparator();
    }

    void addSlotMenu() {
        printHeader("ADD PARKING SLOT");
        string id, zone, typeStr;

        cout << "  Slot ID   : ";
        cin >> id;
        id = InputValidator::sanitizeInput(id);

        cout << "  Zone      : ";
        cin >> zone;
        zone = InputValidator::sanitizeInput(zone);

        cout << "  Type (Motorcycle/Car/Truck): ";
        cin >> typeStr;
        typeStr = InputValidator::sanitizeInput(typeStr);

        // Ask for initial status
        cout << "  Initial Status:\n";
        cout << "    1. Available\n";
        cout << "    2. Occupied\n";
        int statusChoice = InputValidator::getValidatedInt("  Choice: ", 1, 2);
        SlotStatus initialStatus = (statusChoice == 1) ? SlotStatus::AVAILABLE : SlotStatus::OCCUPIED;

        try {
            VehicleType vt = stringToVehicleType(typeStr);
            slotMgr.addSlot(id, vt, zone, initialStatus);
        } catch (exception& e) {
            cout << "  [ERROR] " << e.what() << "\n";
        }
    }

    void updateSlotStatusMenu() {
        printHeader("UPDATE SLOT STATUS");
        string id;
        cout << "  Slot ID: ";
        cin >> id;
        id = InputValidator::sanitizeInput(id);

        ParkingSlot* slot = slotMgr.getSlot(id);
        if (!slot) {
            cout << "  [ERROR] Slot not found.\n";
            return;
        }

        cout << "  Current status: " << slotStatusToString(slot->status) << "\n";
        cout << "  New status:\n";
        cout << "    1. Available\n";
        cout << "    2. Occupied\n";
        int choice = InputValidator::getValidatedInt("  Choice: ", 1, 2);
        SlotStatus newStatus = (choice == 1) ? SlotStatus::AVAILABLE : SlotStatus::OCCUPIED;

        slotMgr.updateSlotStatus(id, newStatus);
    }

    void removeSlotMenu() {
        printHeader("REMOVE PARKING SLOT");
        string id;
        cout << "  Slot ID to remove: ";
        cin >> id;
        id = InputValidator::sanitizeInput(id);
        slotMgr.removeSlot(id);
    }

    void vehicleEntryMenu() {
        printHeader("VEHICLE ENTRY");
        string plate, typeStr;

          cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Plate Number (e.g. RAD 123 A): ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, plate);
        plate = InputValidator::sanitizeInput(plate);
        transform(plate.begin(), plate.end(), plate.begin(), ::toupper);

        // Validate plate number
        if (!InputValidator::isValidPlateNumber(plate)) {
            return;
        }

        cout << "  Vehicle Type (Motorcycle/Car/Truck): ";
        getline(cin, typeStr);  // Use getline instead of cin >>
        typeStr = InputValidator::sanitizeInput(typeStr);

        VehicleType vt;
        try {
            vt = stringToVehicleType(typeStr);
        } catch (exception& e) {
            cout << "  [ERROR] " << e.what() << "\n";
            return;
        }

        if (entryMgr.isParked(plate)) {
            cout << "  [ERROR] Vehicle " << plate << " is already parked.\n";
            return;
        }

        ParkingSlot* slot = slotMgr.findAvailableSlot(vt);
        if (!slot) {
            cout << "  [NOTICE] No available slot for "
                 << vehicleTypeToString(vt) << ".\n";
            waitQueue.enqueue(plate, vt);
            return;
        }

        time_t now = time(nullptr);
        slotMgr.occupySlot(slot->slotID);
        entryMgr.registerEntry(plate, vt, slot->slotID, now);

        cout << "  [OK] Vehicle " << plate << " registered.\n";
        cout << "  Assigned Slot : " << slot->slotID
             << " (Zone " << slot->zone << ")\n";
        cout << "  Entry Time    : " << timeToString(now) << "\n";
    }

    void vehicleExitMenu() {
        printHeader("VEHICLE EXIT");
        string plate;

        cout << "  Plate Number: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, plate);
        plate = InputValidator::sanitizeInput(plate);
        transform(plate.begin(), plate.end(), plate.begin(), ::toupper);

        // Validate plate format
        if (!InputValidator::isValidPlateNumber(plate)) {
            return;
        }

        ActiveVehicle* v = entryMgr.getActiveVehicle(plate);
        if (!v) {
            cout << "  [ERROR] Vehicle " << plate << " is not currently parked.\n";
            return;
        }

        ParkingSlot* slot = slotMgr.getSlot(v->assignedSlotID);
        if (!slot) {
            cout << "  [ERROR] Slot record inconsistency. Contact admin.\n";
            return;
        }

        time_t exitTime = time(nullptr);
        double rate = pricing.getRate(v->vehicleType);

        ParkingTransaction tx = history.recordExit(*v, *slot, exitTime, rate);

        slotMgr.releaseSlot(slot->slotID);
        entryMgr.removeVehicle(plate);

        cout << "\n";
        tx.print();

        if (!waitQueue.empty()) {
            WaitingEntry we;
            if (waitQueue.dequeue(we)) {
                ParkingSlot* newSlot = slotMgr.findAvailableSlot(we.vt);
                if (newSlot) {
                    slotMgr.occupySlot(newSlot->slotID);
                    entryMgr.registerEntry(we.plate, we.vt,
                                           newSlot->slotID, time(nullptr));
                    cout << "  [QUEUE] Waiting vehicle " << we.plate
                         << " assigned to slot " << newSlot->slotID << "\n";
                } else {
                    waitQueue.enqueue(we.plate, we.vt);
                }
            }
        }
    }

    void updatePricingMenu() {
        printHeader("UPDATE PARKING TARIFF");
        cout << "  Current Rates:\n";
        pricing.printRates();
        cout << "\n  Select vehicle type to update:\n";
        cout << "  1. Motorcycle\n  2. Car\n  3. Truck\n";

        int ch = InputValidator::getValidatedInt("  Choice: ", 1, 3);

        VehicleType vt;
        switch (ch) {
            case 1: vt = VehicleType::MOTORCYCLE; break;
            case 2: vt = VehicleType::CAR;        break;
            case 3: vt = VehicleType::TRUCK;      break;
            default:
                cout << "  [ERROR] Invalid choice.\n";
                return;
        }

        double rate = InputValidator::getValidatedDouble("  New rate (RWF/hr): ", 1.0, 100000.0);
        pricing.updateRate(vt, rate);
    }

    void reportMenu() {
        printHeader("REPORTS");
        cout << "  1. All Slots Status\n";
        cout << "  2. Currently Parked Vehicles\n";
        cout << "  3. Full Transaction History\n";
        cout << "  4. History by Plate\n";
        cout << "  5. Today's Revenue\n";
        cout << "  6. System Summary\n";
        cout << "  7. Waiting Queue\n";
        cout << "  8. Revenue Breakdown by Vehicle Type\n";
        cout << "  9. Slot Utilization Report\n";

        int ch = InputValidator::getValidatedInt("  Choice: ", 1, 9);

        switch (ch) {
            case 1:
                slotMgr.printAvailableSlots();
                break;
            case 2:
                entryMgr.printParkedVehicles();
                break;
            case 3:
                history.printFullHistory();
                break;
            case 4: {
                string plate;
                cout << "  Plate: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, plate);
                plate = InputValidator::sanitizeInput(plate);
                transform(plate.begin(), plate.end(), plate.begin(), ::toupper);
                history.printVehicleHistory(plate);
                break;
            }
            case 5: {
                double rev = history.dailyRevenue(time(nullptr));
                cout << "\n  Today's Revenue: "
                     << fixed << setprecision(0) << rev << " RWF\n\n";
                break;
            }
            case 6:
                printHeader("SYSTEM SUMMARY");
                cout << "  Total Slots      : " << slotMgr.totalSlots()     << "\n";
                cout << "  Available Slots  : " << slotMgr.availableCount() << "\n";
                cout << "  Occupied Slots   : " << slotMgr.occupiedCount()  << "\n";
                cout << "  Parked Vehicles  : " << entryMgr.count()         << "\n";
                cout << "  Transactions     : " << history.totalTransactions()<< "\n";
                cout << "  Waiting Queue    : " << waitQueue.size()          << "\n";
                cout << "  Today's Revenue  : "
                     << fixed << setprecision(0)
                     << history.dailyRevenue(time(nullptr)) << " RWF\n";
                cout << "  Avg Duration     : "
                     << fixed << setprecision(1)
                     << history.averageDuration() << " hours\n";
                printSeparator();

                // Breakdown by type
                cout << "\n  --- By Vehicle Type ---\n";
                cout << "  Motorcycles: " << slotMgr.countByType(VehicleType::MOTORCYCLE)
                     << " slots, " << entryMgr.countByType(VehicleType::MOTORCYCLE) << " parked\n";
                cout << "  Cars:        " << slotMgr.countByType(VehicleType::CAR)
                     << " slots, " << entryMgr.countByType(VehicleType::CAR) << " parked\n";
                cout << "  Trucks:      " << slotMgr.countByType(VehicleType::TRUCK)
                     << " slots, " << entryMgr.countByType(VehicleType::TRUCK) << " parked\n";
                printSeparator();
                break;
            case 7:
                printHeader("WAITING QUEUE");
                waitQueue.print();
                printSeparator();
                break;
            case 8:
                history.printDailyRevenueBreakdown(time(nullptr));
                break;
            case 9: {
                printHeader("SLOT UTILIZATION REPORT");
                int total = slotMgr.totalSlots();
                int occupied = slotMgr.occupiedCount();
                double utilization = (total > 0) ? (occupied * 100.0 / total) : 0;
                cout << fixed << setprecision(1);
                cout << "  Total Slots     : " << total << "\n";
                cout << "  Occupied Slots  : " << occupied << "\n";
                cout << "  Available Slots : " << (total - occupied) << "\n";
                cout << "  Utilization Rate: " << utilization << "%\n";
                printSeparator();
                break;
            }
        }
    }

    void runDemo() {
        printHeader("DEMO — AUTO-POPULATING TEST DATA");
        cout << "  Registering test vehicles...\n\n";

        auto fakeEntry = [&](const string& plate, VehicleType vt, int secsAgo) {
            ParkingSlot* slot = slotMgr.findAvailableSlot(vt);
            if (!slot) {
                cout << "  [DEMO] No slot for " << plate << "\n";
                return;
            }
            time_t t = time(nullptr) - secsAgo;
            slotMgr.occupySlot(slot->slotID);
            entryMgr.registerEntry(plate, vt, slot->slotID, t);
            cout << "  Parked: " << plate << " -> " << slot->slotID << "\n";
        };

        fakeEntry("RAB 001 A", VehicleType::CAR,        7200);
        fakeEntry("RAD 200 B", VehicleType::MOTORCYCLE,  3700);
        fakeEntry("RAE 999 C", VehicleType::TRUCK,       9000);
        fakeEntry("RCA 123 D", VehicleType::CAR,         1800);

        cout << "\n  Demo data loaded. Use exit option to generate fees.\n";
        printSeparator();
    }

    void run() {
        bool running = true;
        while (running) {
            printHeader("MAIN MENU");
            cout << "  1.  Vehicle Entry\n";
            cout << "  2.  Vehicle Exit\n";
            cout << "  3.  Add Parking Slot\n";
            cout << "  4.  Update Slot Status\n";
            cout << "  5.  Remove Parking Slot\n";
            cout << "  6.  Update Tariff\n";
            cout << "  7.  Reports\n";
            cout << "  8.  Load Demo Data\n";
            cout << "  0.  Exit System\n";
            printSeparator();

            int choice = InputValidator::getValidatedInt("  Choice: ", 0, 8);
            cout << "\n";

            switch (choice) {
                case 1: vehicleEntryMenu();      break;
                case 2: vehicleExitMenu();       break;
                case 3: addSlotMenu();           break;
                case 4: updateSlotStatusMenu();  break;
                case 5: removeSlotMenu();        break;
                case 6: updatePricingMenu();     break;
                case 7: reportMenu();            break;
                case 8: runDemo();               break;
                case 0:
                    cout << "  Goodbye. Total Revenue Today: "
                         << fixed << setprecision(0)
                         << history.dailyRevenue(time(nullptr))
                         << " RWF\n\n";
                    running = false;
                    break;
            }
        }
    }
};

// ---------------------------------------------
//  ENTRY POINT
// ---------------------------------------------
int main() {
    try {
        ParkingSystem system;
        system.run();
    } catch (const exception& e) {
        cerr << "  [FATAL ERROR] " << e.what() << "\n";
        return 1;
    }
    return 0;
}
