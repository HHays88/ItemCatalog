// === Header Guards and Libraries ===
// prevent duplicate definitions, provide standard C++ functionality

#ifndef DECLARATIONS_H
#define DECLARATIONS_H

#include <string>
#include <vector>

// === Item Attributes ===
// define item attributes

struct Item {
	int itemId;
	std::string itemName;
	std::string description;
	std::string itemType;
	std::string usableBy;
	std::vector<std::string> tags;
};

// === Binary Search Tree ===
// declare nodes and tree operations

	// BSTNode Constructor
struct BSTNode {
    int itemId;
    int vectorIndex;

    BSTNode* left;
    BSTNode* right;

    BSTNode(int id, int index);
};

	// BST Constructor
class BinarySearchTree {
private:
    BSTNode* root;
	
	// private helper functions
    BSTNode* insertNode(BSTNode* node,
                       int itemId, int index);

    int searchNode(BSTNode* node,
                   int itemId) const;

    void traverseNode(BSTNode* node,
                      std::vector<int>& indices) const;

    void deleteTree(BSTNode* node);

public:
    BinarySearchTree();
    ~BinarySearchTree();

	// public functions
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    void insert(int itemId, int index);
    int search(int itemId) const;
	
    std::vector<int> inOrderTraversal() const;

    void clear();
    void rebuild(const std::vector<Item>& items);
};

// === Sorting Algorithms ===
// declare algorithms and sorting options

enum class SortField {
    ID,
    NAME,
    TYPE,
    USABLE_BY
};

enum class SortOrder {
    ASCENDING,
    DESCENDING
};

class Algorithms {
private:
    static bool compareItems(
        const Item& first,
        const Item& second,
        SortField field,
        SortOrder order);

public:
    static void insertionSort(
        std::vector<Item>& items,
        SortField field,
        SortOrder order);

    static void selectionSort(
        std::vector<Item>& items,
        SortField field,
        SortOrder order);
};

// === File Handler ===
// declare CSV operations and separate CSV processing
// from catalog management

class FileHandler {
private:
    static std::vector<std::string> parseCSVLine(
        const std::string& line);

    static std::vector<std::string> parseTags(
        const std::string& tags);

    static std::string formatTags(
        const std::vector<std::string>& tags);

    static std::string escapeCSVField(
        const std::string& field);

public:
    static bool loadCSV(
        const std::string& filename,
        std::vector<Item>& items);

    static bool saveCSV(
        const std::string& filename,
        const std::vector<Item>& items);
};

// === Item Catalog ====
// coordinates components and declares catalog management, 
// searching, and filtering

class ItemCatalog {
private:
    std::vector<Item> items;
    std::vector<Item> savedItems;

    BinarySearchTree itemIndex;

    std::string filename;

    int generateItemId() const;

    static std::string toLowerCase(
        const std::string& text);

public:
    ItemCatalog(const std::string& filename);

    // File management
    bool load();
    bool save();
    void discardChanges();

    // Item management
    int addItem(Item item);
    bool deleteItem(int itemId);
    bool modifyItem(int itemId, const Item& updatedItem);

    // Searching
    const Item* searchById(int itemId) const;

    std::vector<Item> searchByName(
        const std::string& name) const;

    std::vector<Item> searchByTag(
        const std::string& tag) const;

    // Filtering
    std::vector<Item> filterByType(
        const std::string& type) const;

    std::vector<Item> filterByUsableBy(
        const std::string& user) const;

    // Catalog access
    std::vector<Item> getAllItems() const;
    const std::vector<Item>& getItems() const;
    std::vector<Item> getItemsById() const;
};

#endif
