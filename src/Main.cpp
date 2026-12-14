#include<iostream>
#include<string>
#include "Linked_List.h"
#include "Queue.h"
#include "Stack.h"
#include "BST.h"

using namespace std;

int getValidInt(string prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(10000, '\n'); // Clear remaining newline
            return value;
        } else {
            cout << "  [Invalid Input] Please enter a valid integer number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
}

double getValidDouble(string prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= 0) {
            cin.ignore(10000, '\n');
            return value;
        } else {
            cout << "  [Invalid Input] Please enter a valid non-negative number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
}

// Helper to add a costume simultaneously to BOTH Linked List and BST
void addCostumeToSystem(CostumeLinkedList& inventory, CostumeBST& bst,
                        int code, string name, string cat, string size, double price) {
    if (bst.search(code) != nullptr) {
        cout << "  [Error] Costume code " << code << " already exists! Duplicate rejected.\n";
        return;
    }
    Costume* c = new Costume(code, name, cat, size, price);
    inventory.addCostume(c);
    bst.insert(code, c);
    cout << "  [Success] Costume '" << name << "' (Code: " << code << ") added to Inventory & BST.\n";
}

// ============================================================================
// PART 5: MAIN APPLICATION & WORKFLOW INTEGRATION
// ============================================================================
int main() {
    CostumeLinkedList inventory;   // Part 1: Full inventory storage
    PrepareQueue prepQueue;           // Part 2: FIFO preparation queue
    ReturnStack returnStack;       // Part 3: LIFO return inspection stack
    CostumeBST codeIndex;          // Part 4: BST fast lookup index

    int nextRequestID = 1001;

    // Pre-load 4 initial costumes for immediate demonstration
    cout << "Initializing Costume Rental Workshop System...\n";
    addCostumeToSystem(inventory, codeIndex, 105, "Batman Outfit", "SuperHero", "L", 350.0);
    addCostumeToSystem(inventory, codeIndex, 102, "Knight Armor Set", "Medieval", "M", 450.0);
    addCostumeToSystem(inventory, codeIndex, 108, "SpiderMan", "SuperHero", "L", 400.0);
    addCostumeToSystem(inventory, codeIndex, 101, "Princess Dress", "Women's", "S", 700.0);

    int choice;
    do {
        cout << "\n============================================================" << endl;
        cout << "        COSTUME RENTAL WORKSHOP MANAGEMENT SYSTEM" << endl;
        cout << "  Inventory: " << inventory.getSize()
             << " | Prep Queue: " << prepQueue.getSize()
             << " | Return Stack: " << returnStack.getSize() << endl;
        cout << "============================================================" << endl;
        cout << " 1. Add New Costume (Inventory Linked List + BST)" << endl;
        cout << " 2. Display All Costumes (Linked List Traversal)" << endl;
        cout << " 3. Search Costume by Code (BST Fast Lookup)" << endl;
        cout << " 4. Update Costume Price/Size (Synchronized Update)" << endl;
        cout << " 5. Delete Costume (Remove from BST & Linked List)" << endl;
        cout << " 6. [Scenario 1 - Queue] Request Costume Preparation (Enqueue)" << endl;
        cout << " 7. [Scenario 1 - Queue] Complete Next Preparation (Dequeue -> Rented)" << endl;
        cout << " 8. [Scenario 2 - Stack] Return Rented Costume (Push to Stack)" << endl;
        cout << " 9. [Scenario 2 - Stack] Inspect & Restock Top Return (Pop -> Available)" << endl;
        cout << "10. View Queue & Stack Details (Front, Peek & All Items)" << endl;
        cout << "11. Sort Costumes by Rental Price (Bubble Sort)" << endl;
        cout << "12. Display BST Traversals (Inorder & Preorder)" << endl;
        cout << " 0. Exit Application" << endl;
        cout << "------------------------------------------------------------" << endl;

        choice = getValidInt("Enter your choice: ");

        switch (choice) {
            case 1: {
                int code = getValidInt("Enter Unique Costume Code (e.g., 110): ");
                if (codeIndex.search(code) != nullptr) {
                    cout << "  [Error] Code " << code << " already exists! Duplicate keys are not allowed.\n";
                    break;
                }
                string name, cat, size;
                cout << "Enter Costume Name: ";
                getline(cin, name);
                cout << "Enter Category: ";
                getline(cin, cat);
                cout << "Enter Size (S/M/L/XL): ";
                getline(cin, size);
                double price = getValidDouble("Enter Rental Price (EGP): ");

                addCostumeToSystem(inventory, codeIndex, code, name, cat, size, price);
                break;
            }

            case 2: {
                inventory.displayAll();
                break;
            }

            case 3: {
                if (codeIndex.isEmpty()) {
                    cout << "  [Empty] No costumes in the workshop to search.\n";
                    break;
                }
                int code = getValidInt("Enter Costume Code to search in BST: ");
                Costume* found = codeIndex.search(code);
                if (found != nullptr) {
                    cout << "  [BST Match Found] ";
                    found->display();
                } else {
                    cout << "  [Not Found] No costume exists with code " << code << ".\n";
                }
                break;
            }

            case 4: {
                int code = getValidInt("Enter Costume Code to update: ");
                Costume* found = codeIndex.search(code);
                if (found == nullptr) {
                    cout << "  [Not Found] Costume code " << code << " does not exist.\n";
                    break;
                }
                cout << "Current Record: ";
                found->display();
                double newPrice = getValidDouble("Enter New Rental Price (EGP): ");
                string newSize;
                cout << "Enter New Size (S/M/L/XL): ";
                getline(cin, newSize);

                found->setRentPrice(newPrice);
                found->setSize(newSize);
                cout << "  [Updated] Record synchronized across BST and Linked List!\n";
                break;
            }

            case 5: {
                if (inventory.isEmpty()) {
                    cout << "  [Empty] Inventory is already empty.\n";
                    break;
                }
                int code = getValidInt("Enter Costume Code to delete: ");
                Costume* found = codeIndex.search(code);
                if (found == nullptr) {
                    cout << "  [Not Found] Costume code " << code << " does not exist.\n";
                    break;
                }
                // Integrity rule: prevent deleting costumes currently active in Queue, Rented, or Stack
                if (found->getStatus() != "Available") {
                    cout << "  [Action Blocked] Cannot delete costume while status is '"
                         << found->getStatus() << "'. It must be 'Available' first.\n";
                    break;
                }
                codeIndex.remove(code);
                inventory.deletewithcode(code);
                cout << "  [Deleted] Costume " << code << " removed from both BST and Linked List.\n";
                break;
            }

            case 6: {
                // WORKFLOW 1 (STEP A): BST Lookup -> Enqueue Preparation Request -> Update Status
                int code = getValidInt("Enter Costume Code requested by customer: ");
                Costume* found = codeIndex.search(code);
                if (found == nullptr) {
                    cout << "  [Not Found] Costume code " << code << " does not exist.\n";
                    break;
                }
                if (found->getStatus() != "Available") {
                    cout << "  [Unavailable] Costume is currently '" << found->getStatus() << "'.\n";
                    break;
                }
                string custName;
                cout << "Enter Customer Name: ";
                getline(cin, custName);

                PrepareRequest req = {nextRequestID++, code, custName, found->getName()};
                prepQueue.enqueue(req);
                found->setStatus("In Preparation");

                cout << "  [Enqueued] Request #" << req.requestID << " added to Preparation Queue (FIFO).\n";
                cout << "  [Status Updated] Costume " << code << " is now 'In Preparation'.\n";
                break;
            }

            case 7: {
                // WORKFLOW 1 (STEP B): Dequeue Oldest Request -> Update Costume to Rented
                PrepareRequest processed;
                if (!prepQueue.dequeue(processed)) {
                    cout << "  [Empty Queue] No costume preparation requests waiting.\n";
                    break;
                }
                Costume* c = codeIndex.search(processed.costumeCode);
                if (c != nullptr) {
                    c->setStatus("Rented");
                }
                cout << "  [Dequeued & Completed] Request #" << processed.requestID
                     << " for " << processed.costumerName << " is ready!\n";
                cout << "  [Status Updated] Costume " << processed.costumeCode
                     << " (" << processed.costumeName << ") is now 'Rented'.\n";
                break;
            }

            case 8: {
                // WORKFLOW 2 (STEP A): Customer Returns Costume -> Push to Return Stack
                int code = getValidInt("Enter Returned Costume Code: ");
                Costume* found = codeIndex.search(code);
                if (found == nullptr) {
                    cout << "  [Not Found] Costume code " << code << " does not exist.\n";
                    break;
                }
                if (found->getStatus() != "Rented") {
                    cout << "  [Invalid Return] Costume status is '" << found->getStatus()
                         << "'. Only 'Rented' costumes can be returned.\n";
                    break;
                }
                string custName, note;
                cout << "Enter Returning Customer Name: ";
                getline(cin, custName);
                cout << "Enter Condition Note (e.g., Good / Needs Steaming): ";
                getline(cin, note);

                ReturnPile rec = {code, found->getName(), custName, note};
                returnStack.push(rec);
                found->setStatus("Returned - Needs Cleaning");

                cout << "  [Pushed to Stack] Costume " << code << " placed on top of Return Bin (LIFO).\n";
                break;
            }

            case 9: {
                // WORKFLOW 2 (STEP B): Pop Most Recent Return -> Inspect/Clean -> Restock
                ReturnPile inspected;
                if (!returnStack.pop(inspected)) {
                    cout << "  [Empty Stack] No returned costumes in the return bin.\n";
                    break;
                }
                Costume* c = codeIndex.search(inspected.costumeCode);
                if (c != nullptr) {
                    c->setStatus("Available");
                }
                cout << "  [Popped & Restocked] Inspected & cleaned '" << inspected.costumeName
                     << "' (Code: " << inspected.costumeCode << ").\n";
                cout << "  [Status Updated] Costume is now 'Available' for rent again!\n";
                break;
            }

            case 10: {
                PrepareRequest nextPrep;
                if (prepQueue.peakfront(nextPrep)) {
                    cout << "\n[Next in Queue (front)] Req #" << nextPrep.requestID
                         << " - " << nextPrep.costumerName << " (Code " << nextPrep.costumeCode << ")\n";
                }
                prepQueue.displayQueue();

                ReturnPile topReturn;
                if (returnStack.peak(topReturn)) {
                    cout << "\n[Top of Return Stack (peek)] Code " << topReturn.costumeCode
                         << " - " << topReturn.costumeName << " (Note: " << topReturn.condition << ")\n";
                }
                returnStack.displayStack();
                break;
            }

            case 11: {
                inventory.SortByPrice();
                break;
            }

            case 12: {
                codeIndex.displayInorder();
                codeIndex.displayPreorder();
                break;
            }

            case 0: {
                cout << "Exiting Costume Rental Workshop System. Releasing memory safely...\n";
                break;
            }

            default: {
                cout << "  [Invalid Choice] Please select a number between 0 and 12.\n";
            }
        }
    } while (choice != 0);

    return 0;
}
