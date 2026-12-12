CS212 - Costume Rental Workshop Management System
Repository: https://github.com/MegaArcher/costume-rental-workshop-system

1. PROJECT SETUP
- Ensure all five source files are in the same folder:
  Main.cpp, Linked_List.h, BST.h, Queue.h, Stack.h
- Requires a C++ compiler supporting C++11 or later (e.g., MinGW-w64 g++).

2. COMPILING THE SOURCE CODE
Open a terminal in the project folder and run:
g++ -static Main.cpp -o workshop.exe

3. RUNNING THE APPLICATION
On Windows, run:
.\workshop.exe

4. USING THE MAIN FUNCTIONALITY
Follow the numbered on-screen menu (options 1 to 13):
- Inventory Management (Singly Linked List): Add, update, delete, and display costumes.
- Fast Lookup (Binary Search Tree): Search costumes by ID in O(log n) average time and view sorted IDs.
- Rental Preparation (FIFO Queue): Enqueue customer rental orders and process them in First-In, First-Out order.
- Garment Returns (LIFO Stack): Push returned costumes for inspection/cleaning and pop the most recent return.
- Price Reporting (Bubble Sort): Sort and display costumes by rental price.
