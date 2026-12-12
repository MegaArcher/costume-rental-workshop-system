# CS212 – Costume Rental Workshop Management System

A modular, menu-driven C++ console application for managing a costume rental workshop. The system integrates custom manual implementations of core data structures (**Singly Linked List**, **Queue**, **Stack**, and **Binary Search Tree**) along with **Bubble Sort** and **BST Search** to synchronize inventory, rental preparation, garment returns, and price reporting.

---

## 1. Project Setup

### Prerequisites
* A C++ compiler supporting C++11 or later (such as **MinGW-w64 `g++`**, Visual Studio Code with C/C++ extensions, Code::Blocks, or Dev-C++).

### Required Project Files
Ensure all five source and header files are saved together in the same folder:
* `Main.cpp` — Main menu-driven application, workflow synchronization, and Bubble Sort reporting.
* `Linked_List.h` — Manual Singly Linked List implementation for primary costume inventory storage.
* `BST.h` — Manual Binary Search Tree implementation for fast costume ID lookup.
* `Queue.h` — Manual FIFO Queue implementation for managing rental preparation requests.
* `Stack.h` — Manual LIFO Stack implementation for handling returned garments awaiting inspection/cleaning.

### Getting the Files
1. Download the repository as a ZIP file (**Code** > **Download ZIP**) and extract it, or clone it using:
   ```bash
   git clone [https://github.com/MegaArcher/costume-rental-workshop-system.git](https://github.com/MegaArcher/costume-rental-workshop-system.git)
