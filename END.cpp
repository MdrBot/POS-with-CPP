#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <iomanip>
#include <ctime>
using namespace std;

class CafePOS {
private:
    vector<string> Items;
    vector<double> prices;
    vector<int> quantities;
    double total;

public:
    CafePOS() : total(0.0) 
    {
        loadMenuFromFile("menu.csv");
    }

    void loadMenuFromFile(const string& filename) {
        ifstream infile(filename);
        if (!infile.is_open()) {
            cerr << "Error opening menu file!\n";
            return;
        }

        string line, itemName;
        double price;
        while (getline(infile, line)) {
            stringstream ss(line);
            if (getline(ss, itemName, ',') && ss >> price) {
                Items.push_back(itemName);
                prices.push_back(price);
                quantities.push_back(0);
            }
        }
        infile.close();
    }

    void displayMenu() const {
        cout << "\n===== Coffee Menu =====\n";
        for (size_t i = 0; i < Items.size(); ++i) {
            cout << (i + 1) << ". " << Items[i] << " - Rs." << prices[i] << "\n";
        }
        cout << "\n0. Checkout\n";
        cout << "'edit' to modify your cart\n";
    }

    void displayCart() const {
        cout << "\n===== Your Cart =====\n";
        bool empty = true;
        for (size_t i = 0; i < Items.size(); ++i) {
            if (quantities[i] > 0) {
                cout << (i + 1) << ". " << Items[i] << " x" << quantities[i]
                     << " - Rs." << (prices[i] * quantities[i]) << "\n";
                empty = false;
            }
        }
        if (empty) cout << "Cart is empty.\n";
        cout << "Current total: Rs." << fixed << setprecision(2) << total << "\n";
    }

    void processOrders() {
        string input;
        while (true) {
            displayMenu();
            displayCart();
            cout << "\nEnter your order (item number or 'edit'): ";
            cin >> input;

            if (input == "edit") {
                editCart();
            } else {
                try {
                    int choice = stoi(input);
                    if (choice == 0) {
                        break;  // checkout
                    } else if (choice >= 1 && static_cast<size_t>(choice) <= Items.size()) {
                        int qty;
                        cout << "Enter quantity for " << Items[choice - 1] << ": ";
                        cin >> qty;
                        if (qty > 0) {
                            quantities[choice - 1] += qty;
                            total += prices[choice - 1] * qty;
                            cout << qty << " x " << Items[choice - 1]
                                 << " added. Current total: Rs." << total << "\n";
                        } else {
                            cout << "Invalid quantity.\n";
                        }
                    } else {
                        cout << "Invalid item number.\n";
                    }
                } catch (exception& e) {
                    cout << "Invalid input. Please enter a number or 'edit'.\n";
                }
            }
        }
    }

    void editCart() {
        int option;
        displayCart();
        cout << "\nEdit Cart Options:\n";
        cout << "1. Remove an item\n";
        cout << "2. Change quantity of an item\n";
        cout << "0. Go back to menu\n";
        cout << "Choose an option: ";
        cin >> option;

        if (option == 1) {
            removeItem();
        } else if (option == 2) {
            changeQuantity();
        } else if (option != 0) {
            cout << "Invalid choice.\n";
        }
    }

    void removeItem() {
        int itemNum;
        cout << "\nEnter item number to remove: ";
        cin >> itemNum;

        if (itemNum >= 1 && static_cast<size_t>(itemNum) <= Items.size()) {
            if (quantities[itemNum - 1] > 0) {
                total -= prices[itemNum - 1] * quantities[itemNum - 1];
                quantities[itemNum - 1] = 0;
                cout << Items[itemNum - 1] << " removed from cart.\n";
            } else {
                cout << "Item not in cart.\n";
            }
        } else {
            cout << "Invalid item number.\n";
        }
    }

    void changeQuantity() {
        int itemNum, newQty;
        cout << "\nEnter item number to change quantity: ";
        cin >> itemNum;

        if (itemNum >= 1 && static_cast<size_t>(itemNum) <= Items.size()) {
            cout << "Enter new quantity for " << Items[itemNum - 1] << ": ";
            cin >> newQty;

            if (newQty >= 0) {
                total -= prices[itemNum - 1] * quantities[itemNum - 1]; // subtract old
                quantities[itemNum - 1] = newQty;
                total += prices[itemNum - 1] * newQty; // add new
                cout << "Quantity updated.\n";
            } else {
                cout << "Invalid quantity.\n";
            }
        } else {
            cout << "Invalid item number.\n";
        }
    }

    void printReceipt() const {
        ofstream receipt("receipt.txt", ios::app);  // Append mode
        if (!receipt) {
            cerr << "Error writing receipt to file.\n";
            return;
        }

        time_t now = time(0);
        string dt = ctime(&now);

        cout << fixed << setprecision(2);
        receipt << fixed << setprecision(2);

        cout << "\n===== Receipt =====\n";
        receipt << "\n===== Receipt =====\n";
        receipt << "Time: " << dt << "\n";

        for (size_t i = 0; i < Items.size(); ++i) {
            if (quantities[i] > 0) {
                ostringstream formattedLine;
                formattedLine << Items[i] << " x" << quantities[i]
                              << " - Rs." << (prices[i] * quantities[i]);
                string line = formattedLine.str();
                cout << line << "\n";
                receipt << line << "\n";
            }
        }

        cout << "Total: Rs." << total << "\n";
        receipt << "Total: Rs." << total << "\n";

        receipt.close();
        cout << "Receipt saved to Database.\n";
    }
};

int main() {
    CafePOS pos;
    pos.processOrders();
    pos.printReceipt();
    return 0;
}