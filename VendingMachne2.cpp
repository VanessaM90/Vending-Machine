#include <iostream>
#include <iomanip>
#include <map>
#include <string>

using namespace std;

struct Product {
    string name;
    double price;
    int stock;
};

int main() {

    // Products, prices, and stock levels
    map<char, Product> vendingMachine = {
        {'a', {"Diet Coke", 2.50, 3}},
        {'b', {"Natural Water", 1.80, 2}},
        {'c', {"Apple Juice", 1.80, 1}},
        {'d', {"Chocolate Bar", 1.20, 5}},
        {'e', {"Crisps", 1.00, 0}},   // Example: out of stock
        {'f', {"Gum", 0.60, 4}}
    };

    double moneyInserted;

    cout << "\nInsert money: £";
    cin >> moneyInserted;

    if (cin.fail() || moneyInserted <= 0) {
        cout << "Invalid amount. Exiting...\n";
        return 0;
    }

    char choice;
    bool keepBuying = true;

    while (keepBuying) {

        // Show menu
        cout << "\nAvailable Products:\n";
        cout << left << setw(6) << "Code"
             << setw(20) << "Product"
             << setw(10) << "Price"
             << "Stock\n";

        for (const auto& item : vendingMachine) {
            cout << setw(6) << item.first
                 << setw(20) << item.second.name
                 << "£" << fixed << setprecision(2) << setw(9) << item.second.price
                 << item.second.stock << endl;
        }

        // Ask user for choice
        cout << "\nEnter product code (or x to exit): ";
        cin >> choice;

        if (choice == 'x' || choice == 'X') {
            cout << "Exiting...\n";
            break;
        }

        // Validate choice
        if (vendingMachine.find(choice) == vendingMachine.end()) {
            cout << "Invalid selection.\n";
            continue;
        }

        Product &selected = vendingMachine[choice];

        // Check stock
        if (selected.stock == 0) {
            cout << "Sorry, " << selected.name << " is OUT OF STOCK.\n";
            continue;
        }

        // Check money
        if (moneyInserted < selected.price) {
            cout << "Not enough money. You have £" << moneyInserted
                 << " but " << selected.name << " costs £" << selected.price << endl;
            continue;
        }

        // Dispense product
        cout << "\nDispensing " << selected.name << "...\n";
        selected.stock--;

        // Deduct price
        moneyInserted -= selected.price;

        cout << "Remaining balance: £" << fixed << setprecision(2) << moneyInserted << endl;

        // If no money left, stop
        if (moneyInserted < 0.60) { // cheapest item
            cout << "Not enough money to buy anything else.\n";
            break;
        }

        // Ask if they want another item
        char again;
        cout << "Would you like to buy another item? (y/n): ";
        cin >> again;

        if (again != 'y' && again != 'Y') {
            keepBuying = false;
        }
    }

    // Return change
    cout << "\nReturning change: £" << fixed << setprecision(2) << moneyInserted << endl;
    cout << "Thank you for using the Vending Machine!\n";

    return 0;
}