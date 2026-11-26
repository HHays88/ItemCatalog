#include "Declarations.h"
#include <utility>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <unordered_set>
#include <cctype>
#include <limits>

// === BINARY SEARCH TREE ===

	// BSTNode Constructor does not determine location
	// in tree, that is handled by BST Insertion algorithm
BSTNode::BSTNode(int id, int index)
    : itemId(id),
      vectorIndex(index),
      left(nullptr),
      right(nullptr) {
}	

	// BST Constructor
BinarySearchTree::BinarySearchTree()
    : root(nullptr) {
}

	// BST Destructor and cleanup
BinarySearchTree::~BinarySearchTree() {
    clear();
}

void BinarySearchTree::clear() {
    deleteTree(root);
    root = nullptr;
}

void BinarySearchTree::deleteTree(BSTNode* node) {
    if (node == nullptr) {
        return;
    }
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}
	// BST Insertion
	// itemId is node location in the BST while index is position in catalog vector
void BinarySearchTree::insert(int itemId, int index) {
    root = insertNode(root, itemId, index);
}

BSTNode* BinarySearchTree::insertNode(
    BSTNode* node, int itemId, int index) {
	// create new node if root is empty
    if (node == nullptr) {
        return new BSTNode(itemId, index);
    }
	// insert into left subtree
    if (itemId < node->itemId) {
        node->left = insertNode(
            node->left, itemId, index);
    } // insert into right subtree
    else if (itemId > node->itemId) {
        node->right = insertNode(
            node->right, itemId, index);
    }
    return node;
}

	// BST Search
	// public function
int BinarySearchTree::search(int itemId) const {
    return searchNode(root, itemId);
}

int BinarySearchTree::searchNode(
    BSTNode* node, int itemId) const {
	// base case, item not found
    if (node == nullptr) {
        return -1;
    }
	// base case, item found
    if (itemId == node->itemId) {
        return node->vectorIndex;
    }
	// search left subtree
    if (itemId < node->itemId) {
        return searchNode(node->left, itemId);
    }
	// search right subtree
    return searchNode(node->right, itemId);
}

	// In-Order Traversal
	std::vector<int> BinarySearchTree::inOrderTraversal() const {
    std::vector<int> indices;
    traverseNode(root, indices);
    return indices;
}

void BinarySearchTree::traverseNode(
    BSTNode* node, std::vector<int>& indices) const {
    if (node == nullptr) {
        return;
    }
    traverseNode(node->left, indices);
    indices.push_back(node->vectorIndex);
    traverseNode(node->right, indices);
}	

	// BST Rebuilding
void BinarySearchTree::rebuild(
    const std::vector<Item>& items) {
    clear();
    for (int i = 0; i < static_cast<int>(items.size()); i++) {
        insert(items[i].itemId, i);
    }
}


// === SORTING ALGORITHMS ===
	// Compare Items compares according to selected parameters
bool Algorithms::compareItems(
    const Item& first,
    const Item& second,
    SortField field,
    SortOrder order) {
    int comparison = 0;
    switch (field) {
        case SortField::ID:
            if (first.itemId < second.itemId) {
                comparison = -1;
            }
            else if (first.itemId > second.itemId) {
                comparison = 1;
            }
            break;
        case SortField::NAME:
            comparison = first.itemName.compare(second.itemName);
            break;
        case SortField::TYPE:
            comparison = first.itemType.compare(second.itemType);
            break;
        case SortField::USABLE_BY:
            comparison = first.usableBy.compare(second.usableBy);
            break;
    }
    if (order == SortOrder::ASCENDING) {
        return comparison < 0;
    }
    return comparison > 0;
}
	
	// Both sorting algorithms use the compare function, so every sorting
	// option does not need separate algorithms implemented
void Algorithms::insertionSort(
    std::vector<Item>& items,
    SortField field,
    SortOrder order) {
    for (int i = 1; i < static_cast<int>(items.size()); i++) {
        Item key = items[i];
        int j = i - 1;
        while (j >= 0 &&
               compareItems(key, items[j], field, order)) {
            items[j + 1] = items[j];
            j--;
        }
        items[j + 1] = key;
    }
}

void Algorithms::selectionSort(
    std::vector<Item>& items,
    SortField field,
    SortOrder order) {
    int size = static_cast<int>(items.size());
    for (int i = 0; i < size - 1; i++) {
        int selectedIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (compareItems(items[j],
                             items[selectedIndex],
                             field, order)) {
                selectedIndex = j;
            }
        }
        if (selectedIndex != i) {
            std::swap(items[i], items[selectedIndex]);
        }
    }
}


// === FILE HANDLING ===
// Normal commas separate fields unless inside quotation marks
std::vector<std::string> FileHandler::parseCSVLine(
    const std::string& line) {
    std::vector<std::string> fields;
    std::string field;
    bool insideQuotes = false;
    for (size_t i = 0; i < line.size(); i++) {
        char character = line[i];
        if (character == '"') {
            if (insideQuotes &&
                i + 1 < line.size() &&
                line[i + 1] == '"') {
                field += '"';
                i++;
            }
            else {
                insideQuotes = !insideQuotes;
            }
        }
        else if (character == ',' && !insideQuotes) {
            fields.push_back(field);
            field.clear();
        }
        else {
            field += character;
        }
    }
    if (insideQuotes) {
        throw std::invalid_argument("Unclosed CSV quotation");
    }
    fields.push_back(field);
    return fields;
}

// Tag conversion between pipe-separated string in CSV to vector in program
std::vector<std::string> FileHandler::parseTags(
    const std::string& tags) {
    std::vector<std::string> result;
    std::stringstream stream(tags);
    std::string tag;
    while (std::getline(stream, tag, '|')) {
        if (!tag.empty()) {
            result.push_back(tag);
        }
    }
    return result;
}

std::string FileHandler::formatTags(
    const std::vector<std::string>& tags) {
    std::string result;
    for (size_t i = 0; i < tags.size(); i++) {
        if (i > 0) {
            result += "|";
        }
        result += tags[i];
    }
    return result;
}

std::string FileHandler::escapeCSVField(
    const std::string& field) {
    if (field.find_first_of(",\"\n\r") ==
        std::string::npos) {
        return field;
    }
    std::string escaped = "\"";
    for (char character : field) {
        if (character == '"') {
            escaped += "\"\"";
        }
        else {
            escaped += character;
        }
    }
    escaped += "\"";
    return escaped;
}

// Record data into temporary vector "loadedItems" so original vector only
// updates after entire file is read so partially loaded data doesn't
// replace the master catalog.
bool FileHandler::loadCSV(
    const std::string& filename,
    std::vector<Item>& items) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    std::vector<Item> loadedItems;
    std::unordered_set<int> usedIds;
    std::string line;
    // Read and validate the CSV header
    if (!std::getline(file, line)) {
        return false;
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    if (line !=
        "itemId,itemName,description,itemType,usableBy,tags") {
        return false;
    }
    // Read item records
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }
        try {
            std::vector<std::string> fields =
                parseCSVLine(line);
            if (fields.size() != 6) {
                return false;
            }
            Item item;
            size_t charactersProcessed = 0;
            item.itemId = std::stoi(
                fields[0], &charactersProcessed);
            // Validate the item ID
            if (charactersProcessed != fields[0].size() ||
                item.itemId <= 0 ||
                usedIds.count(item.itemId) > 0) {
                return false;
            }
            item.itemName = fields[1];
            item.description = fields[2];
            item.itemType = fields[3];
            item.usableBy = fields[4];
            item.tags = parseTags(fields[5]);
            usedIds.insert(item.itemId);
            loadedItems.push_back(item);
        }
        catch (const std::invalid_argument&) {
            return false;
        }
        catch (const std::out_of_range&) {
            return false;
        }
    }
    if (file.bad() || !file.eof()) {
        return false;
    }
    items = loadedItems;
    return true;
}

bool FileHandler::saveCSV(
    const std::string& filename,
    const std::vector<Item>& items) {
    // Reject fields that cannot be loaded by single-line CSV parser.
    for (const Item& item : items) {
        if (item.itemName.find_first_of("\r\n") != std::string::npos ||
            item.description.find_first_of("\r\n") != std::string::npos ||
            item.itemType.find_first_of("\r\n") != std::string::npos ||
            item.usableBy.find_first_of("\r\n") != std::string::npos) {
            return false;
        }
        for (const std::string& tag : item.tags) {
            if (tag.empty() ||
                tag.find_first_of("|\r\n") != std::string::npos) {
                return false;
            }
        }
    }
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    // Write the CSV header
    file << "itemId,itemName,description,"
         << "itemType,usableBy,tags\n";
    // Write item records
    for (const Item& item : items) {
        file << item.itemId << ","
             << escapeCSVField(item.itemName) << ","
             << escapeCSVField(item.description) << ","
             << escapeCSVField(item.itemType) << ","
             << escapeCSVField(item.usableBy) << ","
             << escapeCSVField(formatTags(item.tags))
             << "\n";
    }
    file.close();
    return !file.fail();
}

// === ITEM CATALOG ===
// Constructor
ItemCatalog::ItemCatalog(const std::string& filename)
    : filename(filename) {
}

// Load catalog
bool ItemCatalog::load() {
    if (!FileHandler::loadCSV(filename, items)) {
        return false;
    }
    savedItems = items;
    itemIndex.rebuild(items);
    return true;
}

// Save catalog
bool ItemCatalog::save() {
    if (!FileHandler::saveCSV(filename, items)) {
        return false;
    }
    savedItems = items;
    return true;
}

// Discard unsaved changes
void ItemCatalog::discardChanges() {
    items = savedItems;
    itemIndex.rebuild(items);
}

// Generate the next available item ID
// If the highest ID item gets deleted, that ID can be reused, but
// any IDs below the highest do not get filled. This means I don't
// have to have an external method to store the next ID.
int ItemCatalog::generateItemId() const {
    int highestId = 0;
    for (const Item& item : items) {
        if (item.itemId > highestId) {
            highestId = item.itemId;
        }
    }
    if (highestId == std::numeric_limits<int>::max()) {
        return -1;
    }
    return highestId + 1;
}

// CRUD OPERATIONS
// Create an item
int ItemCatalog::addItem(Item item) {
    int newId = generateItemId();
    if (newId == -1) {
        return -1;
    }
    item.itemId = newId;
    items.push_back(item);
    itemIndex.insert(
        item.itemId,
        static_cast<int>(items.size()) - 1);
    return item.itemId;
}

// Delete an item
bool ItemCatalog::deleteItem(int itemId) {
    int index = itemIndex.search(itemId);
    if (index == -1) {
        return false;
    }
    items.erase(items.begin() + index);
    itemIndex.rebuild(items);
    return true;
}

// Modify an item
bool ItemCatalog::modifyItem(
    int itemId, const Item& updatedItem) {
    int index = itemIndex.search(itemId);
    if (index == -1) {
        return false;
    }
    items[index] = updatedItem;
    // Preserve the original item ID
    items[index].itemId = itemId;
    return true;
}

// Read an item by ID
const Item* ItemCatalog::searchById(int itemId) const {
    int index = itemIndex.search(itemId);
    if (index == -1) {
        return nullptr;
    }
    return &items[index];
}

// CASE CONVERSION IN SEARCHES
// Convert text to lowercase
std::string ItemCatalog::toLowerCase(
    const std::string& text) {
    std::string result = text;
    for (char& character : result) {
        character = static_cast<char>(
            std::tolower(
                static_cast<unsigned char>(character)));
    }
    return result;
}

// Search by item name
std::vector<Item> ItemCatalog::searchByName(
    const std::string& name) const {
    std::vector<Item> results;
    std::string searchTerm = toLowerCase(name);
    for (const Item& item : items) {
        std::string itemName =
        toLowerCase(item.itemName);
    if (itemName.find(searchTerm)
            != std::string::npos) {
            results.push_back(item);
        }
    }
    return results;
}

// Search by tag
std::vector<Item> ItemCatalog::searchByTag(
    const std::string& tag) const {
    std::vector<Item> results;
    std::string searchTerm = toLowerCase(tag);
    for (const Item& item : items) {
        for (const std::string& itemTag : item.tags) {
            std::string lowerTag =
				toLowerCase(itemTag);
    		if (lowerTag.find(searchTerm)
                != std::string::npos) {
                results.push_back(item);
                break;
            }
        }
    }
    return results;
}

// FILTERING
// Filter by item type
std::vector<Item> ItemCatalog::filterByType(
    const std::string& type) const {
    std::vector<Item> results;
    std::string searchType = toLowerCase(type);
    for (const Item& item : items) {
        std::string itemType =
    		toLowerCase(item.itemType);
		if (itemType == searchType)
            results.push_back(item);
        }
    return results;
}

// Filter by usableBy
std::vector<Item> ItemCatalog::filterByUsableBy(
    const std::string& user) const {
    std::vector<Item> results;
    std::string searchUser = toLowerCase(user);
    for (const Item& item : items) {
        std::string usableBy =
        	toLowerCase(item.usableBy);
        if (usableBy == searchUser)
        results.push_back(item);
        }
    return results;
}

// CATALOG RETRIEVAL
// Retrieve a copy of the entire catalog
std::vector<Item>
ItemCatalog::getAllItems() const {
    return items;
}
const std::vector<Item>&
ItemCatalog::getItems() const {
    return items;
}

// Retrieve items in ascending ID order using the BST
std::vector<Item> ItemCatalog::getItemsById() const {
    std::vector<Item> results;
    std::vector<int> indices =
        itemIndex.inOrderTraversal();
    for (int index : indices) {
        results.push_back(items[index]);
    }
    return results;
}