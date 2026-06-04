#include <iostream>
using namespace std;

// Node class to represent each customer in the queue
class Node {
public:
    int customerID;      // Unique token number
    bool isPriority;     // True if customer is priority (VIP), false otherwise
    Node* next;          // Pointer to next customer in queue
    int arrivalTime;     // Time the customer arrived
};

// ServedNode class to maintain history of served customers
class ServedNode {
public:
    int customerID;       // Token number of served customer
    bool isPriority;      // Priority status of customer
    ServedNode* next;     // Pointer to next in served history
};

// Linked list based queue for managing customers
class LinkedListQueue {
    Node* front = nullptr;       // Front of queue
    Node* rear = nullptr;        // Rear of queue
    ServedNode* servedFront = nullptr; // Front of served customer list

    int tokenCounter = 100;      // Token starts from 101
    int currentTime = 0;         // Simulated time for arrival
    int totalVIP = 0, servedVIP = 0;         // Statistics for VIPs
    int totalRegular = 0, servedRegular = 0; // Statistics for Regular customers

public:
    // Add a new customer to the queue
    void enqueue(bool priority = false) {
        int id = ++tokenCounter;
        Node* temp = new Node{ id, priority, nullptr, currentTime++ };

        if (priority) {
            totalVIP++; // Count VIP
            // Insert at correct position to keep VIPs at front
            if (!front || !front->isPriority) {
                temp->next = front;
                front = temp;
                if (!rear) rear = temp;
            }
            else {
                Node* curr = front;
                while (curr->next && curr->next->isPriority) {
                    curr = curr->next;
                }
                temp->next = curr->next;
                curr->next = temp;
                if (!temp->next) rear = temp;
            }
            cout << "\nPriority customer added with Token: " << id << endl;
        }
        else {
            totalRegular++; // Count regular
            if (!rear) front = rear = temp;
            else {
                rear->next = temp;
                rear = temp;
            }
            cout << "\nCustomer added with Token: " << id << endl;
        }
    }

    // Serve the customer at front of queue
    void dequeue() {
        if (!front) {
            cout << "\nQueue is empty\n";
            return;
        }

        Node* temp = front;
        front = front->next;
        if (!front) rear = nullptr;

        int waitTime = currentTime - temp->arrivalTime;
        cout << "\nCustomer with Token " << temp->customerID << " served. Wait time: " << waitTime << " minutes.\n";

        // Update served counters
        if (temp->isPriority) servedVIP++;
        else servedRegular++;

        addToHistory(temp->customerID, temp->isPriority);
        delete temp;
    }

    // Add served customer to history list
    void addToHistory(int id, bool isPriority) {
        ServedNode* newNode = new ServedNode{ id, isPriority, nullptr };
        if (!servedFront) servedFront = newNode;
        else {
            ServedNode* temp = servedFront;
            while (temp->next) temp = temp->next;
            temp->next = newNode;
        }
    }

    // Delete a customer from queue by token
    void deleteByToken(int id) {
        if (!front) {
            cout << "\nQueue is empty\n";
            return;
        }
        Node* temp = front, * prev = nullptr;
        while (temp) {
            if (temp->customerID == id) {
                if (prev) prev->next = temp->next;
                else front = temp->next;
                if (temp == rear) rear = prev;

                // Update statistics
                if (temp->isPriority) totalVIP--;
                else totalRegular--;

                delete temp;
                cout << "\nCustomer with Token " << id << " has been removed from the queue.\n";
                return;
            }
            prev = temp;
            temp = temp->next;
        }
        cout << "\nCustomer with Token " << id << " not found in queue.\n";
    }

    // Display the current queue
    void display() {
        if (!front) {
            cout << "\nQueue is empty\n";
            return;
        }
        Node* temp = front;
        cout << "\n========= Current Queue =========\n";
        while (temp) {
            cout << "Token " << temp->customerID;
            if (temp->isPriority) cout << " (Priority)";
            cout << " - Arrived at: " << temp->arrivalTime << "\n";
            temp = temp->next;
        }
        cout << "=================================\n";
    }

    // Show history of served customers
    void displayHistory() {
        cout << "\n========= Served History =========\n";
        if (!servedFront) {
            cout << "No customers have been served yet.\n";
        }
        else {
            ServedNode* temp = servedFront;
            while (temp) {
                cout << "Token: " << temp->customerID;
                if (temp->isPriority) cout << " (Priority)";
                cout << endl;
                temp = temp->next;
            }
        }
        cout << "==================================\n";
    }

    // Search for a customer by token
    void search(int id) {
        Node* temp = front;
        while (temp) {
            if (temp->customerID == id) {
                cout << "\nCustomer with Token " << id << " is in the queue.\n";
                return;
            }
            temp = temp->next;
        }
        cout << "\nCustomer with Token " << id << " not found.\n";
    }

    // Count total customers in queue
    void queueLength() {
        int length = 0;
        Node* temp = front;
        while (temp) {
            length++;
            temp = temp->next;
        }
        cout << "\nCurrent Queue Length: " << length << endl;
    }

    // Display overall queue and serve statistics
    void displayStats() {
        cout << "\n========= Statistics Dashboard =========\n";
        cout << "Total VIP Customers: " << totalVIP << endl;
        cout << "Total VIP Served: " << servedVIP << endl;
        cout << "Total Regular Customers: " << totalRegular << endl;
        cout << "Total Regular Served: " << servedRegular << endl;
        cout << "Total Arrived: " << totalVIP + totalRegular << endl;
        cout << "Total Served: " << servedVIP + servedRegular << endl;
        cout << "========================================\n";
    }

    // Reset the queue and all stats
    void reset() {
        while (front) {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;

        while (servedFront) {
            ServedNode* temp = servedFront;
            servedFront = servedFront->next;
            delete temp;
        }

        // Reset everything
        tokenCounter = 100;
        currentTime = 0;
        totalVIP = servedVIP = totalRegular = servedRegular = 0;
        cout << "\nQueue has been reset.\n";
    }
};

// Print the main menu
void printMenu() {
    //cout << "\n\n";
    cout << "+--------------------------------------------------+\n";
    cout << "|             BANK QUEUE MANAGEMENT MENU           |\n";
    cout << "+--------------------------------------------------+\n";
    cout << "|  1.  Add Regular Customer                        |\n";
    cout << "|  2.  Add Priority Customer                       |\n";
    cout << "|  3.  Serve Customer                              |\n";
    cout << "|  4.  Display Queue                               |\n";
    cout << "|  5.  Search Customer by Token                    |\n";
    cout << "|  6.  Check Queue Length                          |\n";
    cout << "|  7.  Display Served History                      |\n";
    cout << "|  8.  Delete Customer by Token                    |\n";
    cout << "|  9.  Show Statistics                             |\n";
    cout << "| 10.  Reset Queue                                 |\n";
    cout << "|  0.  Exit                                        |\n";
    cout << "+--------------------------------------------------+\n";
    cout << "Enter your choice: ";
}

// Clears the screen (for Windows)
void clearScreen() {
    system("cls");
}

// Handle user's menu choice
void Switch(int choice, LinkedListQueue& bankQueue) {
    int token;
    switch (choice) {
    case 1: bankQueue.enqueue(false); break;
    case 2: bankQueue.enqueue(true); break;
    case 3: bankQueue.dequeue(); break;
    case 4: bankQueue.display(); break;
    case 5:
        cout << "Enter token to search: ";
        cin >> token;
        bankQueue.search(token);
        break;
    case 6: bankQueue.queueLength(); break;
    case 7: bankQueue.displayHistory(); break;
    case 8:
        cout << "Enter token to delete: ";
        cin >> token;
        bankQueue.deleteByToken(token);
        break;
    case 9: bankQueue.displayStats(); break;
    case 10: bankQueue.reset(); break;
    case 0: cout << "\nExiting...\n"; break;
    default: cout << "\nInvalid choice! Try again.\n";
    }
}

int main() {
    LinkedListQueue bankQueue;
    int choice;

    do {
        printMenu(); // Show menu

        while (!(cin >> choice)) {
            cout << "\nInvalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Press Enter to continue...";
            cin.get();
            cin.get();
            cout << "\n\n";
            printMenu();
        }

        cout << "\n"; // Some spacing before output
        Switch(choice, bankQueue); // Perform action

        if (choice != 0) {
            cout << "\n\nPress Enter to return to menu...";
            cin.ignore();
            cin.get();
            cout << "\n\n"; // Add space before next menu
        }

    } while (choice != 0);

    return 0;
}

