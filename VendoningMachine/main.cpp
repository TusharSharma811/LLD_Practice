#include <iostream>
#include <string>
#include <map>
#include <memory>
#include <vector>
using namespace std;

// Forward declarations
class VendingMachine;
class State;

// ===================== Product =====================
class Product {
    string name;
    string category;
    double price;

public:
    Product(string n, string c, double p)
        : name(n), category(c), price(p) {}

    string getName() const { return name; }
    double getPrice() const { return price; }

    void show() const {
        cout << name << " (" << category << ") - ₹" << price << endl;
    }
};

// ===================== ProductManager =====================
class ProductManager {
    map<string, pair<Product, int>> inventory; // Product -> quantity

public:
    void addProduct(const Product& p, int qty) {
        inventory[p.getName()] = {p, qty};
    }

    bool isAvailable(const string& name) {
        return inventory.count(name) && inventory[name].second > 0;
    }

    Product getProduct(const string& name) {
        return inventory[name].first;
    }

    void reduceStock(const string& name) {
        if (inventory[name].second > 0)
            inventory[name].second--;
    }

    void showProducts() {
        cout << "\nAvailable Products:\n";
        for (auto& [name, pair] : inventory) {
            cout << name << " - ₹" << pair.first.getPrice()
                 << " (Qty: " << pair.second << ")\n";
        }
        cout << endl;
    }
};

// ===================== Payment Interface =====================
class Payment {
public:
    virtual bool pay(double amount) = 0;
    virtual ~Payment() = default;
};

// ===================== Payment Strategies =====================
class CashPayment : public Payment {
public:
    bool pay(double amount) override {
        cout << "Paid ₹" << amount << " via Cash.\n";
        return true;
    }
};

class UPIPayment : public Payment {
public:
    bool pay(double amount) override {
        cout << "Paid ₹" << amount << " via UPI.\n";
        return true;
    }
};

// ===================== Payment Manager =====================
class PaymentManager {
public:
    bool processPayment(Payment* payment, double amount) {
        return payment->pay(amount);
    }
};

// ===================== State Interface =====================
class State {
public:
    virtual void selectProduct(VendingMachine* vm, const string& productName) = 0;
    virtual void insertMoney(VendingMachine* vm, double amount) = 0;
    virtual void dispense(VendingMachine* vm) = 0;
    virtual ~State() = default;
};

// ===================== VendingMachine =====================
class VendingMachine {
    unique_ptr<State> state;
    ProductManager productManager;
    PaymentManager paymentManager;
    Product selectedProduct{"", "", 0};
    double insertedMoney = 0.0;

public:
    VendingMachine();

    void setState(State* newState);
    void setSelectedProduct(const Product& p) { selectedProduct = p; }
    ProductManager& getProductManager() { return productManager; }
    PaymentManager& getPaymentManager() { return paymentManager; }

    void requestProduct(const string& name);
    void insertMoney(double amount);
    void dispense();

    double getInsertedMoney() const { return insertedMoney; }
    void setInsertedMoney(double amt) { insertedMoney = amt; }

    Product getSelectedProduct() const { return selectedProduct; }
};

// ===================== Concrete States =====================
class IdleState : public State {
public:
    void selectProduct(VendingMachine* vm, const string& productName) override;
    void insertMoney(VendingMachine* vm, double amount) override {
        cout << "Please select a product first.\n";
    }
    void dispense(VendingMachine* vm) override {
        cout << "No product selected.\n";
    }
};

class HasMoneyState : public State {
public:
    void selectProduct(VendingMachine* vm, const string& productName) override {
        cout << "Product already selected.\n";
    }
    void insertMoney(VendingMachine* vm, double amount) override;
    void dispense(VendingMachine* vm) override;
};

class DispensingState : public State {
public:
    void selectProduct(VendingMachine* vm, const string& productName) override {
        cout << "Please wait, dispensing in progress...\n";
    }
    void insertMoney(VendingMachine* vm, double amount) override {
        cout << "Payment already done.\n";
    }
    void dispense(VendingMachine* vm) override;
};

// ===================== State Implementations =====================
void IdleState::selectProduct(VendingMachine* vm, const string& productName) {
    auto& pm = vm->getProductManager();
    if (pm.isAvailable(productName)) {
        vm->setSelectedProduct(pm.getProduct(productName));
        cout << "Selected product: " << productName << endl;
        vm->setState(new HasMoneyState());
    } else {
        cout << "Product not available.\n";
    }
}

void HasMoneyState::insertMoney(VendingMachine* vm, double amount) {
    vm->setInsertedMoney(amount);
    auto product = vm->getSelectedProduct();

    if (amount >= product.getPrice()) {
        cout << "Payment successful.\n";
        vm->setState(new DispensingState());
        vm->dispense();
    } else {
        cout << "Insufficient amount! Product price is ₹" << product.getPrice() << endl;
    }
}

void HasMoneyState::dispense(VendingMachine* vm) {
    cout << "Please insert money before dispensing.\n";
}

void DispensingState::dispense(VendingMachine* vm) {
    auto product = vm->getSelectedProduct();
    vm->getProductManager().reduceStock(product.getName());
    cout << "Dispensing " << product.getName() << "...\nEnjoy your product!\n";
    vm->setState(new IdleState());
}

// ===================== VendingMachine Implementation =====================
VendingMachine::VendingMachine() {
    setState(new IdleState());
}

void VendingMachine::setState(State* newState) {
    state.reset(newState);
}

void VendingMachine::requestProduct(const string& name) {
    state->selectProduct(this, name);
}

void VendingMachine::insertMoney(double amount) {
    state->insertMoney(this, amount);
}

void VendingMachine::dispense() {
    state->dispense(this);
}

// ===================== Main Simulation =====================
int main() {
    VendingMachine vm;

    vm.getProductManager().addProduct(Product("Coke", "Drink", 50), 5);
    vm.getProductManager().addProduct(Product("Chips", "Snack", 30), 3);
    vm.getProductManager().showProducts();

    vm.requestProduct("Coke");
    vm.insertMoney(50);

    vm.requestProduct("Chips");
    vm.insertMoney(20); // Insufficient
    vm.insertMoney(30);

    return 0;
}
