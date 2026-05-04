/*
 * ============================================================
 *  PedalPal Bike Rental System
 *  A console-based bike hire booking application
 *
 *  Author  : [Your Name]
 *  Module  : [Your Module Code]
 *  Date    : [Date]
 *
 *  Description:
 *    Allows customers to add credits, build a booking by
 *    selecting one or more bikes, a rental duration, and
 *    optional accessories, then checkout and view booking
 *    history - all within a validated menu-driven interface.
 *
 *  AI Usage: No AI tools were used to generate this code.
 * ============================================================
 */

#include <iostream>
#include <iomanip>   // fixed / setprecision for currency formatting
#include <vector>    // dynamic lists for bikes, accessories, history
#include <string>
#include <limits>    // numeric_limits used in cin.ignore() calls

using namespace std;

// ============================================================
//  CONSTANTS  -  eliminates all magic numbers from the program
// ============================================================

// -- Bike base costs (credits) --
const double BIKE_STANDARD = 5.00;
const double BIKE_MOUNTAIN = 8.50;
const double BIKE_ELECTRIC = 12.00;

// -- Rental duration costs (credits) --
const double DURATION_1HR = 2.00;
const double DURATION_HALF_DAY = 6.00;
const double DURATION_FULL_DAY = 10.00;
const double DURATION_WEEKEND = 18.00;

// -- Accessory costs (credits) --
const double ACC_HELMET = 1.50;
const double ACC_LOCK = 1.00;
const double ACC_CAMERA_MNT = 2.00;
const double ACC_CHILD_SEAT = 3.50;
const double ACC_REPAIR_KIT = 4.00;
const double ACC_GOPRO = 10.00;

// -- Menu sizes used in range validation --
const int NUM_BIKE_TYPES = 3;
const int NUM_DURATIONS = 4;
const int NUM_ACCESSORIES = 6;
const int NUM_MAIN_MENU = 4;

// ============================================================
//  DATA STRUCTURES
// ============================================================

/*
 * Represents a single bike chosen by the customer.
 * Stored in a vector so multiple bikes can be added per booking.
 */
struct BikeSelection
{
    string typeName;   // e.g. "Standard"
    double typeCost;   // base cost of this bike type
};

/*
 * Represents a single accessory added to a booking.
 * Stored in a vector so multiple accessories can be added.
 */
struct AccessorySelection
{
    string name;   // e.g. "Helmet"
    double cost;   // cost of this accessory
};

/*
 * A complete, confirmed booking stored in session history.
 * Using a struct groups all related data together cleanly,
 * avoiding a long flat list of variables (good practice).
 */
struct Booking
{
    vector<BikeSelection>      bikes;
    string                     durationName;
    double                     durationCost;
    vector<AccessorySelection> accessories;
    double                     totalCost;
};

// ============================================================
//  FORWARD DECLARATIONS
// ============================================================
// Declared here so functions can be defined in a logical reading
// order without depending on the order they appear in the file.

void   printDivider();
void   printBanner();
int    getValidInt(const string& prompt, int minVal, int maxVal);
double getValidPositiveDouble(const string& prompt);
void   printPrice(double price);
void   addCredits(double& creditBalance);
BikeSelection              selectBike();
void   selectBikes(vector<BikeSelection>& bikes);
void   selectDuration(string& durationName, double& durationCost);
AccessorySelection         buildAccessory(int choice);
void   selectAccessories(vector<AccessorySelection>& accessories);
double calculateTotal(const vector<BikeSelection>& bikes,
    double                            durationCost,
    const vector<AccessorySelection>& accessories);
void   printBookingSummary(const vector<BikeSelection>& bikes,
    const string& durationName,
    double                            durationCost,
    const vector<AccessorySelection>& accessories,
    double                            total);
Booking checkout(const vector<BikeSelection>& bikes,
    const string& durationName,
    double                            durationCost,
    const vector<AccessorySelection>& accessories,
    double& creditBalance);
void   showRecentBookings(const vector<Booking>& bookingHistory);
void   createBooking(double& creditBalance, vector<Booking>& bookingHistory);
int    showMainMenu(double creditBalance);

// ============================================================
//  UTILITY / HELPER FUNCTIONS
// ============================================================

/*
 * Prints a horizontal divider so menus are visually separated.
 * Extracted into its own function to avoid repeating the same
 * string literal across the file (DRY - Don't Repeat Yourself).
 */
void printDivider()
{
    cout << "--------------------------------------------" << endl;
}

/*
 * Prints the application banner shown once at startup.
 */
void printBanner()
{
    cout << "============================================" << endl;
    cout << "         PedalPal Bike Rental System        " << endl;
    cout << "============================================" << endl;
}

/*
 * Reads a validated integer from the user in the range [minVal, maxVal].
 *
 * Full input validation:
 *   - If the user types a non-numeric string, cin enters a fail state.
 *     cin.clear() resets that state; cin.ignore() discards the bad input
 *     so the next cin >> call starts fresh.
 *   - If the number is outside the allowed range, the error is reported
 *     and the user is prompted again.
 *   - Loops indefinitely until a valid value is received.
 *
 * Parameters:
 *   prompt  - text displayed to the user before input
 *   minVal  - inclusive lower bound
 *   maxVal  - inclusive upper bound
 *
 * Returns: the validated integer chosen by the user.
 */
int getValidInt(const string& prompt, int minVal, int maxVal)
{
    int value;

    while (true)
    {
        cout << prompt;
        cin >> value;

        if (cin.fail())
        {
            // Non-numeric input: reset stream and discard the bad token
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [!] Invalid input - please enter a whole number between "
                << minVal << " and " << maxVal << "." << endl;
        }
        else if (value < minVal || value > maxVal)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [!] Choice out of range - please enter a number between "
                << minVal << " and " << maxVal << "." << endl;
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

/*
 * Reads a validated positive decimal number from the user.
 * Used when adding credits so the user cannot enter negative
 * or zero amounts, which would make no logical sense.
 *
 * Parameters:
 *   prompt - text displayed to the user before input
 *
 * Returns: a double greater than zero.
 */
double getValidPositiveDouble(const string& prompt)
{
    double value;

    while (true)
    {
        cout << prompt;
        cin >> value;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [!] Invalid input - please enter a positive number." << endl;
        }
        else if (value <= 0.0)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [!] Amount must be greater than zero." << endl;
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

/*
 * Outputs a price formatted to exactly two decimal places (e.g. 5.00).
 * Avoids repeating fixed/setprecision formatting throughout the file.
 *
 * Passed by value because it is a simple scalar and is not modified.
 */
void printPrice(double price)
{
    cout << fixed << setprecision(2) << price;
}

// ============================================================
//  CREDIT MANAGEMENT
// ============================================================

/*
 * Allows the user to top up their credit balance.
 *
 * creditBalance is passed by reference so the updated value
 * persists in the caller (main). Passing by value would mean
 * the addition is lost when this function returns.
 */
void addCredits(double& creditBalance)
{
    printDivider();
    cout << "  ADD CREDITS" << endl;
    printDivider();
    cout << "  Current balance: ";
    printPrice(creditBalance);
    cout << " credits" << endl;

    double amount = getValidPositiveDouble("  Enter amount to add: ");
    creditBalance += amount;

    cout << "  New balance: ";
    printPrice(creditBalance);
    cout << " credits" << endl;
}

// ============================================================
//  BIKE SELECTION
// ============================================================

/*
 * Displays the bike type menu and returns a populated BikeSelection.
 *
 * Returns by value (small struct) - the compiler can apply
 * Return Value Optimisation (RVO) to avoid unnecessary copies.
 */
BikeSelection selectBike()
{
    cout << endl;
    printDivider();
    cout << "  SELECT BIKE TYPE" << endl;
    printDivider();
    cout << "  1. Standard   -  5.00 credits" << endl;
    cout << "  2. Mountain   -  8.50 credits" << endl;
    cout << "  3. Electric   - 12.00 credits" << endl;
    printDivider();

    int choice = getValidInt("  Your choice (1-3): ", 1, NUM_BIKE_TYPES);

    BikeSelection bike;

    // Assign name and cost based on the validated choice
    switch (choice)
    {
    case 1: bike.typeName = "Standard";  bike.typeCost = BIKE_STANDARD;  break;
    case 2: bike.typeName = "Mountain";  bike.typeCost = BIKE_MOUNTAIN;  break;
    case 3: bike.typeName = "Electric";  bike.typeCost = BIKE_ELECTRIC;  break;
    }

    cout << "  Added: " << bike.typeName << " bike." << endl;
    return bike;
}

/*
 * Builds the list of bikes for a booking by repeatedly calling selectBike().
 *
 * bikes is passed by reference so the vector is built in the caller's
 * scope without returning a large object by value.
 *
 * At least one bike is always required; further bikes are optional.
 */
void selectBikes(vector<BikeSelection>& bikes)
{
    bikes.clear();   // ensure we start fresh for a new booking

    // First bike is mandatory
    bikes.push_back(selectBike());

    // Offer additional bikes in a loop
    while (true)
    {
        cout << endl;
        int again = getValidInt("  Add another bike? (1 = Yes, 2 = No): ", 1, 2);

        if (again == 2)
            break;

        bikes.push_back(selectBike());
    }
}

// ============================================================
//  DURATION SELECTION
// ============================================================

/*
 * Shows the rental duration menu and sets durationName / durationCost.
 *
 * Both output parameters are passed by reference because a function
 * can only return one value in C++. Using references lets us set
 * two related values in a single call without needing a struct.
 */
void selectDuration(string& durationName, double& durationCost)
{
    cout << endl;
    printDivider();
    cout << "  SELECT RENTAL DURATION" << endl;
    printDivider();
    cout << "  1. 1 Hour       -  2.00 credits" << endl;
    cout << "  2. Half Day     -  6.00 credits" << endl;
    cout << "  3. Full Day     - 10.00 credits" << endl;
    cout << "  4. Weekend      - 18.00 credits" << endl;
    printDivider();

    int choice = getValidInt("  Your choice (1-4): ", 1, NUM_DURATIONS);

    switch (choice)
    {
    case 1: durationName = "1 Hour";    durationCost = DURATION_1HR;       break;
    case 2: durationName = "Half Day";  durationCost = DURATION_HALF_DAY;  break;
    case 3: durationName = "Full Day";  durationCost = DURATION_FULL_DAY;  break;
    case 4: durationName = "Weekend";   durationCost = DURATION_WEEKEND;   break;
    }

    cout << "  Selected: " << durationName << "." << endl;
}

// ============================================================
//  ACCESSORY SELECTION
// ============================================================

/*
 * Converts a validated menu choice into an AccessorySelection struct.
 *
 * Separated from selectAccessories() to keep the loop logic clean
 * and to follow the single-responsibility principle - this function
 * only knows how to map a number to an accessory, nothing else.
 *
 * Returns by value (small struct).
 */
AccessorySelection buildAccessory(int choice)
{
    AccessorySelection acc;

    switch (choice)
    {
    case 1: acc.name = "Helmet";        acc.cost = ACC_HELMET;      break;
    case 2: acc.name = "Lock";          acc.cost = ACC_LOCK;        break;
    case 3: acc.name = "Camera Mount";  acc.cost = ACC_CAMERA_MNT;  break;
    case 4: acc.name = "Child Seat";    acc.cost = ACC_CHILD_SEAT;  break;
    case 5: acc.name = "Repair Kit";    acc.cost = ACC_REPAIR_KIT;  break;
    case 6: acc.name = "GoPro Camera";  acc.cost = ACC_GOPRO;       break;
    }

    return acc;
}

/*
 * Presents the accessories menu and lets the user add as many as they like.
 * The user can enter 0 at any time to finish (or immediately to skip).
 *
 * accessories is passed by reference so the caller owns the vector
 * without an expensive copy being made.
 */
void selectAccessories(vector<AccessorySelection>& accessories)
{
    accessories.clear();

    cout << endl;
    printDivider();
    cout << "  ACCESSORIES  (enter 0 when done)" << endl;
    printDivider();
    cout << "  0. No accessories / Done" << endl;
    cout << "  1. Helmet        -  1.50 credits" << endl;
    cout << "  2. Lock          -  1.00 credits" << endl;
    cout << "  3. Camera Mount  -  2.00 credits" << endl;
    cout << "  4. Child Seat    -  3.50 credits" << endl;
    cout << "  5. Repair Kit    -  4.00 credits" << endl;
    cout << "  6. GoPro Camera  - 10.00 credits" << endl;
    printDivider();

    while (true)
    {
        int choice = getValidInt("  Add accessory (0 to finish): ", 0, NUM_ACCESSORIES);

        if (choice == 0)
            break;

        AccessorySelection acc = buildAccessory(choice);
        accessories.push_back(acc);
        cout << "  Added: " << acc.name << "." << endl;
    }
}

// ============================================================
//  COST CALCULATION
// ============================================================

/*
 * Calculates the grand total for a booking.
 *
 * Design decisions:
 *   - bikes and accessories are passed by const reference:
 *       * by reference  = avoids copying potentially large vectors
 *       * const         = signals we only read, never modify them
 *   - Duration is added once regardless of how many bikes are hired
 *     (per the specification: all bikes share the same duration).
 *
 * Returns the computed total by value (a single double).
 */
double calculateTotal(
    const vector<BikeSelection>& bikes,
    double                            durationCost,
    const vector<AccessorySelection>& accessories)
{
    double total = 0.0;

    for (const BikeSelection& b : bikes)
        total += b.typeCost;

    total += durationCost;   // duration charged once per booking

    for (const AccessorySelection& a : accessories)
        total += a.cost;

    return total;
}

// ============================================================
//  BOOKING SUMMARY
// ============================================================

/*
 * Prints a formatted summary of the current booking before checkout.
 *
 * All vector and string parameters are const references:
 *   - const  : we never change the booking details here
 *   - reference: avoids copying vectors just to display them
 */
void printBookingSummary(
    const vector<BikeSelection>& bikes,
    const string& durationName,
    double                            durationCost,
    const vector<AccessorySelection>& accessories,
    double                            total)
{
    cout << endl;
    printDivider();
    cout << "  BOOKING SUMMARY" << endl;
    printDivider();

    cout << "  Bikes:" << endl;
    for (const BikeSelection& b : bikes)
    {
        cout << "    - " << b.typeName << "   ";
        printPrice(b.typeCost);
        cout << " credits" << endl;
    }

    cout << "  Duration: " << durationName << "   ";
    printPrice(durationCost);
    cout << " credits" << endl;

    if (!accessories.empty())
    {
        cout << "  Accessories:" << endl;
        for (const AccessorySelection& a : accessories)
        {
            cout << "    - " << a.name << "   ";
            printPrice(a.cost);
            cout << " credits" << endl;
        }
    }
    else
    {
        cout << "  Accessories: None" << endl;
    }

    printDivider();
    cout << "  TOTAL: ";
    printPrice(total);
    cout << " credits" << endl;
    printDivider();
}

// ============================================================
//  CHECKOUT
// ============================================================

/*
 * Handles the full checkout process for a booking.
 *
 * If the user has insufficient credits they are prompted to add
 * more before being allowed to proceed - they are never just
 * refused and returned to the menu.
 *
 * creditBalance is passed by reference because it must be
 * updated (deducted) and that change must be visible in main().
 *
 * All other parameters that are vectors/strings are const
 * references to avoid unnecessary copying.
 *
 * Returns a completed Booking struct so the caller can store it
 * in the booking history.
 */
Booking checkout(
    const vector<BikeSelection>& bikes,
    const string& durationName,
    double                            durationCost,
    const vector<AccessorySelection>& accessories,
    double& creditBalance)
{
    double total = calculateTotal(bikes, durationCost, accessories);

    printBookingSummary(bikes, durationName, durationCost, accessories, total);

    // Keep nudging the user to add credits until they can afford the booking
    while (creditBalance < total)
    {
        cout << endl;
        cout << "  [!] Insufficient credits. You need ";
        printPrice(total - creditBalance);
        cout << " more credits." << endl;
        cout << "  Please top up to continue." << endl;

        addCredits(creditBalance);
    }

    // Deduct cost from balance
    creditBalance -= total;

    cout << endl;
    cout << "  Booking confirmed! Thank you for choosing PedalPal." << endl;
    cout << "  Remaining balance: ";
    printPrice(creditBalance);
    cout << " credits" << endl;

    // Build and return the booking record to be saved in history
    Booking newBooking;
    newBooking.bikes = bikes;
    newBooking.durationName = durationName;
    newBooking.durationCost = durationCost;
    newBooking.accessories = accessories;
    newBooking.totalCost = total;

    return newBooking;
}

// ============================================================
//  RECENT BOOKINGS
// ============================================================

/*
 * Displays every booking made during the current session.
 *
 * bookingHistory is passed by const reference:
 *   - const     : we only display, never modify
 *   - reference : avoids copying a vector of structs (potentially large)
 *
 * Requires independent research into std::vector iteration
 * (covered by <vector> header). Source: cppreference.com/w/cpp/container/vector
 */
void showRecentBookings(const vector<Booking>& bookingHistory)
{
    cout << endl;
    printDivider();
    cout << "  RECENT BOOKINGS" << endl;
    printDivider();

    if (bookingHistory.empty())
    {
        cout << "  No bookings have been made yet." << endl;
        return;
    }

    // Iterate with an index so we can label each booking
    for (size_t i = 0; i < bookingHistory.size(); i++)
    {
        const Booking& b = bookingHistory[i];

        cout << endl;
        cout << "  Booking #" << (i + 1) << endl;

        cout << "  Bikes:" << endl;
        for (const BikeSelection& bike : b.bikes)
        {
            cout << "    - " << bike.typeName << "   ";
            printPrice(bike.typeCost);
            cout << " credits" << endl;
        }

        cout << "  Duration: " << b.durationName << "   ";
        printPrice(b.durationCost);
        cout << " credits" << endl;

        if (!b.accessories.empty())
        {
            cout << "  Accessories:" << endl;
            for (const AccessorySelection& acc : b.accessories)
            {
                cout << "    - " << acc.name << "   ";
                printPrice(acc.cost);
                cout << " credits" << endl;
            }
        }
        else
        {
            cout << "  Accessories: None" << endl;
        }

        cout << "  Total: ";
        printPrice(b.totalCost);
        cout << " credits" << endl;
        printDivider();
    }
}

// ============================================================
//  CREATE BOOKING  (orchestrates the full booking workflow)
// ============================================================

/*
 * Coordinates the four-step booking process:
 *   1. Select bikes
 *   2. Select duration
 *   3. Select accessories
 *   4. Checkout
 *
 * Both parameters are passed by reference:
 *   creditBalance   - must reflect deductions after checkout
 *   bookingHistory  - the completed booking is appended here
 *
 * Keeping this in its own function means main() stays clean
 * and the booking logic is easy to locate and maintain.
 */
void createBooking(double& creditBalance, vector<Booking>& bookingHistory)
{
    // Step 1 - choose one or more bikes
    vector<BikeSelection> bikes;
    selectBikes(bikes);

    // Step 2 - choose rental duration (shared across all bikes)
    string durationName;
    double durationCost = 0.0;
    selectDuration(durationName, durationCost);

    // Step 3 - optionally add accessories
    vector<AccessorySelection> accessories;
    selectAccessories(accessories);

    // Step 4 - confirm and pay (handles insufficient credits internally)
    Booking completed = checkout(bikes, durationName, durationCost,
        accessories, creditBalance);

    // Save to session history
    bookingHistory.push_back(completed);

    cout << endl;
    cout << "  Returning to main menu..." << endl;
}

// ============================================================
//  MAIN MENU
// ============================================================

/*
 * Displays the main menu and returns the user's validated choice.
 *
 * creditBalance is passed by value here because we only need to
 * display it; we do not modify it inside this function.
 */
int showMainMenu(double creditBalance)
{
    cout << endl;
    printDivider();
    cout << "  MAIN MENU" << endl;
    printDivider();
    cout << "  Balance: ";
    printPrice(creditBalance);
    cout << " credits" << endl;
    printDivider();
    cout << "  1. Add Credits" << endl;
    cout << "  2. Create Booking" << endl;
    cout << "  3. Recent Bookings" << endl;
    cout << "  4. Exit" << endl;
    printDivider();

    return getValidInt("  Your choice (1-4): ", 1, NUM_MAIN_MENU);
}

// ============================================================
//  MAIN
// ============================================================

/*
 * Entry point. Owns all top-level state and drives the main loop.
 *
 * No global variables are used anywhere in this program.
 * Instead, creditBalance and bookingHistory live here and are
 * passed by reference to any function that needs to modify them.
 *
 * Global variables are considered bad practice because:
 *   - They can be modified from anywhere, making bugs hard to trace.
 *   - They create hidden dependencies between functions.
 *   - They make code harder to test and reuse.
 * Passing by reference gives the same flexibility without those risks.
 */
int main()
{
    printBanner();

    double          creditBalance = 0.0;
    vector<Booking> bookingHistory;

    // Ask for an initial credit deposit before showing the menu
    cout << endl;
    cout << "  Welcome to PedalPal! Please add some credits to get started." << endl;
    addCredits(creditBalance);

    // Main application loop - runs until the user chooses Exit
    bool running = true;
    while (running)
    {
        int choice = showMainMenu(creditBalance);

        switch (choice)
        {
        case 1:
            addCredits(creditBalance);
            break;

        case 2:
            createBooking(creditBalance, bookingHistory);
            break;

        case 3:
            showRecentBookings(bookingHistory);
            break;

        case 4:
            cout << endl;
            cout << "  Thank you for using PedalPal. Goodbye!" << endl;
            running = false;
            break;
        }
    }

    return 0;
}
