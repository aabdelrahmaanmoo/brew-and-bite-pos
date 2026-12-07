// Brew & Bite Cafe POS
#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cstdlib>
using namespace std;

// Constants
const double VAT_RATE = 0.14;
const double SERVICE_RATE = 0.12;
const double CARD_FEE_RATE = 0.01;
const double DELIVERY_FEE = 25.0;
const double COMBO_DISCOUNT = 10.0;
const double DELIVERY_MIN = 100.0;
const double STUDENT_RATE = 0.15;
const double HAPPY_HOUR_RATE = 0.20;
const double MAX_PRICE_CHANGE = 0.30;

const int HAPPY_START = 15;
const int HAPPY_END = 17;
const int SILVER_POINTS = 200;
const int GOLD_POINTS = 500;
const int REORDER_LEVEL = 5;
const int MAX_QTY = 20;
const int MAX_LINES = 10;
const int TYPES = 3;
const int METHODS = 3;
const int DAYS = 7;

const string DAY_NAMES[DAYS] = {"Sat", "Sun", "Mon", "Tue", "Wed", "Thu", "Fri"};

// Types-
enum class Category { Drink, Food, Dessert };
enum class Size { Small, Medium, Large };
enum class OrderType { DineIn, Takeaway, Delivery };
enum class Payment { Cash, Card, Wallet };
enum class Tier { Regular, Silver, Gold };

enum class MenuOption 
{
    Exit = 0,
    ShowMenu,
    NewOrder,
    AddItem,
    Restock,
    ChangePrice,
    AddCustomer,
    ShowCustomers,
    CloseDay,
    WeeklyReport
};

// Names & labels
string categoryName(Category c)
{
    switch (c) {
        case Category::Drink: return "Drink";
        case Category::Food: return "Food";
        case Category::Dessert: return "Dessert";
    }
    return "?";
}

string sizeName(Size s)
{
    switch (s)
    {
        case Size::Small: return "S";
        case Size::Medium: return "M";
        case Size::Large: return "L";
    }
    return "?";
}

string orderTypeName(OrderType t)
{
    switch (t)
    {
        case OrderType::DineIn: return "Dine in";
        case OrderType::Takeaway: return "Takeaway";
        case OrderType::Delivery: return "Delivery";
    }
    return "?";
}

string paymentName(Payment p)
{
    switch (p)
    {
        case Payment::Cash: return "Cash";
        case Payment::Card: return "Card";
        case Payment::Wallet: return "Wallet";
    }
    return "?";
}

string tierName(Tier t)
{
    switch (t) 
    {
        case Tier::Regular: return "Regular";
        case Tier::Silver: return "Silver";
        case Tier::Gold: return "Gold";
    }
    return "?";
}

// Input

void clearLine() 
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt, int minV, int maxV) 
{
    int v;
    while (true) 
    {
        cout << prompt;
        if (cin >> v && v >= minV && v <= maxV)
            return v;
        if (cin.eof())
            exit(0);
        cout << "  Invalid input, enter a number from " << minV << " to " << maxV << ".\n";
        clearLine();
    }
}

double readDouble(const string& prompt, double minV)
{
    double v;
    while (true) 
    {
        cout << prompt;
        if (cin >> v && v >= minV)
            return v;
        if (cin.eof())
            exit(0);
        cout << "  Invalid input, enter a number >= " << minV << ".\n";
        clearLine();
    }
}

bool readYesNo(const string& prompt) 
{
    char c;
    while (true) 
    {
        cout << prompt;
        if (!(cin >> c))
            exit(0);
        if (c == 'y' || c == 'Y')
            return true;
        if (c == 'n' || c == 'N')
            return false;
        cout << "  Please enter y or n.\n";
        clearLine();
    }
}

string readName(const string& prompt) 
{
    string s;
    clearLine();
    while (true) 
    {
        cout << prompt;
        if (!getline(cin, s))
            exit(0);
        if (!s.empty())
            return s;
        cout << "  Name cannot be empty.\n";
    }
}

// Menu & stock
int* findStock(int* stock, int count, int id) 
{
    if (id < 1 || id > count)
        return nullptr;
    return stock + (id - 1);
}

double* findPrice(double* prices, int count, int id) 
{
    if (id < 1 || id > count)
        return nullptr;
    return &prices[id - 1];
}

void restock(int &itemStock, int qty) { itemStock += qty; }

void sellItem(int &itemStock, int qty) { itemStock -= qty; }

void growMenu(string *&names, double *&prices, int *&stock, Category *&cats, int **sales, int count, int &capacity)
{
    int newCap = capacity * 2;
    string *n2 = new string[newCap];
    double* p2 = new double[newCap];
    int* s2 = new int[newCap];
    Category *c2 = new Category[newCap];

    for (int i = 0; i < count; ++i) 
    {
        n2[i] = names[i];
        p2[i] = prices[i];
        s2[i] = stock[i];
        c2[i] = cats[i];
    }
    delete[] names;
    delete[] prices;
    delete[] stock;
    delete[] cats;
    names = n2;
    prices = p2;
    stock = s2;
    cats = c2;

    for (int d = 0; d < DAYS; ++d) 
    {
        int *row = new int[newCap]();
        for (int i = 0; i < count; ++i)
            row[i] = sales[d][i];
        delete[] sales[d];
        sales[d] = row;
    }
    capacity = newCap;
    cout << "  (menu capacity grown to " << capacity << ")\n";
}

void addItem(string *&names, double *&prices, int *&stock, Category *&cats, int **sales, int &count, int &capacity, const string &name, double price, Category c, int qty)
{
    if (count == capacity)
        growMenu(names, prices, stock, cats, sales, count, capacity);
    names[count] = name;
    prices[count] = price;
    stock[count] = qty;
    cats[count] = c;
    ++count;
}

void showMenu(const string *names, const double *prices, const int *stock, const Category *cats, int count)
{
    cout << left << setw(4) << "ID" << setw(14) << "Name" << setw(9) << "Category" << right << setw(9) << "Price" << setw(7) << "Stock" << "\n";
    for (int i = 0; i < count; ++i)
    {
        cout << left << setw(4) << i + 1 << setw(14) << names[i] << setw(9)
             << categoryName(cats[i]) << right << setw(9) << prices[i]
             << setw(7) << stock[i];
        if (stock[i] == 0)
            cout << "  OUT";
        else if (stock[i] <= REORDER_LEVEL)
            cout << "  LOW";
        cout << "\n";
    }
}

void changePrice(const string *names, double *prices, int count)
{
    int id = readInt("Item ID: ", 1, 100000);
    double *p = findPrice(prices, count, id);
    if (p == nullptr)
    {
        cout << "Item not found.\n";
        return;
    }
    double newPrice = readDouble("New price: ", 0.01);
    double change = (newPrice - *p) / *p;
    if (change < 0)
        change = -change;
    if (change > MAX_PRICE_CHANGE && !readYesNo("  Change is more than 30%. Are you sure? (y/n): "))
    {
        cout << "Price not changed.\n";
        return;
    }
    cout << names[id - 1] << ": " << *p << " -> " << newPrice << "\n";
    *p = newPrice;
}

// Customers & loyalty
Tier tierOf(int points) 
{
    if (points >= GOLD_POINTS) return Tier::Gold;
    if (points >= SILVER_POINTS) return Tier::Silver;
    return Tier::Regular;
}

double tierDiscountRate(Tier t)
{
    switch (t) 
    {
        case Tier::Regular: return 0.0;
        case Tier::Silver: return 0.05;
        case Tier::Gold: return 0.10;
    }
    return 0.0;
}

void addCustomer(string *&custNames, int *&custPoints, int &count, int &capacity, const string &name, int points)
{
    if (count == capacity) 
    {
        int newCap = capacity * 2;
        string* n2 = new string[newCap];
        int* p2 = new int[newCap];

        for (int i = 0; i < count; ++i) 
        {
            n2[i] = custNames[i];
            p2[i] = custPoints[i];
        }

        delete[] custNames;
        delete[] custPoints;
        custNames = n2;
        custPoints = p2;
        capacity = newCap;
    }
    custNames[count] = name;
    custPoints[count] = points;
    ++count;
}

void showCustomers(const string* custNames, const int* custPoints, int count) 
{
    cout << left << setw(4) << "ID" << setw(14) << "Name" << right << setw(8) << "Points" << "  Tier\n";
    for (int i = 0; i < count; ++i)
        cout << left << setw(4) << i + 1 << setw(14) << custNames[i] << right << setw(8) << custPoints[i] << "  " << tierName(tierOf(custPoints[i])) << "\n";
}

// Order helpers
double sizeFactor(Size s) 
{
    switch (s) 
    {
        case Size::Small: return 1.0;
        case Size::Medium: return 1.25;
        case Size::Large: return 1.5;
    }
    return 1.0;
}

void applyDiscount(double& amount, double discount) 
{
    amount -= discount;
}

double calcServiceCharge(double amount) 
{
    return amount * SERVICE_RATE;
}

double calcVAT(double amount) 
{
    return amount * VAT_RATE;
}

bool payWithCash(double total, double& change) 
{
    double paid = readDouble("Cash received: ", 0);
    if (paid < total) 
    {
        cout << "  Not enough, " << total - paid << " EGP missing.\n";
        return false;
    }
    change = paid - total;
    return true;
}

int digitSum(int n) 
{
    if (n < 10) return n;
    return n % 10 + digitSum(n / 10);
}

int checkDigit(int receiptNo) 
{
    return digitSum(receiptNo) % 10;
}

void freeCart(int* ids, int* qty, Size* sizes, double* totals) 
{
    delete[] ids;
    delete[] qty;
    delete[] sizes;
    delete[] totals;
}

// Orders
void newOrder(const string* names, const double* prices, int* stock, const Category* cats, int itemCount, const string* custNames, int* custPoints, int custCount, int** sales, int day, int* ordersByType, double* revenueByPayment, int& receiptNo) 
{
    if (itemCount == 0) 
    {
        cout << "Menu is empty.\n";
        return;
    }

    // Order details
    OrderType type = static_cast<OrderType>(readInt("Order type (0-Dine in 1-Takeaway 2-Delivery): ", 0, 2));
    int custId = readInt("Customer ID (0 = guest): ", 0, custCount);
    int* points = nullptr;
    if (custId > 0) 
    {
        points = &custPoints[custId - 1];
        cout << "  " << custNames[custId - 1] << " | " << tierName(tierOf(*points)) << " | " << *points << " pts\n";
    }

    // Build cart
    int lines = readInt("How many different items? ", 1, MAX_LINES);
    int* cartIds = new int[lines];
    int* cartQty = new int[lines];
    Size* cartSizes = new Size[lines];
    double* lineTotals = new double[lines];

    for (int i = 0; i < lines; ++i) 
    {
        bool valid = false;
        while (!valid) 
        {
            int id = readInt("Item ID: ", 1, 100000);
            int* itemStock = findStock(stock, itemCount, id);
            if (itemStock == nullptr) 
            {
                cout << "  -> Item not found, try again.\n";
                continue;
            }
            int idx = id - 1;
            Size size = Size::Small;
            if (cats[idx] == Category::Drink)
                size = static_cast<Size>(readInt("Size (0-S 1-M 2-L): ", 0, 2));

            int qty = readInt("Qty: ", 1, MAX_QTY);
            int reserved = 0;
            for (int j = 0; j < i; ++j)
                if (cartIds[j] == id) reserved += cartQty[j];
            if (qty + reserved > *itemStock) 
            {
                cout << "  -> Not enough stock (available " << *itemStock - reserved << ").\n";
                continue;
            }
            cartIds[i] = id;
            cartQty[i] = qty;
            cartSizes[i] = size;
            lineTotals[i] = prices[idx] * sizeFactor(size) * qty;
            cout << "  -> " << names[idx] << " x" << qty << " = " << lineTotals[i] << "\n";
            valid = true;
        }
    }

    // Cart totals
    double subtotal = 0;
    double drinksTotal = 0;
    int drinkUnits = 0;
    int dessertUnits = 0;
    for (int i = 0; i < lines; ++i) 
    {
        subtotal += lineTotals[i];
        Category c = cats[cartIds[i] - 1];
        if (c == Category::Drink) 
        {
            drinksTotal += lineTotals[i];
            drinkUnits += cartQty[i];
        } 
        else if (c == Category::Dessert) 
        {
            dessertUnits += cartQty[i];
        }
    }

    if (type == OrderType::Delivery && subtotal < DELIVERY_MIN) 
    {
        cout << "  Delivery needs at least " << DELIVERY_MIN << " EGP (subtotal " << subtotal << ").\n";
        if (readYesNo("  Switch to Takeaway? (y/n): "))
        {
            type = OrderType::Takeaway;
        } 
        else 
        {
            cout << "Order cancelled.\n";
            freeCart(cartIds, cartQty, cartSizes, lineTotals);
            return;
        }
    }

    // Discounts and fees
    double amount = subtotal;
    int combos = drinkUnits < dessertUnits ? drinkUnits : dessertUnits;
    double comboOff = combos * COMBO_DISCOUNT;
    if (comboOff > amount) comboOff = amount;
    applyDiscount(amount, comboOff);

    double discount = 0;
    string reason = "none";
    if (points != nullptr) 
    {
        Tier t = tierOf(*points);
        if (amount * tierDiscountRate(t) > discount) 
        {
            discount = amount * tierDiscountRate(t);
            reason = tierName(t) + " member";
        }
    }
    if (readYesNo("Student card? (y/n): ") && amount * STUDENT_RATE > discount) 
    {
        discount = amount * STUDENT_RATE;
        reason = "student 15%";
    }
    int hour = readInt("Hour (0-23): ", 0, 23);
    if (hour >= HAPPY_START && hour <= HAPPY_END && drinksTotal * HAPPY_HOUR_RATE > discount) 
    {
        discount = drinksTotal * HAPPY_HOUR_RATE;
        reason = "happy hour 20% drinks";
    }
    applyDiscount(amount, discount);

    double service = (type == OrderType::DineIn) ? calcServiceCharge(amount) : 0;
    amount += service;
    double vat = calcVAT(amount);
    amount += vat;
    double delivery = (type == OrderType::Delivery) ? DELIVERY_FEE : 0;
    amount += delivery;

    cout << "\nSubtotal:     " << setw(10) << subtotal << "\n"
         << "Combo x" << combos << ":     -" << setw(9) << comboOff << "\n"
         << "Discount:     -" << setw(9) << discount
         << "  (" << reason << ")\n"
         << "Service 12%:  " << setw(10) << service << "\n"
         << "VAT 14%:      " << setw(10) << vat << "\n"
         << "Delivery fee: " << setw(10) << delivery << "\n"
         << "TOTAL:        " << setw(10) << amount << "\n";

    if (!readYesNo("Confirm order? (y/n): ")) 
    {
        cout << "Order cancelled. Nothing was charged.\n";
        freeCart(cartIds, cartQty, cartSizes, lineTotals);
        return;
    }

    // Payment
    Payment method = static_cast<Payment>(
        readInt("Payment (0-Cash 1-Card 2-Wallet): ", 0, 2));
    double change = 0;
    switch (method) 
    {
        case Payment::Cash:
            while (!payWithCash(amount, change)) { }
            cout << "Change: " << change << "\n";
            break;
        case Payment::Card: 
        {
            double fee = amount * CARD_FEE_RATE;
            amount += fee;
            cout << "Card fee 1%: " << fee << " -> charged " << amount << "\n";
            break;
        }
        case Payment::Wallet:
            cout << "Wallet payment: double points!\n";
            break;
    }

    // Save order
    for (int i = 0; i < lines; ++i) 
    {
        int idx = cartIds[i] - 1;
        int& itemStock = stock[idx];
        sellItem(itemStock, cartQty[i]);
        sales[day][idx] += cartQty[i];
        if (itemStock <= REORDER_LEVEL)
            cout << "  ! LOW STOCK: " << names[idx] << " (" << itemStock << " left)\n";
    }
    ordersByType[static_cast<int>(type)]++;
    revenueByPayment[static_cast<int>(method)] += amount;

    // Loyalty points
    int earned = 0;
    if (points != nullptr) 
    {
        earned = static_cast<int>(amount / 10);
        if (method == Payment::Wallet) earned *= 2;
        Tier before = tierOf(*points);
        *points += earned;
        if (tierOf(*points) != before)
            cout << "  * Upgraded to " << tierName(tierOf(*points)) << "!\n";
    }

    // Receipt
    cout << "\n------ RECEIPT #" << receiptNo << "-"
         << checkDigit(receiptNo) << " ------\n"
         << DAY_NAMES[day] << " | " << orderTypeName(type)
         << " | " << paymentName(method) << "\n";
    const double* p = lineTotals;
    for (int i = 0; i < lines; ++i, ++p) 
    {
        int idx = cartIds[i] - 1;
        string label = names[idx];
        if (cats[idx] == Category::Drink)
            label += " (" + sizeName(cartSizes[i]) + ")";
        cout << left << setw(18) << label << " x" << setw(4) << cartQty[i]
             << right << setw(10) << *p << "\n";
    }
    cout << "Paid: " << amount;
    if (method == Payment::Cash) cout << " | Change: " << change;
    cout << "\n";
    if (points != nullptr)
        cout << "Points earned: " << earned << " | Balance: " << *points << "\n";
    cout << "--------------------------------\n";
    ++receiptNo;

    freeCart(cartIds, cartQty, cartSizes, lineTotals);
}

// Reports
void closeDay(const string* names, const int* stock, int itemCount, int** sales, int& day, int* ordersByType, double* revenueByPayment, double& openingCash) 
{
    int totalOrders = 0;
    double totalRevenue = 0;
    for (int t = 0; t < TYPES; ++t) totalOrders += ordersByType[t];
    for (int m = 0; m < METHODS; ++m) totalRevenue += revenueByPayment[m];

    cout << "\n===== CLOSING REPORT: " << DAY_NAMES[day] << " =====\n";
    cout << "Orders: " << totalOrders << "\n";
    for (int t = 0; t < TYPES; ++t)
        cout << "  " << left << setw(10)
             << orderTypeName(static_cast<OrderType>(t))
             << right << setw(5) << ordersByType[t] << "\n";
    cout << "Revenue: " << totalRevenue << "\n";
    for (int m = 0; m < METHODS; ++m)
        cout << "  " << left << setw(10)
             << paymentName(static_cast<Payment>(m))
             << right << setw(10) << revenueByPayment[m] << "\n";
    if (totalOrders > 0)
        cout << "Average order: " << totalRevenue / totalOrders << "\n";

    double expected = openingCash
        + revenueByPayment[static_cast<int>(Payment::Cash)];
    cout << "Expected cash in drawer: " << expected << "\n";
    double counted = readDouble("Cash counted: ", 0);
    double diff = counted - expected;
    if (diff > 0.005) cout << "  Drawer OVER by " << diff << "\n";
    else if (diff < -0.005) cout << "  Drawer SHORT by " << -diff << "\n";
    else cout << "  Drawer balanced.\n";

    int best = -1, bestUnits = 0;
    for (int i = 0; i < itemCount; ++i)
        if (sales[day][i] > bestUnits) {
            bestUnits = sales[day][i];
            best = i;
        }
    if (best != -1)
        cout << "Best seller today: " << names[best]
             << " (" << bestUnits << " units)\n";
    else
        cout << "No items sold today.\n";

    cout << "Reorder list:\n";
    bool any = false;
    for (int i = 0; i < itemCount; ++i)
        if (stock[i] <= REORDER_LEVEL) {
            cout << "  - " << names[i] << " (" << stock[i] << ")\n";
            any = true;
        }
    if (!any) cout << "  (nothing)\n";

    for (int t = 0; t < TYPES; ++t) ordersByType[t] = 0;
    for (int m = 0; m < METHODS; ++m) revenueByPayment[m] = 0;
    day = (day + 1) % DAYS;
    openingCash = readDouble("Opening cash for " + DAY_NAMES[day] + ": ", 0);
}

void weeklyReport(const string* names, int** sales, int count) {
    int worstDay = 0, worstTotal = -1;
    for (int d = 0; d < DAYS; ++d) {
        int dayTotal = 0;
        for (int i = 0; i < count; ++i) dayTotal += sales[d][i];
        cout << DAY_NAMES[d] << ": " << dayTotal << " units\n";
        if (worstTotal == -1 || dayTotal < worstTotal) {
            worstTotal = dayTotal;
            worstDay = d;
        }
    }
    int best = 0, bestTotal = -1;
    for (int i = 0; i < count; ++i) {
        int itemTotal = 0;
        for (int d = 0; d < DAYS; ++d) itemTotal += sales[d][i];
        if (itemTotal > bestTotal) {
            bestTotal = itemTotal;
            best = i;
        }
    }
    if (count > 0)
        cout << "Best seller of the week: " << names[best]
             << " (" << bestTotal << " units)\n";
    cout << "Weakest day: " << DAY_NAMES[worstDay]
         << " (" << worstTotal << " units)\n";

    cout << "Top 3 sellers:\n";
    int top[3] = {-1, -1, -1};
    int topCount = count < 3 ? count : 3;
    for (int rank = 0; rank < topCount; ++rank) {
        int chosen = -1, chosenTotal = -1;
        for (int i = 0; i < count; ++i) {
            bool used = false;
            for (int j = 0; j < rank; ++j)
                if (top[j] == i) used = true;
            if (used) continue;
            int total = 0;
            for (int d = 0; d < DAYS; ++d) total += sales[d][i];
            if (chosen == -1 || total > chosenTotal) {
                chosen = i;
                chosenTotal = total;
            }
        }
        top[rank] = chosen;
        if (chosen != -1)
            cout << "  " << rank + 1 << ") " << names[chosen]
                 << " (" << chosenTotal << (chosenTotal == 1 ? " unit)\n" : " units)\n");
    }
}

// Screen & main
void printMainMenu(int day) {
    cout << "\n=== Brew & Bite POS  |  " << DAY_NAMES[day] << " ===\n"
         << "1) Show menu      2) New order       3) Add item\n"
         << "4) Restock        5) Change price    6) Add customer\n"
         << "7) Customers      8) Close day       9) Weekly report\n"
         << "0) Exit\n";
}

int main() {
    cout << fixed << setprecision(2);
    cout << "=== Brew & Bite POS ===\n";

    int capacity = 5, itemCount = 0;

    string* names = new string[capacity];
    double* prices = new double[capacity];
    int* stock = new int[capacity];
    Category* cats = new Category[capacity];

    int** weeklySales = new int*[DAYS];

    for (int d = 0; d < DAYS; ++d)
        weeklySales[d] = new int[capacity]();

    addItem(names, prices, stock, cats, weeklySales, itemCount, capacity,
            "Latte", 37.5, Category::Drink, 50);
    addItem(names, prices, stock, cats, weeklySales, itemCount, capacity,
            "Espresso", 30, Category::Drink, 50);
    addItem(names, prices, stock, cats, weeklySales, itemCount, capacity,
            "Croissant", 40, Category::Food, 20);
    addItem(names, prices, stock, cats, weeklySales, itemCount, capacity,
            "Cheesecake", 65, Category::Dessert, 8);
    addItem(names, prices, stock, cats, weeklySales, itemCount, capacity,
            "Water", 10, Category::Drink, 100);

    int custCapacity = 3, custCount = 0;
    string* custNames = new string[custCapacity];
    int* custPoints = new int[custCapacity];
    addCustomer(custNames, custPoints, custCount, custCapacity, "Ahmed", 120);
    addCustomer(custNames, custPoints, custCount, custCapacity, "Mona", 250);
    addCustomer(custNames, custPoints, custCount, custCapacity, "Omar", 600);

    int ordersByType[TYPES] = {0};
    double revenueByPayment[METHODS] = {0};
    int receiptNo = 1001;

    cout << "=== Open shift ===\n";
    int day = readInt("Day (1=Sat ... 7=Fri): ", 1, DAYS) - 1;
    double openingCash = readDouble("Opening cash: ", 0);
    cout << "Shift opened: " << DAY_NAMES[day]
         << " with " << openingCash << " EGP\n";

    MenuOption choice;
    do {
        printMainMenu(day);
        choice = static_cast<MenuOption>(readInt("> ", 0, 9));
        switch (choice) {
            case MenuOption::ShowMenu:
                showMenu(names, prices, stock, cats, itemCount);
                break;
            case MenuOption::NewOrder:
                newOrder(names, prices, stock, cats, itemCount,
                         custNames, custPoints, custCount, weeklySales,
                         day, ordersByType, revenueByPayment, receiptNo);
                break;
            case MenuOption::AddItem: {
                string name = readName("Name: ");
                double price = readDouble("Price: ", 0.01);
                Category c = static_cast<Category>(
                    readInt("Category (0-Drink 1-Food 2-Dessert): ", 0, 2));
                int qty = readInt("Starting stock: ", 0, 100000);
                addItem(names, prices, stock, cats, weeklySales,
                        itemCount, capacity, name, price, c, qty);
                cout << "Added as ID " << itemCount << ".\n";
                break;
            }
            case MenuOption::Restock: {
                int id = readInt("Item ID: ", 1, 100000);
                int* p = findStock(stock, itemCount, id);
                if (p == nullptr) {
                    cout << "Item not found.\n";
                    break;
                }
                int qty = readInt("Quantity received: ", 1, 100000);
                restock(*p, qty);
                cout << names[id - 1] << " stock is now " << *p << ".\n";
                break;
            }
            case MenuOption::ChangePrice:
                changePrice(names, prices, itemCount);
                break;
            case MenuOption::AddCustomer: {
                string name = readName("Customer name: ");
                addCustomer(custNames, custPoints, custCount,
                            custCapacity, name, 0);
                cout << "Customer ID " << custCount << " created.\n";
                break;
            }
            case MenuOption::ShowCustomers:
                showCustomers(custNames, custPoints, custCount);
                break;
            case MenuOption::CloseDay:
                closeDay(names, stock, itemCount, weeklySales, day,
                         ordersByType, revenueByPayment, openingCash);
                break;
            case MenuOption::WeeklyReport:
                weeklyReport(names, weeklySales, itemCount);
                break;
            case MenuOption::Exit: {
                int open = 0;
                for (int t = 0; t < TYPES; ++t) open += ordersByType[t];
                if (open > 0 && !readYesNo("Day not closed (" +
                        to_string(open) + " orders). Exit anyway? (y/n): ")) {
                    choice = MenuOption::ShowMenu;
                } else {
                    cout << "Goodbye!\n";
                }
                break;
            }
        }
    } while (choice != MenuOption::Exit);

    for (int d = 0; d < DAYS; ++d) delete[] weeklySales[d];
    delete[] weeklySales;
    delete[] names;
    delete[] prices;
    delete[] stock;
    delete[] cats;
    delete[] custNames;
    delete[] custPoints;

    return 0;
}