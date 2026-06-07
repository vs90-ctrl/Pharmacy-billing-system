#include <iostream>
#include <vector>
using namespace std;

class Medicine {
protected:
    string name;
    float price;
    int quantity;

public:
    Medicine(string n, float p, int q) {
        name = n;
        price = p;
        quantity = q;
    }

    virtual void display() {
        cout << "Name: " << name << endl;
        cout << "Price: " << price << endl;
        cout << "Stock: " << quantity << endl;
    }

    string getName() { return name; }
    float getPrice() { return price; }
    int getQuantity() { return quantity; }

    void reduceStock(int q) {
        quantity -= q;
    }
};

class Tablet : public Medicine {
    string brand;

public:
    Tablet(string n, float p, int q, string b)
        : Medicine(n, p, q), brand(b) {}

    void display() override {
        cout << "\nTablet Details\n";
        cout << "Brand: " << brand << endl;
        Medicine::display();
    }
};

// NEW: Cart Item class to store purchase quantity
class CartItem {
public:
    Medicine* med;
    int qty;

    CartItem(Medicine* m, int q) {
        med = m;
        qty = q;
    }

    float getTotal() {
        return med->getPrice() * qty;
    }

    void display() {
        cout << "\nItem: " << med->getName() << endl;
        cout << "Price: " << med->getPrice() << endl;
        cout << "Quantity Bought: " << qty << endl;
        cout << "Item Total: " << getTotal() << endl;
    }
};

class Billing {
public:
    void generateBill(vector<CartItem> cart) {
        float total = 0;

        cout << "\n--- BILL ---\n";
        for (auto &item : cart) {
            item.display();
            cout << "----------------\n";
            total += item.getTotal();
        }

        cout << "Grand Total: " << total << endl;
    }
};

class PharmacySystem {
    vector<Medicine*> inventory;
    vector<CartItem> cart;

public:
    void addMedicine() {
        string name, brand;
        float price;
        int qty;

        cout << "Enter name: ";
        cin >> name;
        cout << "Enter price: ";
        cin >> price;
        cout << "Enter quantity: ";
        cin >> qty;
        cout << "Enter brand: ";
        cin >> brand;

        inventory.push_back(new Tablet(name, price, qty, brand));
        cout << "Added!\n";
    }

    void showInventory() {
        cout << "\nInventory:\n";
        for (auto m : inventory) {
            m->display();
            cout << "----------------\n";
        }
    }

    void buyMedicine() {
        string name;
        int qty;

        cout << "Enter medicine name: ";
        cin >> name;
        cout << "Enter quantity: ";
        cin >> qty;

        for (auto m : inventory) {
            if (m->getName() == name && m->getQuantity() >= qty) {
                m->reduceStock(qty);
                cart.push_back(CartItem(m, qty)); // store qty properly
                cout << "Added to cart!\n";
                return;
            }
        }

        cout << "Not available!\n";
    }

    void checkout() {
        Billing b;
        b.generateBill(cart);
    }
};

int main() {
    PharmacySystem system;
    int choice;

    do {
        cout << "\n1. Add Medicine\n2. Show Inventory\n3. Buy Medicine\n4. Bill\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: system.addMedicine(); break;
            case 2: system.showInventory(); break;
            case 3: system.buyMedicine(); break;
            case 4: system.checkout(); break;
        }

    } while(choice != 0);

    return 0;
}