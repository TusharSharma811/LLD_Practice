#include <iostream>
#include <bits/stdc++.h>
#include <mutex>
using namespace std;

// ------------------ Basic Structures ------------------

struct Location {
    double latitude;
    double longitude;
};

double calculateDistance(const Location& a, const Location& b) {
  
    double dx = a.latitude - b.latitude;
    double dy = a.longitude - b.longitude;
    return sqrt(dx * dx + dy * dy);
}

enum Status {
    PLACED,
    ASSIGNED,
    IN_TRANSIT,
    DELIVERED,
    CANCELLED
};

// ------------------ Medicine ------------------

class Medicine {
public:
    int ID;
    string name;
    string expiryDate;
    double price;

    Medicine() {}
    Medicine(int id, string n, string date, double p)
        : ID(id), name(n), expiryDate(date), price(p) {}

    bool operator==(const Medicine& other) const {
        return ID == other.ID;
    }
};

// Hash function for Medicine to be used in unordered_map
struct MedicineHash {
    size_t operator()(const Medicine& m) const {
        return hash<int>()(m.ID);
    }
};

// ------------------ Inventory Interface ------------------

class IInventory {
public:
    virtual bool checkAvailability(const Medicine& med, int quantity) = 0;
    virtual bool reduceStock(const Medicine& med, int quantity) = 0;
    virtual void addStock(const Medicine& med, int quantity) = 0;
    virtual ~IInventory() = default;
};

// ------------------ Pharmacy ------------------

class Pharmacy : public IInventory {
    mutable mutex mtx;

public:
    int ID;
    string name;
    Location location;
    double deliveryRadius;
    unordered_map<int, pair<Medicine, int>> inventory; // ID -> (Medicine, count)

    Pharmacy() {}
    Pharmacy(int id, string n, Location loc, double radius)
        : ID(id), name(n), location(loc), deliveryRadius(radius) {}

    bool isWithinRange(const Location& userLoc) {
        return calculateDistance(location, userLoc) <= deliveryRadius;
    }

    bool checkAvailability(const Medicine& med, int quantity) override {
        lock_guard<mutex> lock(mtx);
        if (inventory.find(med.ID) == inventory.end()) return false;
        return inventory[med.ID].second >= quantity;
    }

    bool reduceStock(const Medicine& med, int quantity) override {
        lock_guard<mutex> lock(mtx);
        if (!checkAvailability(med, quantity)) return false;
        inventory[med.ID].second -= quantity;
        return true;
    }

    void addStock(const Medicine& med, int quantity) override {
        lock_guard<mutex> lock(mtx);
        if (inventory.find(med.ID) == inventory.end())
            inventory[med.ID] = {med, quantity};
        else
            inventory[med.ID].second += quantity;
    }
};

// ------------------ Order ------------------

class Order {
public:
    int ID;
    unordered_map<int, int> requiredMedicines; // medicineID -> quantity
    Location location;
    Status status;

    Order(int id, Location loc) : ID(id), location(loc), status(PLACED) {}
};

// ------------------ CentralStore ------------------

class CentralStore {
public:
    vector<Pharmacy> pharmacies;

    void registerPharmacy(const Pharmacy& p) {
        pharmacies.push_back(p);
    }

    // Place Order
    bool placeOrder(Order& order) {
        cout << "\nPlacing Order ID: " << order.ID << endl;
        vector<pair<Pharmacy*, double>> nearbyPharmacies;

        // Step 1: Find pharmacies within delivery radius
        for (auto& p : pharmacies) {
            if (p.isWithinRange(order.location))
                nearbyPharmacies.push_back({&p, calculateDistance(order.location, p.location)});
        }

        if (nearbyPharmacies.empty()) {
            cout << "❌ No pharmacies in range.\n";
            return false;
        }

        // Step 2: Try to fulfill order from minimal pharmacies (greedy)
        unordered_map<int, pair<Pharmacy*, int>> assigned; // medID -> (pharmacy, qty)
        double totalCost = 0.0;
        double totalDistance = 0.0;

        for (auto& [medId, qty] : order.requiredMedicines) {
            bool fulfilled = false;
            Pharmacy* best = nullptr;
            double bestScore = 1e9;

            for (auto& [p, dist] : nearbyPharmacies) {
                if (p->checkAvailability(p->inventory[medId].first, qty)) {
                    double score = dist + p->inventory[medId].first.price * qty; // cost + distance
                    if (score < bestScore) {
                        bestScore = score;
                        best = p;
                    }
                }
            }

            if (best) {
                assigned[medId] = {best, qty};
                totalCost += best->inventory[medId].first.price * qty;
                totalDistance += calculateDistance(best->location, order.location);
                fulfilled = true;
            }

            if (!fulfilled) {
                cout << "❌ Cannot fulfill medicine ID: " << medId << endl;
                return false;
            }
        }

        // Step 3: Deduct stock
        for (auto& [medId, assign] : assigned) {
            assign.first->reduceStock(assign.first->inventory[medId].first, assign.second);
        }

        order.status = ASSIGNED;
        cout << "✅ Order Assigned Successfully!\n";
        cout << "💰 Total Cost: " << totalCost << " | 🚚 Total Distance: " << totalDistance << endl;
        return true;
    }
};

// ------------------ Demo ------------------

int main() {
    // Medicines
    Medicine m1(1, "Paracetamol 500mg", "2026-01-01", 20);
    Medicine m2(2, "Cough Syrup", "2025-12-01", 80);

    // Pharmacies
    Pharmacy A(1, "MediCare", {28.6, 77.2}, 10);
    A.addStock(m1, 10);

    Pharmacy B(2, "HealthPlus", {28.7, 77.3}, 10);
    B.addStock(m2, 5);

    // Central store
    CentralStore central;
    central.registerPharmacy(A);
    central.registerPharmacy(B);

    // Customer order
    Order order1(101, {28.65, 77.25});
    order1.requiredMedicines[1] = 2; // Paracetamol
    order1.requiredMedicines[2] = 1; // Cough Syrup

    central.placeOrder(order1);

    return 0;
}
