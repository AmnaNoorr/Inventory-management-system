#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

// Product Node Structure
struct ProductNode {
    int id;
    string name;
    int quantity;
    double price;
    int supplierId;
    ProductNode* next;

    ProductNode(int id, string name, int quantity, double price, int supplierId) {
        this->id = id;
        this->name = name;
        this->quantity = quantity;
        this->price = price;
        this->supplierId = supplierId;
        this->next = nullptr;
    }
};

// Supplier Node Structure
struct SupplierNode {
    int id;
    string name;
    string contactInfo;
    SupplierNode* prev;
    SupplierNode* next;

    SupplierNode(int id, string name, string contactInfo) {
        this->id = id;
        this->name = name;
        this->contactInfo = contactInfo;
        this->prev = nullptr;
        this->next = nullptr;
    }
};

// Product Linked List Management
class ProductList {
private:
    ProductNode* head;

public:
    ProductList() {
        head = nullptr;
    }

    void addProduct(int id, string name, int quantity, double price, int supplierId) {
        ProductNode* newProduct = new ProductNode(id, name, quantity, price, supplierId);
        newProduct->next = head;
        head = newProduct;
    }

    ProductNode* searchProductById(int id) {
        ProductNode* current = head;
        while (current) {
            if (current->id == id) return current;
            current = current->next;
        }
        return nullptr;
    }

    void displayProducts() {
        ProductNode* current = head;
        while (current) {
            cout << "ID: " << current->id << ", Name: " << current->name
                 << ", Quantity: " << current->quantity << ", Price: " << current->price
                 << ", Supplier ID: " << current->supplierId << endl;
            current = current->next;
        }
    }

    void saveToFile(const string& filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Error: Could not open file " << filename << endl;
            return;
        }

        ProductNode* current = head;
        while (current) {
            file << current->id << "," << current->name << "," << current->quantity
                 << "," << current->price << "," << current->supplierId << endl;
            current = current->next;
        }
        file.close();
        cout << "Products saved to " << filename << endl;
    }

    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Error: Could not open file " << filename << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string name;
            int id, quantity, supplierId;
            double price;
            char delimiter;

            ss >> id >> delimiter;             // Read ID and skip comma
            getline(ss, name, ',');            // Read Name until the next comma
            ss >> quantity >> delimiter;       // Read Quantity and skip comma
            ss >> price >> delimiter;          // Read Price and skip comma
            ss >> supplierId;                  // Read Supplier ID

            addProduct(id, name, quantity, price, supplierId);
        }
        file.close();
        cout << "Products loaded from file.\n";
    }
};

// Supplier Linked List Management
class SupplierList {
private:
    SupplierNode* head;

public:
    SupplierList() {
        head = nullptr;
    }

    void addSupplier(int id, string name, string contactInfo) {
        SupplierNode* newSupplier = new SupplierNode(id, name, contactInfo);
        newSupplier->next = head;
        if (head) head->prev = newSupplier;
        head = newSupplier;
    }

    void displaySuppliers() {
        SupplierNode* current = head;
        while (current) {
            cout << "ID: " << current->id << ", Name: " << current->name
                 << ", Contact: " << current->contactInfo << endl;
            current = current->next;
        }
    }

    void saveToFile(const string& filename) {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Error: Could not open file " << filename << endl;
            return;
        }

        SupplierNode* current = head;
        while (current) {
            file << current->id << "," << current->name << "," << current->contactInfo << endl;
            current = current->next;
        }
        file.close();
        cout << "Suppliers saved to " << filename << endl;
    }

    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Error: Could not open file " << filename << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string name, contactInfo;
            int id;
            char delimiter;

            ss >> id >> delimiter;             // Read ID and skip comma
            getline(ss, name, ',');            // Read Name until the next comma
            getline(ss, contactInfo, ',');     // Read Contact Info until the next comma

            addSupplier(id, name, contactInfo);
        }
        file.close();
        cout << "Suppliers loaded from file.\n";
    }
};

// Main Menu
void displayMenu() {
    cout << "\n--- Inventory Management System ---\n";
    cout << "1. Add Product\n";
    cout << "2. Add Supplier\n";
    cout << "3. Display Products\n";
    cout << "4. Display Suppliers\n";
    cout << "5. Save Products to File\n";
    cout << "6. Load Products from File\n";
    cout << "7. Save Suppliers to File\n";
    cout << "8. Load Suppliers from File\n";
    cout << "9. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    ProductList productList;
    SupplierList supplierList;
    int choice;

    do {
        displayMenu();
        cin >> choice;

        switch (choice) {
            case 1: {
                int id, quantity, supplierId;
                double price;
                string name;
                cout << "Enter Product ID, Quantity, Price, Supplier ID: ";
                cin >> id >> quantity >> price >> supplierId;
                cin.ignore(); // Ignore leftover newline
                cout << "Enter Product Name: ";
                getline(cin, name); // Read the name with spaces
                productList.addProduct(id, name, quantity, price, supplierId);
                break;
            }
            case 2: {
                int id;
                string name, contactInfo;
                cout << "Enter Supplier ID: ";
                cin >> id;
                cin.ignore(); // Ignore leftover newline
                cout << "Enter Supplier Name: ";
                getline(cin, name); // Read the name with spaces
                cout << "Enter Contact Info: ";
                getline(cin, contactInfo); // Read the contact info with spaces
                supplierList.addSupplier(id, name, contactInfo);
                break;
            }
            case 3:
                productList.displayProducts();
                break;
            case 4:
                supplierList.displaySuppliers();
                break;
            case 5:
                productList.saveToFile("products.txt");
                break;
            case 6:
                productList.loadFromFile("products.txt");
                break;
            case 7:
                supplierList.saveToFile("suppliers.txt");
                break;
            case 8:
                supplierList.loadFromFile("suppliers.txt");
                break;
            case 9:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 9);

    return 0;
}
