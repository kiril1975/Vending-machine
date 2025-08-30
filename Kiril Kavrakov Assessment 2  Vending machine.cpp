#include <iostream>
#include <vector>
#include <iomanip>
#include <map>

using namespace std;

// Product class to hold item details
class Product {
public:
    string name;
    string category;
    double price;
    int stock;

    Product(string n, string c, double p, int s) : name(n), category(c), price(p), stock(s) {}
};

// VendingMachine class to encapsulate all operations
class VendingMachine {
private:
    vector<Product> products;
    map<int, int> productCodeMap; // Maps code to product index

public:
    VendingMachine() {
        // Sample products
        addProduct("Coca-Cola", "Cold Drink", 1.50, 10);
        addProduct("Pepsi", "Cold Drink", 1.50, 8);
        addProduct("Coffee", "Hot Drink", 2.00, 5);
        addProduct("Tea", "Hot Drink", 1.80, 5);
        addProduct("KitKat", "Chocolate", 1.20, 7);
        addProduct("Biscuits", "Snack", 1.00, 6);
    }

    void addProduct(string name, string category, double price, int stock) {
        int code = products.size() + 1;
        products.push_back(Product(name, category, price, stock));
        productCodeMap[code] = code - 1;
    }

    void showMenu() {
        cout << "====== VENDING MACHINE MENU ======" << endl;
        string currentCategory = "";
        for (size_t i = 0; i < products.size(); i++) {
            Product& p = products[i];
            if (p.category != currentCategory) {
                currentCategory = p.category;
                cout << "\n-- " << currentCategory << " --" << endl;
            }
            cout << "[" << i + 1 << "] " << setw(10) << left << p.name
                 << " - £" << fixed << setprecision(2) << p.price
                 << " (" << p.stock << " in stock)" << endl;
        }
        cout << "==================================" << endl;
    }

    void startTransaction() {
        double userMoney = 0.0;
        int code;

        cout << "\nEnter money: £";
        cin >> userMoney;

        if (cin.fail() || userMoney <= 0) {
            cout << "Invalid amount. Transaction cancelled.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        while (true) {
            showMenu();
            cout << "Enter the product code (0 to cancel): ";
            cin >> code;

            if (code == 0) {
                cout << "Transaction cancelled. Returning £" << userMoney << endl;
                break;
            }

            if (productCodeMap.find(code) == productCodeMap.end()) {
                cout << "Invalid code. Try again.\n";
                continue;
            }

            Product& selected = products[productCodeMap[code]];

            if (selected.stock <= 0) {
                cout << "Sorry, " << selected.name << " is out of stock.\n";
                continue;
            }

            if (userMoney < selected.price) {
                cout << "Insufficient funds. " << selected.name << " costs £" << selected.price << ".\n";
                continue;
            }

            selected.stock--;
            userMoney -= selected.price;

            cout << "\nDispensing " << selected.name << "..." << endl;
            cout << "You have £" << fixed << setprecision(2) << userMoney << " remaining.\n";

            // Suggestion system
            if (selected.name == "Coffee" || selected.name == "Tea") {
                cout << "Would you like some biscuits with your " << selected.name << "? :)\n";
            }

            char choice;
            cout << "Would you like to buy another item? (y/n): ";
            cin >> choice;
            if (tolower(choice) != 'y') break;
        }

        cout << "Returning change: £" << fixed << setprecision(2) << userMoney << "\n";
        cout << "Thank you for using the vending machine!\n";
    }
};

int main() {
    VendingMachine vm;
    vm.startTransaction();
    return 0;
}