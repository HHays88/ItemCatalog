======= ItemCatalog.dev =======

Virtual Petsite Master Item Catalog



======= Description =======

This catalog uses a CSV file to store definitions about items available on the virtual pet website I’m building, without tracking quantities and ownership. Items in this catalog can be searched or sorted using arrays, vectors, insertion sort, selection sort, and binary search tree algorithms.



======= Tech Foundation =======

* Language: C++
* Data Storage: CSV file
* Primary Data Structure: vector<Item>
* Additional Structures: Binary Search Tree (BST)
* Algorithms: Insertion Sort, Selection Sort, BST insertion/search/traversal
* Purpose: Create, organize, search, sort, and maintain item definitions for a virtual pet website
* Organization: multiple files to separate responsibilities



======= How It Works =======

1. Program starts

2\. CSV file read and loaded into a vector<Items>†¹

3\. BST index built by itemId†²

4\. Main Menu has ten choices:

* View All Items lists all items in the database
* Search Items by ID, Name, or tag†³
* Filter Items by Type or UsableBy then by further listed attributes
* Sort Items†⁴ by Insertion Sort, Selection Sort, or BST In-Order Traversal (ID Ascending)
* Add Item via user input with text and option selections
* Modify Item†⁵ by entering ID, selecting field(s) to modify, applying the changes, returning to the main menu, and saving changes to update the csv file
* Delete Item by entering the ID and confirming
* Save Changes will update the csv
* Discard Changes will not update the csv
* Exit program closes the console



†¹ A vector holds the primary collection of items read from a CSV file upon launch. Searching, filtering, and sorting will not modify the CSV. A saved backup vector is used for management operations so that unsaved changes don’t alter the master collection in the CSV. Sorting and filtering operate on copies of the working catalog, preventing changes affecting the master copy.

†² The BST index is rebuilt after catalog changes to keep the index synchronized when items are added or deleted.

†³ Tags use a Nested Linear Search. The outer loop searches for items with tags; inner loop examines tags for matches

†⁴ Sorting the entire catalog or search results uses Insertion Sort or Selection Sort

†⁵ Modifications use a temporary working vector that is discarded if changes are not saved. If changes are saved, the master vector is updated and the BST is synchronized. After modifying items the user is returned to the Main Menu



======= Item Structure =======

Attribute	Data Type		Purpose

itemId		int, not null		Unique identifier

itemName	string, not null	Name of item

Description	string, not null	Describes the item

itemType	string, not null	Describes what kind of item it is

usableBy	string, can be null	Describes who can use the item

tags		vector<string> tag	Holds multiple tags for customizable search and sort





======= Project Architecture =======

* Main.cpp

Responsible for user-interactions and controlling program flow.



* Declarations.h

Organized into sections, contains all definitions and declarations for easier .cpp referencing. Describes what exists and available operations.



* Implementations.cpp

Organized into matching section order as Declarations.h, holds all functions needed to run the internal functions of the app. Describes how operations work.



* Items.csv

Stores the master item definitions using commas to separate fields and the pipe, |, to separate tags into a vector<string> structure.



======= Limitations for this project =======

* Each item is limited to one line in the CSV, which means descriptions also cannot be multiple lines of text.
* Invalid records cause loading to fail instead of skipping silently
* Saving does not have atomic, failure-resistant methods and directly overwrites the destination file.
* BST is not self-balancing since the project is a small scope. In a live production I would absolutely have it self balancing to avoid degeneration and increased recursion depth if the items are inserted in sorted order.
* Despite “system(“cls”)” being exclusive to Windows, I’m keeping this method to clear the screen because it works and doesn’t allow user input or introduce security risks.



======= Credits and References =======

This was my Data Structures final project. I gave the project instructions to ChatGPT and explained my idea of using an item catalogue for a virtual pet website to demonstrate the required structures and methods. I then compared how my favorite virtual pet games (Neopets and Flight Rising) manage their items and item databases for users to peruse, pointing out pain points and features I wanted available in mine. Next was determining the item attributes, comparing implementation methods, and other research until I had a solid prompt to put into a fresh chat to avoid the drift and hallucinations that were starting to appear in that discussion.



The 'Description', 'Tech Foundation', 'How it Works', and 'Item Structure' sections is the full prompt I submitted to the new chat to build this project on before allowing the AI to generate any code. The project architecture was my decision as I did not like the suggested seven files structure; I wanted a simple design of references in one place, managing the data in a second, creating the interface in a third, and storing the csv in a fourth. The limitations are notes the AI gave me as I implemented and tested the files that I thought were important to point out. The flow charts are from the AI explaining each section I was implementing and answering questions if I became confused. Comments in the code are mostly mine, added to help me keep track of what part of the code is doing what or explaining why I did something a particular way for my professor's benefit. After fixing an issue of the screen not clearing properly and learning from user error not saving properly to update the CSV, I verified all functions ran properly. 



My last step building this program was to have Copilot examine the code and grade if it was “AI slop” and help make improvements. The improvements I agreed to make were 

* Clean up repeated lowercase conversions in ‘implementations.cpp’ inside loops that repeatedly convert strings

&#x09;searchByName()

&#x09;searchByTag()

&#x09;filterByType()

&#x09;filterByUsableBy()

* Add another accessor to getItems() method in ‘declarations.h’
* Use catalog.getItems().size() when the user only needs the count or catalog.getAllItems() to intentionally create a copy in implementations.cpp and main.cpp



