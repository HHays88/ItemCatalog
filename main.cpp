#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include "Declarations.h"

using namespace std;

// === INPUT VALIDATION ===

string readLine(const string& prompt) {
    cout << prompt;
    string input;
    if (!getline(cin, input)) {
        cout << "\nInput closed. Exiting program.\n";
        exit(EXIT_FAILURE);
    }
    return input;
}

string trim(const string& text) {
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

string readRequiredText(const string& prompt) {
    while (true) {
        string input = trim(readLine(prompt));
        if (!input.empty()) {
            return input;
        }
        cout << "Input cannot be empty.\n";
    }
}

int readInteger(const string& prompt,
                int minimum, int maximum) {
    while (true) {
        string input = readLine(prompt);
        stringstream stream(input);
        int value;
        char extra;
        if (stream >> value &&
            !(stream >> extra) &&
            value >= minimum &&
            value <= maximum) {
            return value;
        }
        cout << "Enter a valid number between "
             << minimum << " and "
             << maximum << ".\n";
    }
}

int readItemId() {
    while (true) {
        string input = readLine("Enter item ID: ");
        stringstream stream(input);
        int id;
        char extra;
        if (stream >> id &&
            !(stream >> extra) &&
            id > 0) {
            return id;
        }
        cout << "Enter a valid positive item ID.\n";
    }
}

bool confirm(const string& prompt) {
    while (true) {
        string input = trim(
            readLine(prompt + " (Y/N): "));
        if (input == "Y" || input == "y") {
            return true;
        }
        if (input == "N" || input == "n") {
            return false;
        }
        cout << "Please enter Y or N.\n";
    }
}

// === DISPLAY FUNCTIONS ===

void clearScreen() {
    system("cls");
}

void pauseScreen() {
    readLine("\nPress Enter to return to the main menu...");
}

string displayTags(const vector<string>& tags) {
    if (tags.empty()) {
        return "None";
    }
    string result;
    for (size_t i = 0; i < tags.size(); i++) {
        if (i > 0) {
            result += ", ";
        }
        result += tags[i];
    }
    return result;
}


string fitColumn(const string& text, size_t width) {
    if (text.size() <= width) {
        return text;
    }
    return text.substr(0, width - 3) + "...";
}

void displayItem(const Item& item) {
    cout << "\n----------------------------------------\n";
    cout << "Item ID:     " << item.itemId << "\n";
    cout << "Name:        " << item.itemName << "\n";
    cout << "Description: " << item.description << "\n";
    cout << "Type:        " << item.itemType << "\n";
    cout << "Usable By:   "
         << (item.usableBy.empty()
             ? "Not Applicable" : item.usableBy)
         << "\n";
    cout << "Tags:        "
         << displayTags(item.tags) << "\n";
    cout << "----------------------------------------\n";
}

void displayItems(const vector<Item>& items) {
    if (items.empty()) {
        cout << "\nNo matching items found.\n";
        return;
    }
    cout << "\n" << string(75, '-') << "\n";
    cout << left
         << setw(12) << "ID"
         << setw(30) << "Item Name"
         << setw(16) << "Type"
         << setw(17) << "Usable By"
         << "\n";
    cout << string(75, '-') << "\n";
    for (const Item& item : items) {
        cout << left
             << setw(12) << item.itemId
             << setw(30) << fitColumn(item.itemName, 28)
             << setw(16) << fitColumn(item.itemType, 14)
             << setw(17)
             << fitColumn(
                    item.usableBy.empty()
                    ? "N/A" : item.usableBy, 15)
             << "\n";
    }
    cout << string(75, '-') << "\n";
    cout << "Total items: " << items.size() << "\n";
}

// === ITEM INPUT FUNCTIONS ===

string selectItemType() {
    cout << "\nItem Types\n";
    cout << "1. Food\n";
    cout << "2. Material\n";
    cout << "3. Wearable\n";
    cout << "4. Companion\n";
    int choice = readInteger("Select type: ", 1, 4);
    switch (choice) {
        case 1:
            return "Food";
        case 2:
            return "Material";
        case 3:
            return "Wearable";
        case 4:
            return "Companion";
    }
    return "";
}

string selectUsableBy() {
    cout << "\nUsable By\n";
    cout << "1. Pet\n";
    cout << "2. Trainer\n";
    cout << "3. Not Applicable\n";
    int choice = readInteger("Select user: ", 1, 3);
    switch (choice) {
        case 1:
            return "Pet";
        case 2:
            return "Trainer";
        case 3:
            return "";
    }
    return "";
}

vector<string> readTags() {
    vector<string> tags;
    cout << "\nEnter tags separated by | characters.\n";
    cout << "Example: fruit|spring festival|rare\n";
    cout << "Leave blank for no tags.\n";
    string input = readLine("Tags: ");
    stringstream stream(input);
    string tag;
    while (getline(stream, tag, '|')) {
        tag = trim(tag);
        if (!tag.empty()) {
            tags.push_back(tag);
        }
    }
    return tags;
}

Item readItem() {
    Item item;
    // ID will be assigned by ItemCatalog
    item.itemId = 0;
    item.itemName =
        readRequiredText("Item name: ");
    item.description =
        readRequiredText("Description: ");
    item.itemType = selectItemType();
    if (item.itemType == "Material") {
        item.usableBy = "";
        cout << "Usable By: Not Applicable\n";
    }
    else {
        item.usableBy = selectUsableBy();
    }
    item.tags = readTags();
    return item;
}

// === SEARCH MENU ===

void searchMenu(const ItemCatalog& catalog) {
    cout << "\n========== SEARCH ITEMS ==========\n";
    cout << "1. Search by ID\n";
    cout << "2. Search by name\n";
    cout << "3. Search by tag\n";
    cout << "0. Return to main menu\n";
    int choice = readInteger("Enter choice: ", 0, 3);
    switch (choice) {
        case 1: {
            int id = readItemId();
            const Item* item = catalog.searchById(id);
            if (item != nullptr) {
                displayItem(*item);
            }
            else {
                cout << "Item not found.\n";
            }
            break;
        }
        case 2: {
            string name =
                readRequiredText("Enter item name: ");
            displayItems(catalog.searchByName(name));
            break;
        }
        case 3: {
            string tag =
                readRequiredText("Enter tag: ");
            displayItems(catalog.searchByTag(tag));
            break;
        }
        case 0:
            break;
    }
}

// === FILTER MENU ===

void filterMenu(const ItemCatalog& catalog) {
    cout << "\n========== FILTER ITEMS ==========\n";
    cout << "1. Filter by type\n";
    cout << "2. Filter by usable by\n";
    cout << "0. Return to main menu\n";
    int choice = readInteger("Enter choice: ", 0, 2);
    switch (choice) {
        case 1: {
            string type = selectItemType();
            displayItems(catalog.filterByType(type));
            break;
        }
        case 2: {
            string user = selectUsableBy();
            displayItems(catalog.filterByUsableBy(user));
            break;
        }
        case 0:
            break;
    }
}

// === SORT MENU ===

void sortMenu(const ItemCatalog& catalog) {
    cout << "\n========== SORT ITEMS ==========\n";
    cout << "Select sorting algorithm:\n";
    cout << "1. Insertion Sort\n";
    cout << "2. Selection Sort\n";
    cout << "3. BST In-Order Traversal (ID Ascending)\n";
    cout << "0. Return to main menu\n";
    int algorithm = readInteger("Enter choice: ", 0, 3);
    if (algorithm == 0) {
        return;
    }
    if (algorithm == 3) {
        cout << "\nBST In-Order Traversal Results\n";
        displayItems(catalog.getItemsById());
        return;
}
    cout << "\nSelect sorting field:\n";
    cout << "1. Item ID\n";
    cout << "2. Item Name\n";
    cout << "3. Item Type\n";
    cout << "4. Usable By\n";
    int fieldChoice = readInteger("Enter choice: ", 1, 4);
    SortField field = SortField::ID;
    switch (fieldChoice) {
        case 1:
            field = SortField::ID;
            break;
        case 2:
            field = SortField::NAME;
            break;
        case 3:
            field = SortField::TYPE;
            break;
        case 4:
            field = SortField::USABLE_BY;
            break;
    }
    cout << "\nSelect sorting order:\n";
    cout << "1. Ascending\n";
    cout << "2. Descending\n";
    int orderChoice = readInteger("Enter choice: ", 1, 2);
    SortOrder order =
        orderChoice == 1
        ? SortOrder::ASCENDING
        : SortOrder::DESCENDING;
    // Sort a copy, not the master catalog
    vector<Item> results = catalog.getAllItems();
    if (algorithm == 1) {
        Algorithms::insertionSort(results, field, order);
        cout << "\nInsertion Sort Results\n";
    }
    else {
        Algorithms::selectionSort(results, field, order);
        cout << "\nSelection Sort Results\n";
    }
    displayItems(results);
}

// === CRUD MENUS ===
// ========================================

bool addItemMenu(ItemCatalog& catalog) {
    cout << "\n========== ADD ITEM ==========\n";
    Item item = readItem();
    if (!confirm("Add this item?")) {
        cout << "Addition canceled.\n";
        return false;
    }
    int id = catalog.addItem(item);
    if (id == -1) {
        cout << "Unable to generate an item ID.\n";
        return false;
    }
    cout << "Item added successfully.\n";
    cout << "Assigned item ID: " << id << "\n";
    return true;
}

bool modifyItemMenu(ItemCatalog& catalog) {
    cout << "\n========== MODIFY ITEM ==========\n";
    int id = readItemId();
    const Item* found = catalog.searchById(id);
    if (found == nullptr) {
        cout << "Item not found.\n";
        return false;
    }
    displayItem(*found);
    Item updatedItem = *found;
    while (true) {
        cout << "\nSelect field to modify:\n";
        cout << "1. Item Name\n";
        cout << "2. Description\n";
        cout << "3. Item Type\n";
        cout << "4. Usable By\n";
        cout << "5. Tags\n";
        cout << "6. Preview Changes\n";
        cout << "7. Apply Changes\n";
        cout << "0. Cancel Modification\n";
        int choice =
            readInteger("Enter choice: ", 0, 7);
        switch (choice) {
            case 1:
                updatedItem.itemName =
                    readRequiredText("New name: ");
                break;
            case 2:
                updatedItem.description =
                    readRequiredText("New description: ");
                break;
            case 3:
                updatedItem.itemType = selectItemType();
                if (updatedItem.itemType == "Material") {
                    updatedItem.usableBy = "";
                }
                else {
                    updatedItem.usableBy =
                        selectUsableBy();
                }
                break;
            case 4:
                if (updatedItem.itemType == "Material") {
                    cout << "Materials do not have "
                         << "a specified user.\n";
                }
                else {
                    updatedItem.usableBy =
                        selectUsableBy();
                }
                break;
            case 5:
                updatedItem.tags = readTags();
                break;
            case 6:
                displayItem(updatedItem);
                break;
            case 7:
                if (confirm("Apply these changes?")) {
                    if (catalog.modifyItem(id, updatedItem)) {
                        cout << "Item modified successfully.\n";
                        return true;
                    }
                    cout << "Modification failed.\n";
                    return false;
                }
                break;
            case 0:
                cout << "Modification canceled.\n";
                return false;
        }
    }
}

bool deleteItemMenu(ItemCatalog& catalog) {
    cout << "\n========== DELETE ITEM ==========\n";
    int id = readItemId();
    const Item* found = catalog.searchById(id);
    if (found == nullptr) {
        cout << "Item not found.\n";
        return false;
    }
    displayItem(*found);
    if (!confirm("Delete this item?")) {
        cout << "Deletion canceled.\n";
        return false;
    }
    if (catalog.deleteItem(id)) {
        cout << "Item deleted successfully.\n";
        return true;
    }
    cout << "Deletion failed.\n";
    return false;
}

// === SAVE AND DISCARD FUNCTIONS ===

bool saveChanges(ItemCatalog& catalog) {
    if (catalog.save()) {
        cout << "Catalog saved successfully.\n";
        return true;
    }
    cout << "Unable to save catalog.\n";
    return false;
}

void discardChanges(ItemCatalog& catalog) {
    catalog.discardChanges();
    cout << "Unsaved changes discarded.\n";
}

// === MAIN MENU ===

void displayMainMenu(bool unsavedChanges) {
    cout << "\n========================================\n";
    cout << "           VIRTUAL PETSITE\n";
    cout << "         MASTER ITEM CATALOG\n";
    cout << "========================================\n";
    cout << "Status: "
         << (unsavedChanges
             ? "Unsaved Changes"
             : "All Changes Saved")
         << "\n\n";
    cout << "1. View All Items\n";
    cout << "2. Search Items\n";
    cout << "3. Filter Items\n";
    cout << "4. Sort Items\n";
    cout << "5. Add Item\n";
    cout << "6. Modify Item\n";
    cout << "7. Delete Item\n";
    cout << "8. Save Changes\n";
    cout << "9. Discard Changes\n";
    cout << "0. Exit\n";
    cout << "========================================\n";
}

// === MAIN PROGRAM ===

int main() {
    ItemCatalog catalog("Items.csv");
    if (!catalog.load()) {
        cout << "ERROR: Unable to load Items.csv.\n";
        cout << "Verify the file exists and contains "
             << "valid catalog data.\n";
        return 1;
    }
    cout << "Catalog loaded successfully.\n";
    cout << "Items loaded: "
         << catalog.getItems().size() << "\n";
    bool unsavedChanges = false;
    bool running = true;
    while (running) {
    	clearScreen();
        displayMainMenu(unsavedChanges);
        int choice =
            readInteger("Enter choice: ", 0, 9);
            clearScreen();
        switch (choice) {
            case 1:
                displayItems(catalog.getAllItems());
                break;
            case 2:
                searchMenu(catalog);
                break;
            case 3:
                filterMenu(catalog);
                break;
            case 4:
                sortMenu(catalog);
                break;
            case 5:
                if (addItemMenu(catalog)) {
                    unsavedChanges = true;
                }
                break;
            case 6:
                if (modifyItemMenu(catalog)) {
                    unsavedChanges = true;
                }
                break;
            case 7:
                if (deleteItemMenu(catalog)) {
                    unsavedChanges = true;
                }
                break;
            case 8:
                if (!unsavedChanges) {
                    cout << "No unsaved changes.\n";
                }
                else if (saveChanges(catalog)) {
                    unsavedChanges = false;
                }
                break;
            case 9:
                if (!unsavedChanges) {
                    cout << "No unsaved changes.\n";
            }
                else if (confirm("Discard all unsaved changes?")) {
                    discardChanges(catalog);
                    unsavedChanges = false;
                }
                break;
            case 0:
                if (!unsavedChanges) {
                    running = false;
                }
                else {
                    cout << "\nYou have unsaved changes.\n";
                    cout << "1. Save and exit\n";
                    cout << "2. Discard and exit\n";
                    cout << "3. Cancel exit\n";
                    int exitChoice =
                        readInteger("Enter choice: ", 1, 3);
                    if (exitChoice == 1) {
                        if (saveChanges(catalog)) {
                            running = false;
                        }
                    }
                    else if (exitChoice == 2) {
                        discardChanges(catalog);
                        running = false;
                    }
                }
                break;
        }
        if (running) {
        	pauseScreen();
		}
    }

    cout << "\nThank you for using the Master Item Catalog.\n";

    return 0;
}