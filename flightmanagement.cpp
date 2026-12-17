#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cmath>
using namespace std;

struct Flight {
    int flightID;
    string source;
    string destination;
    string airline;
    string departureTime;
    string arrivalTime;
    double duration;
    double ticketPrice;
    string status;
};

struct Node {
    Flight data;
    Node* left;
    Node* right;
};

void displayFlight(Flight f);

// Read numbers strictly (reject letters, extra characters and empty input).
bool parseInt(string text, int& value) {
    stringstream ss(text);
    char extra;
    if (!(ss >> value)) return false;
    if (ss >> extra) return false;
    return true;
}

bool parseDouble(string text, double& value) {
    stringstream ss(text);
    char extra;
    if (!(ss >> value)) return false;
    if (ss >> extra) return false;
    return isfinite(value);
}

bool validTime(string time) {
    if (time.length() != 5 || time[2] != ':') return false;
    for (int i = 0; i < 5; i++) {
        if (i != 2 && (time[i] < '0' || time[i] > '9')) return false;
    }
    int hours = (time[0] - '0') * 10 + time[1] - '0';
    int minutes = (time[3] - '0') * 10 + time[4] - '0';
    return hours < 24 && minutes < 60;
}

bool validText(string text) {
    bool hasLetter = false;
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] == ',') return false; // Commas break the save-file format.
        if (text[i] != ' ' && text[i] != '\t') hasLetter = true;
    }
    return hasLetter;
}

bool validFlight(Flight f) {
    return f.flightID > 0 && validText(f.source) &&
           validText(f.destination) && f.source != f.destination &&
           validText(f.airline) && validTime(f.departureTime) &&
           validTime(f.arrivalTime) && f.duration > 0 &&
           f.duration <= 24 && isfinite(f.duration) &&
           f.ticketPrice >= 0 && isfinite(f.ticketPrice) &&
           (f.status == "Scheduled" || f.status == "Delayed" ||
            f.status == "Cancelled");
}

// getline prevents invalid input from trapping the menu in an endless loop.
bool readInt(string message, int& value, int smallest, int largest) {
    string line;
    while (true) {
        cout << message;
        if (!getline(cin, line)) return false;
        if (parseInt(line, value) && value >= smallest && value <= largest)
            return true;
        cout << "Invalid number. Try again.\n";
    }
}

bool readDouble(string message, double& value, double smallest, double largest) {
    string line;
    while (true) {
        cout << message;
        if (!getline(cin, line)) return false;
        if (parseDouble(line, value) && value >= smallest && value <= largest)
            return true;
        cout << "Invalid amount. Try again.\n";
    }
}

bool readText(string message, string& value) {
    while (true) {
        cout << message;
        if (!getline(cin, value)) return false;
        if (validText(value)) return true;
        cout << "Cannot be blank or contain commas. Try again.\n";
    }
}

bool readTime(string message, string& value) {
    while (true) {
        cout << message;
        if (!getline(cin, value)) return false;
        if (validTime(value)) return true;
        cout << "Invalid time. Use HH:MM (00:00 to 23:59).\n";
    }
}

bool readStatus(string& value) {
    while (true) {
        cout << "Enter Status (Scheduled/Delayed/Cancelled): ";
        if (!getline(cin, value)) return false;
        if (value == "Scheduled" || value == "Delayed" || value == "Cancelled")
            return true;
        cout << "Invalid status. Try again.\n";
    }
}

// Convert HH:MM into minutes
int timeToMinutes(string time) {

    int hours = (time[0] - '0') * 10 + (time[1] - '0');
    int minutes = (time[3] - '0') * 10 + (time[4] - '0');

    return hours * 60 + minutes;
}

// Display time without setw and setfill
void printTime(int totalMinutes) {

    totalMinutes = totalMinutes % 1440;

    int hours = totalMinutes / 60;
    int minutes = totalMinutes % 60;

    if (hours < 10)
        cout << "0";

    cout << hours << ":";

    if (minutes < 10)
        cout << "0";

    cout << minutes;
}

class FlightBST {

private:

    Node* root;

    // Insert node in BST
    Node* insertNode(Node* current, Flight f) {

        if (current == NULL) {

            Node* newNode = new Node;

            newNode->data = f;
            newNode->left = NULL;
            newNode->right = NULL;

            return newNode;
        }

        if (f.flightID < current->data.flightID) {

            current->left = insertNode(current->left, f);
        }

        else if (f.flightID > current->data.flightID) {

            current->right = insertNode(current->right, f);
        }

        else {
            cout << "Flight ID already exists!\n";
        }

        return current;
    }

    // Search node in BST
    Node* searchNode(Node* current, int id) {

        if (current == NULL || current->data.flightID == id) {
            return current;
        }

        if (id < current->data.flightID) {
            return searchNode(current->left, id);
        }

        else {
            return searchNode(current->right, id);
        }
    }

    // Find minimum node
    Node* findMinimum(Node* current) {

        while (current->left != NULL) {
            current = current->left;
        }

        return current;
    }

    // Delete node from BST
    Node* deleteNode(Node* current, int id) {

        if (current == NULL) {
            return NULL;
        }

        if (id < current->data.flightID) {

            current->left = deleteNode(current->left, id);
        }

        else if (id > current->data.flightID) {

            current->right = deleteNode(current->right, id);
        }

        else {

            // Case 1: No child
            if (current->left == NULL &&
                current->right == NULL) {

                delete current;
                return NULL;
            }

            // Case 2: Only right child
            else if (current->left == NULL) {

                Node* temp = current->right;

                delete current;

                return temp;
            }

            // Case 2: Only left child
            else if (current->right == NULL) {

                Node* temp = current->left;

                delete current;

                return temp;
            }

            // Case 3: Two children
            else {

                Node* temp = findMinimum(current->right);

                current->data = temp->data;

                current->right = deleteNode(
                    current->right,
                    temp->data.flightID
                );
            }
        }

        return current;
    }

    // Inorder traversal
    void inorder(Node* current) {

        if (current == NULL) {
            return;
        }

        inorder(current->left);

        displayFlight(current->data);

        inorder(current->right);
    }

    // Save records using inorder traversal
    void saveNode(Node* current, ofstream& file) {

        if (current == NULL) {
            return;
        }

        saveNode(current->left, file);

        Flight f = current->data;

        file << f.flightID << ","
             << f.source << ","
             << f.destination << ","
             << f.airline << ","
             << f.departureTime << ","
             << f.arrivalTime << ","
             << f.duration << ","
             << f.ticketPrice << ","
             << f.status << endl;

        saveNode(current->right, file);
    }

    // Search flights by route
    void routeSearch(Node* current, string source,
                     string destination, int& count) {

        if (current == NULL) {
            return;
        }

        routeSearch(current->left, source, destination, count);

        if (current->data.source == source &&
            current->data.destination == destination) {

            displayFlight(current->data);

            count++;
        }

        routeSearch(current->right, source, destination, count);
    }

    // Calculate ETA
    void calculateETA(Node* current) {

        if (current == NULL) {
            return;
        }

        calculateETA(current->left);

        Flight f = current->data;

        int departure = timeToMinutes(f.departureTime);

        int durationMinutes = (int)(f.duration * 60 + 0.5);

        int calculatedETA = (departure + durationMinutes) % 1440;

        int scheduledArrival = timeToMinutes(f.arrivalTime);

        int scheduledDuration =
            (scheduledArrival - departure + 1440) % 1440;

        cout << "\n----------------------------\n";

        cout << "Flight ID: " << f.flightID;

        cout << "\nDeparture Time: " << f.departureTime;

        cout << "\nFlight Duration: " << f.duration << " hours";

        cout << "\nCalculated ETA: ";

        printTime(calculatedETA);

        cout << "\nScheduled Arrival: " << f.arrivalTime;

        if (durationMinutes == scheduledDuration) {
            cout << "\nArrival Assessment: On-Time";
        }

        else if (durationMinutes < scheduledDuration) {
            cout << "\nArrival Assessment: Early";
        }

        else {
            cout << "\nArrival Assessment: Delayed";
        }

        cout << "\nFlight Status: " << f.status;

        cout << "\n----------------------------\n";

        calculateETA(current->right);
    }

    // Delete complete tree
    void clearTree(Node* current) {

        if (current == NULL) {
            return;
        }

        clearTree(current->left);

        clearTree(current->right);

        delete current;
    }

public:

    FlightBST() {
        root = NULL;
    }

    ~FlightBST() {
        clearTree(root);
    }

    // Add flight
    void insert(Flight f) {

        if (searchNode(root, f.flightID) != NULL) {

            cout << "Duplicate Flight ID! Flight not added.\n";
            return;
        }

        root = insertNode(root, f);

        cout << "Flight added successfully!\n";
    }

    // Search flight
    void search(int id) {

        Node* result = searchNode(root, id);

        if (result == NULL) {
            cout << "Flight not found!\n";
        }

        else {
            displayFlight(result->data);
        }
    }

    // Delete flight
    void remove(int id) {

        if (searchNode(root, id) == NULL) {

            cout << "Flight not found!\n";
            return;
        }

        root = deleteNode(root, id);

        cout << "Flight deleted successfully!\n";
    }

    // Display all flights
    void displayAll() {

        if (root == NULL) {

            cout << "No flights available!\n";
            return;
        }

        cout << "\nFlights in Ascending Flight ID:\n";

        inorder(root);
    }

    // Show ETA of all flights
    void showETA() {

        if (root == NULL) {

            cout << "No flights available!\n";
            return;
        }

        calculateETA(root);
    }

    // Public route search
    void searchByRoute(string source, string destination) {

        int count = 0;

        routeSearch(root, source, destination, count);

        if (count == 0) {
            cout << "No flights found for this route!\n";
        }

        else {
            cout << "\nTotal matching flights: " << count << endl;
        }
    }

    // Save flights in file
    void saveToFile() {

        ofstream file("flights.txt");

        if (!file) {

            cout << "File could not be opened!\n";
            return;
        }

        saveNode(root, file);

        file.close();

        cout << "Flights saved successfully!\n";
    }

    // Load flights from file
    void loadFromFile() {

        ifstream file("flights.txt");

        if (!file) {

            cout << "No existing file found.\n";
            return;
        }

        // Read valid records without losing the current tree when a row is bad.
        string line;
        int count = 0;
        int skipped = 0;
        // Re-loading should replace the tree, not add duplicate entries.
        clearTree(root);
        root = NULL;

        while (getline(file, line)) {
            stringstream ss(line);
            string fields[9];
            bool complete = true;
            for (int i = 0; i < 9; i++) {
                if (!getline(ss, fields[i], ',')) {
                    complete = false;
                    break;
                }
            }
            // Do not allow additional CSV columns.
            if (complete && fields[8].find(',') != string::npos) complete = false;
            string extra;
            if (getline(ss, extra, ',')) complete = false;
            if (!complete) {
                skipped++;
                continue;
            }
            Flight f;
            if (!parseInt(fields[0], f.flightID) ||
                !parseDouble(fields[6], f.duration) ||
                !parseDouble(fields[7], f.ticketPrice)) {
                skipped++;
                continue;
            }
            f.source = fields[1];
            f.destination = fields[2];
            f.airline = fields[3];
            f.departureTime = fields[4];
            f.arrivalTime = fields[5];
            f.status = fields[8];
            if (!validFlight(f) || searchNode(root, f.flightID) != NULL) {
                skipped++;
                continue;
            }
            root = insertNode(root, f);
            count++;
        }
        file.close();
        cout << count << " flights loaded successfully!";
        if (skipped > 0) cout << " Skipped invalid/duplicate rows: " << skipped;
        cout << "\n";
    }
};

// Display one flight
void displayFlight(Flight f) {

    cout << "\n----------------------------";

    cout << "\nFlight ID: " << f.flightID;

    cout << "\nSource: " << f.source;

    cout << "\nDestination: " << f.destination;

    cout << "\nAirline: " << f.airline;

    cout << "\nDeparture: " << f.departureTime;

    cout << "\nArrival: " << f.arrivalTime;

    cout << "\nDuration: " << f.duration << " hours";

    cout << "\nTicket Price: PKR " << f.ticketPrice;

    cout << "\nStatus: " << f.status;

    cout << "\n----------------------------\n";
}

// Main function
int main() {
    FlightBST flights;
    flights.loadFromFile();

    int choice;
    while (true) {
        cout << "\n===== FLIGHT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add New Flight\n";
        cout << "2. Search Flight by ID\n";
        cout << "3. Delete Flight by ID\n";
        cout << "4. Display All Flights\n";
        cout << "5. Calculate Duration and ETA\n";
        cout << "6. Surprise Feature: Search by Route\n";
        cout << "7. Save Flights to File\n";
        cout << "8. Load Flights from File\n";
        cout << "0. Exit\n";

        if (!readInt("\nEnter your choice: ", choice, 0, 8)) break;
        if (choice == 0) break;

        if (choice == 1) {
            Flight f;
            if (!readInt("Enter Flight ID: ", f.flightID, 1, 2147483647) ||
                !readText("Enter Source Airport: ", f.source) ||
                !readText("Enter Destination Airport: ", f.destination) ||
                !readText("Enter Airline Name: ", f.airline) ||
                !readTime("Enter Departure Time (HH:MM): ", f.departureTime) ||
                !readTime("Enter Arrival Time (HH:MM): ", f.arrivalTime) ||
                !readDouble("Enter Duration in hours: ", f.duration, 0.000001, 24) ||
                !readDouble("Enter Ticket Price: ", f.ticketPrice, 0, 1000000000) ||
                !readStatus(f.status)) break;

            if (f.source == f.destination) {
                cout << "Source and destination cannot be the same! Flight not added.\n";
            } else {
                flights.insert(f);
            }
        }
        else if (choice == 2) {
            int id;
            if (!readInt("Enter Flight ID: ", id, 1, 2147483647)) break;
            flights.search(id);
        }
        else if (choice == 3) {
            int id;
            if (!readInt("Enter Flight ID to delete: ", id, 1, 2147483647)) break;
            flights.remove(id);
        }
        else if (choice == 4) flights.displayAll();
        else if (choice == 5) flights.showETA();
        else if (choice == 6) {
            string source, destination;
            if (!readText("Enter Source Airport: ", source) ||
                !readText("Enter Destination Airport: ", destination)) break;
            flights.searchByRoute(source, destination);
        }
        else if (choice == 7) flights.saveToFile();
        else if (choice == 8) flights.loadFromFile();
    }

    flights.saveToFile();
    cout << "\nThank you for using Flight Management System!\n";
    return 0;
}