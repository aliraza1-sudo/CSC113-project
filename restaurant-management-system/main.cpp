#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX_ITEMS = 100;
const int MAX_ORDERS = 500;
const int MAX_TABLES = 20;
const float TAX_RATE = 0.05;

// =================  MENU DATA STRUCTURE =================
struct MenuItem {
    int id;
    string name;
    string category;
    float price;
};

// ================= ORDER DATA STRUCTURE =================
struct Order {
    int orderId;
    int tableNo;
    int itemId;
    string itemName;
    int quantity;
    float price;
    string status;
};

// =================  FUNCTIONS DECLARATION =================
void showMenu(MenuItem menu[], int menuCount);
void loadMenu(MenuItem menu[], int &menuCount);
void saveMenu(MenuItem menu[], int menuCount);
void addDish(MenuItem menu[], int &menuCount);
void updateDish(MenuItem menu[], int menuCount);
void deleteDish(MenuItem menu[], int &menuCount);
int findDish(MenuItem menu[], int menuCount, int id);
void showSalesHistory();
void adminMenu(MenuItem menu[], int &menuCount, Order orders[], int orderCount);

// ================= PLACE CUSTOMER ORDER =================
void pauseScreen();
void loadOrders(Order orders[], int &orderCount);
void saveOrders(Order orders[], int orderCount);
void placeOrder(MenuItem menu[], int menuCount, Order orders[],
                int &orderCount, int tableNo);
float viewOrder(Order orders[], int orderCount, int tableNo);
void makeBill(Order orders[], int orderCount, int tableNo);
void showPendingOrders(Order orders[], int orderCount);
void markOrderReady(Order orders[], int orderCount);
void showAllOrders(Order orders[], int orderCount);

void customerMenu(MenuItem menu[], int menuCount, Order orders[], int &orderCount);
void kitchenMenu(Order orders[], int orderCount);


// =================  MAIN PROGRAM AND INTEGRATION =================
int main() {
    // Create arrays using dynamic memory
    MenuItem *menu = new MenuItem[MAX_ITEMS];
    Order *orders = new Order[MAX_ORDERS];

    int menuCount = 0;
    int orderCount = 0;

    // Read previous data from files
    loadMenu(menu, menuCount);
    loadOrders(orders, orderCount);  

    // Add some dishes if menu.txt is empty
    if (menuCount == 0) {
        menuCount = 8;

        menu[0].id = 1;
        menu[0].name = "Chicken Biryani";
        menu[0].category = "Main Course";
        menu[0].price = 450;

        menu[1].id = 2;
        menu[1].name = "Chicken Karahi";
        menu[1].category = "Main Course";
        menu[1].price = 1200;

        menu[2].id = 3;
        menu[2].name = "Beef Nihari";
        menu[2].category = "Main Course";
        menu[2].price = 650;

        menu[3].id = 4;
        menu[3].name = "Seekh Kabab";
        menu[3].category = "BBQ";
        menu[3].price = 400;

        menu[4].id = 5;
        menu[4].name = "Naan";
        menu[4].category = "Bread";
        menu[4].price = 40;

        menu[5].id = 6;
        menu[5].name = "Raita";
        menu[5].category = "Sides";
        menu[5].price = 80;

        menu[6].id = 7;
        menu[6].name = "Cold Drink";
        menu[6].category = "Drinks";
        menu[6].price = 120;

        menu[7].id = 8;
        menu[7].name = "Kheer";
        menu[7].category = "Dessert";
        menu[7].price = 200;

        saveMenu(menu, menuCount);
    }

    int choice;
    do {
        cout << "\n===== RESTAURANT SYSTEM =====\n";
        cout << "1. Customer\n";
        cout << "2. Kitchen\n";
        cout << "3. Admin\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(1000, '\n');

        switch (choice) { 
            case 1: {
                customerMenu(menu, menuCount, orders, orderCount);
                break;
            }
            case 2: {
                kitchenMenu(orders, orderCount);
                break;
            }
            case 3: {
                adminMenu(menu, menuCount, orders, orderCount);
                break;
            }
            case 0: {
                cout << "Thank you for using the system.\n";
                break;
            }
            default: {
                cout << "Please enter right choice" << endl;
                break;
            }
        }
    } while (choice != 0);

    // Release allocated memory
    delete[] menu;
    delete[] orders;

    return 0;
}

// ================= SCREEN PAUSE UTILITY =================
void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.get();
}

// ================= FILE HANDLING =================

// ================= MENU FILE READING =================
void loadMenu(MenuItem menu[], int &menuCount) {
    ifstream file("menu.txt");
    string line;

    menuCount = 0;

    while (getline(file, line) && menuCount < MAX_ITEMS) {
        if (line == "") {
            continue;
        }

        stringstream ss(line);
        char comma;

        ss >> menu[menuCount].id >> comma;
        getline(ss, menu[menuCount].name, ',');
        getline(ss, menu[menuCount].category, ',');
        ss >> menu[menuCount].price;

        menuCount++;
    }

    file.close();
}

// ================= MENU FILE SAVING =================
void saveMenu(MenuItem menu[], int menuCount) {
    ofstream file("menu.txt");

    for (int i = 0; i < menuCount; i++) {
        file << menu[i].id << ","
             << menu[i].name << ","
             << menu[i].category << ","
             << menu[i].price << "\n";
    }

    file.close();
}

// ================= ORDER FILE READING =================
void loadOrders(Order orders[], int &orderCount) {
    ifstream file("orders.txt");
    string line;

    orderCount = 0;

    while (getline(file, line) && orderCount < MAX_ORDERS) {
        if (line == "") {
            continue;
        }

        stringstream ss(line);
        char comma;

        ss >> orders[orderCount].orderId >> comma;
        ss >> orders[orderCount].tableNo >> comma;
        ss >> orders[orderCount].itemId >> comma;
        getline(ss, orders[orderCount].itemName, ',');
        ss >> orders[orderCount].quantity >> comma;
        ss >> orders[orderCount].price >> comma;
        getline(ss, orders[orderCount].status);

        orderCount++;
    }

    file.close();
}

// ================= ORDER FILE SAVING =================
void saveOrders(Order orders[], int orderCount) {
    ofstream file("orders.txt");

    for (int i = 0; i < orderCount; i++) {
        file << orders[i].orderId << ","
             << orders[i].tableNo << ","
             << orders[i].itemId << ","
             << orders[i].itemName << ","
             << orders[i].quantity << ","
             << orders[i].price << ","
             << orders[i].status << "\n";
    }

    file.close();
}

// ================= MENU FUNCTIONS =================

// ================= DISPLAY FOOD MENU =================
// Used by both the customer and admin sections.
void showMenu(MenuItem menu[], int menuCount) {
    cout << "\n============================== FOOD MENU ==============================\n";
    cout << left << setw(6) << "ID"
         << setw(28) << "Dish Name"
         << setw(20) << "Category"
         << right << setw(12) << "Price (Rs.)" << endl;
    cout << string(66, '-') << endl;

    for (int i = 0; i < menuCount; i++) {
        cout << left << setw(6) << menu[i].id
             << setw(28) << menu[i].name
             << setw(20) << menu[i].category
             << right << setw(12) << fixed << setprecision(2) << menu[i].price << endl;
    }
    cout << string(66, '=') << endl;
    cout << right;
}

// ================= SEARCH FOR A DISH =================
// Faiq's placeOrder() also calls this function to find the selected dish.
int findDish(MenuItem menu[], int menuCount, int id) {
    for (int i = 0; i < menuCount; i++) {
        if (menu[i].id == id) {
            return i;
        }
    }

    return -1;
}

// ================= ADD A NEW DISH =================
void addDish(MenuItem menu[], int &menuCount) {
    if (menuCount == MAX_ITEMS) {
        cout << "Menu is full.\n";
        return;
    }

    int newId = 1;

    for (int i = 0; i < menuCount; i++) {
        if (menu[i].id >= newId) {
            newId = menu[i].id + 1;
        }
    }

    menu[menuCount].id = newId;

    cout << "Enter dish name: ";
    getline(cin, menu[menuCount].name);

    cout << "Enter category: ";
    getline(cin, menu[menuCount].category);

    cout << "Enter price: ";
    cin >> menu[menuCount].price;
    cin.ignore(1000, '\n');

    menuCount++;

    saveMenu(menu, menuCount);
    cout << "Dish added successfully.\n";
}

// ================= UPDATE AN EXISTING DISH =================
void updateDish(MenuItem menu[], int menuCount) {
    showMenu(menu, menuCount);

    int id;
    cout << "\nEnter dish ID to update: ";
    cin >> id;
    cin.ignore(1000, '\n');

    int index = findDish(menu, menuCount, id);

    if (index == -1) {
        cout << "Dish not found.\n";
        return;
    }

    int choice;
    cout << "1. Change name\n";
    cout << "2. Change category\n";
    cout << "3. Change price\n";
    cout << "Enter choice: ";
    cin >> choice;
    cin.ignore(1000, '\n');

    switch (choice) {
        case 1:
            cout << "Enter new name: ";
            getline(cin, menu[index].name);
            break;

        case 2:
            cout << "Enter new category: ";
            getline(cin, menu[index].category);
            break;

        case 3:
            cout << "Enter new price: ";
            cin >> menu[index].price;
            cin.ignore(1000, '\n');
            break;
    }

    saveMenu(menu, menuCount);
    cout << "Dish updated.\n";
}

// ================= DELETE A DISH =================
void deleteDish(MenuItem menu[], int &menuCount) {
    showMenu(menu, menuCount);

    int id;
    cout << "\nEnter dish ID to delete: ";
    cin >> id;
    cin.ignore(1000, '\n');

    int index = findDish(menu, menuCount, id);

    if (index == -1) {
        cout << "Dish not found.\n";
        return;
    }

    for (int i = index; i < menuCount - 1; i++) {
        menu[i] = menu[i + 1];
    }

    menuCount--;

    saveMenu(menu, menuCount);
    cout << "Dish deleted.\n";
}

// ================= ORDER FUNCTIONS =================

void placeOrder(MenuItem menu[], int menuCount, Order orders[],
                int &orderCount, int tableNo) {
    showMenu(menu, menuCount);

    int dishId;
    int quantity;
    int added = 0;

    cout << "\nEnter 0 as dish ID when finished.\n";

    while (true) {
        cout << "\nEnter dish ID: ";
        cin >> dishId;
        cin.ignore(1000, '\n');

        if (dishId == 0) {
            break;
        }

        if (orderCount >= MAX_ORDERS) {
            cout << "Order storage is full.\n";
            break;
        }

        int index = findDish(menu, menuCount, dishId);

        if (index == -1) {
            cout << "Dish not found.\n";
            continue;
        }

        cout << "Enter quantity: ";
        cin >> quantity;
        cin.ignore(1000, '\n');

        orders[orderCount].orderId = orderCount + 1;
        orders[orderCount].tableNo = tableNo;
        orders[orderCount].itemId = menu[index].id;
        orders[orderCount].itemName = menu[index].name;
        orders[orderCount].quantity = quantity;
        orders[orderCount].price = menu[index].price;
        orders[orderCount].status = "Pending";

        orderCount++;
        added++;

        cout << "Dish added to order.\n";
    }

    if (added > 0) {
        saveOrders(orders, orderCount);
        cout << "Order sent to kitchen.\n";
    }
    else {
        cout << "No dishes were ordered.\n";
    }
}

// ================= DISPLAY CUSTOMER'S ACTIVE ORDER =================
float viewOrder(Order orders[], int orderCount, int tableNo) {
    float subtotal = 0;
    bool found = false;

    cout << "\n=============================== YOUR ORDER ===============================\n";
    cout << left << setw(25) << "Dish Name"
         << right << setw(10) << "Quantity"
         << setw(17) << "Amount (Rs.)"
         << "   " << left << setw(12) << "Status" << endl;
    cout << string(70, '-') << endl;

    for (int i = 0; i < orderCount; i++) {
        if (orders[i].tableNo == tableNo && orders[i].status != "Paid") {
            float amount = orders[i].price * orders[i].quantity;

            cout << left << setw(25) << orders[i].itemName
                 << right << setw(10) << orders[i].quantity
                 << setw(17) << fixed << setprecision(2) << amount
                 << "   " << left << setw(12) << orders[i].status << endl;

            subtotal = subtotal + amount;
            found = true;
        }
    }

    cout << string(70, '-') << endl;

    if (found == false) {
        cout << "No active orders for this table.\n";
    }

    cout << right << setw(52) << "Subtotal (Rs.): "
         << setw(17) << fixed << setprecision(2) << subtotal << endl;
    cout << string(70, '=') << endl;

    return subtotal;
}
// ================= GENERATE BILL AND PROCESS PAYMENT =================
void makeBill(Order orders[], int orderCount, int tableNo) {
    float subtotal = viewOrder(orders, orderCount, tableNo);

    if (subtotal == 0) {
        return;
    }

    float tax = subtotal * TAX_RATE;

    float tipPercent;
    cout << "\nEnter tip percentage: ";
    cin >> tipPercent;
    cin.ignore(1000, '\n');

    float tip = subtotal * tipPercent / 100;
    float total = subtotal + tax + tip;

    int people;
    cout << "Split between how many people? ";
    cin >> people;
    cin.ignore(1000, '\n');

    cout << "\n============================ CUSTOMER BILL ============================\n";
    cout << left << setw(35) << "Description"
         << right << setw(20) << "Amount (Rs.)" << endl;
    cout << string(55, '-') << endl;

    cout << left << setw(35) << "Subtotal"
         << right << setw(20) << fixed << setprecision(2) << subtotal << endl;
    cout << left << setw(35) << "Tax (5%)"
         << right << setw(20) << tax << endl;
    cout << left << setw(35) << "Tip"
         << right << setw(20) << tip << endl;

    cout << string(55, '-') << endl;
    cout << left << setw(35) << "TOTAL"
         << right << setw(20) << total << endl;

    if (people > 1) {
        cout << left << setw(35) << "Amount per person"
             << right << setw(20) << total / people << endl;
    }

    cout << string(55, '=') << endl;

    int payment;
    cout << "\nConfirm payment? (1 = Yes, 0 = No): ";
    cin >> payment;
    cin.ignore(1000, '\n');

    switch (payment) {
        case 1: {
            for (int i = 0; i < orderCount; i++) {
                if (orders[i].tableNo == tableNo && orders[i].status != "Paid") {
                    orders[i].status = "Paid";
                }
            }

            saveOrders(orders, orderCount);

            ofstream billFile("bills.txt", ios::app);
            billFile << tableNo << "," << subtotal << ","
                     << tax << "," << tip << "," << total << "\n";
            billFile.close();

            cout << "\nPayment completed successfully.\n";
            break;
        }

        case 0:
            cout << "\nPayment cancelled.\n";
            break;
    }
}

// ================= KITCHEN FUNCTIONS =================

// ================= DISPLAY PENDING KITCHEN ORDERS =================
void showPendingOrders(Order orders[], int orderCount) {
    bool found = false;

    cout << "\n============================== PENDING ORDERS ==============================\n";
    cout << left << setw(12) << "Order ID"
         << setw(12) << "Table"
         << setw(28) << "Dish Name"
         << right << setw(12) << "Quantity" << endl;
    cout << string(64, '-') << endl;

    for (int i = 0; i < orderCount; i++) {
        if (orders[i].status == "Pending") {
            cout << left << setw(12) << orders[i].orderId
                 << setw(12) << orders[i].tableNo
                 << setw(28) << orders[i].itemName
                 << right << setw(12) << orders[i].quantity << endl;
            found = true;
        }
    }

    if (found == false) {
        cout << "No pending orders.\n";
    }
    cout << string(64, '=') << endl;
    cout << right;
}

// ================= MARK AN ORDER AS READY =================
void markOrderReady(Order orders[], int orderCount) {
    showPendingOrders(orders, orderCount);

    int id;
    cout << "\nEnter order ID to mark ready: ";
    cin >> id;
    cin.ignore(1000, '\n');

    for (int i = 0; i < orderCount; i++) {
        if (orders[i].orderId == id && orders[i].status == "Pending") {
            orders[i].status = "Ready";
            saveOrders(orders, orderCount);
            cout << "Order marked as ready.\n";
            return;
        }
    }

    cout << "Order not found.\n";
}

// ================= DISPLAY ALL ORDERS =================
void showAllOrders(Order orders[], int orderCount) {
    if (orderCount == 0) {
        cout << "No orders yet.\n";
        return;
    }

    cout << "\n================================ ALL ORDERS ================================\n";
    cout << left << setw(12) << "Order ID"
         << setw(10) << "Table"
         << setw(27) << "Dish Name"
         << setw(12) << "Quantity"
         << setw(14) << "Status" << endl;
    cout << string(75, '-') << endl;

    for (int i = 0; i < orderCount; i++) {
        cout << left << setw(12) << orders[i].orderId
             << setw(10) << orders[i].tableNo
             << setw(27) << orders[i].itemName
             << setw(12) << orders[i].quantity
             << setw(14) << orders[i].status << endl;
    }
    cout << string(75, '=') << endl;
}

// ================= SALES HISTORY =================

// ================= DISPLAY SALES HISTORY =================
void showSalesHistory() {
    ifstream file("bills.txt");

    if (!file) {
        cout << "No sales history.\n";
        return;
    }

    string line;
    float totalSales = 0;
    int billCount = 0;

    cout << "\n============================== SALES HISTORY ==============================\n";
    cout << left << setw(12) << "Bill No."
         << setw(14) << "Table"
         << right << setw(18) << "Subtotal"
         << setw(14) << "Tax"
         << setw(14) << "Tip"
         << setw(18) << "Total (Rs.)" << endl;
    cout << string(90, '-') << endl;

    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        stringstream ss(line);
        char comma;
        int tableNo;
        float subtotal, tax, tip, total;

        ss >> tableNo >> comma;
        ss >> subtotal >> comma;
        ss >> tax >> comma;
        ss >> tip >> comma;
        ss >> total;

        billCount++;
        cout << left << setw(12) << billCount
             << setw(14) << tableNo
             << right << setw(18) << fixed << setprecision(2) << subtotal
             << setw(14) << tax
             << setw(14) << tip
             << setw(18) << total << endl;

        totalSales = totalSales + total;
    }

    cout << string(90, '-') << endl;
    cout << left << setw(26) << "Number of bills:" << right << setw(18) << billCount << endl;
    cout << left << setw(26) << "Total sales (Rs.):" << right << setw(18)
         << fixed << setprecision(2) << totalSales << endl;
    cout << string(90, '=') << endl;
    file.close();
}

// ================= CUSTOMER MENU =================

// ================= CUSTOMER MENU AND CUSTOMER FLOW =================
void customerMenu(MenuItem menu[], int menuCount, Order orders[], int &orderCount) {
    int tableNo;

    // Accept only table numbers from 1 to MAX_TABLES (20)
    do {
        cout << "\nEnter table number (1-" << MAX_TABLES << "): ";
        cin >> tableNo;
        cin.ignore(1000, '\n');

        if (tableNo < 1 || tableNo > MAX_TABLES) {
            cout << "Invalid table number. Please enter a number from 1 to "
                 << MAX_TABLES << ".\n";
        }
    } while (tableNo < 1 || tableNo > MAX_TABLES);

    int choice;

    do {
        cout << "\n===== CUSTOMER MENU =====\n";
        cout << "1. View food menu\n";
        cout << "2. Place order\n";
        cout << "3. View my order\n";
        cout << "4. Get bill and pay\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(1000, '\n');

        switch (choice) {
            case 1:
                showMenu(menu, menuCount);
                pauseScreen();
                break;

            case 2:
                placeOrder(menu, menuCount, orders, orderCount, tableNo);
                pauseScreen();
                break;

            case 3:
                viewOrder(orders, orderCount, tableNo);
                pauseScreen();
                break;

            case 4:
                makeBill(orders, orderCount, tableNo);
                pauseScreen();
                break;
        }

    } while (choice != 0);
}

// ================= KITCHEN MENU =================

// ================= KITCHEN MENU AND KITCHEN ACCESS =================
void kitchenMenu(Order orders[], int orderCount) {
    string password;
    int attempts = 0;
    bool accessGranted = false;

    // Allow the kitchen staff only three password attempts
    while (attempts < 3) {
        cout << "\nEnter kitchen password: ";
        getline(cin, password);

        if (password == "kitchen123") {
            accessGranted = true;
            break;
        }
        else {
            attempts++;
            cout << "Incorrect password. Attempts remaining: "
                 << 3 - attempts << endl;
        }
    }

    if (accessGranted == false) {
        cout << "\nAccess denied. Returning to main menu.\n";
        return;
    }

    int choice;

    do {
        cout << "\n===== KITCHEN MENU =====\n";
        cout << "1. View pending orders\n";
        cout << "2. Mark order as ready\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(1000, '\n');

        switch (choice) {
            case 1:
                showPendingOrders(orders, orderCount);
                pauseScreen();
                break;

            case 2:
                markOrderReady(orders, orderCount);
                pauseScreen();
                break;
        }

    } while (choice != 0);
}

// ================= ADMIN MENU =================

// ================= ADMIN LOGIN AND ADMIN MENU =================
void adminMenu(MenuItem menu[], int &menuCount, Order orders[], int orderCount) {
    string password;

    cout << "\nEnter admin password: ";
    getline(cin, password);

    if (password != "admin123") {
        cout << "Incorrect password.\n";
        return;
    }

    int choice;

    do {
        cout << "\n===== ADMIN MENU =====\n";
        cout << "1. View food menu\n";
        cout << "2. Add dish\n";
        cout << "3. Update dish\n";
        cout << "4. Delete dish\n";
        cout << "5. View all orders\n";
        cout << "6. View sales history\n";
        cout << "0. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(1000, '\n');

        switch (choice) {
            case 1:
                showMenu(menu, menuCount);
                pauseScreen();
                break;

            case 2:
                addDish(menu, menuCount);
                pauseScreen();
                break;

            case 3:
                updateDish(menu, menuCount);
                pauseScreen();
                break;

            case 4:
                deleteDish(menu, menuCount);
                pauseScreen();
                break;

            case 5:
                showAllOrders(orders, orderCount);
                pauseScreen();
                break;

            case 6:
                showSalesHistory();
                pauseScreen();
                break;
        }

    } while (choice != 0);
}
