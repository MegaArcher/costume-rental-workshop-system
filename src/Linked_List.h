#ifndef Linked_List_H
#define Linked_List_H

#include<iostream>
#include<string>
using namespace std;

class Costume {
    private:
        int code;
        double RentPrice;
        string name;
        string size;
        string status;
        string category;
        //normal constructor
    public:

        Costume() {
            code = 0;
            name = "";
            category ="";
            size = "M";
            RentPrice = 0.0;
            status = "Available";
        }

        Costume(int c, string n, string g, string s, double p){
        code = c;
        name = n;
        category = g;
        size = s;
        RentPrice = p;
        status = "Available";
        }//tis a constructor with parameters

        int getCode() const {return code; }
        double getRentPrice() const {return RentPrice; }
        string getName () const {return name; }
        string getCategory () const {return category; }
        string getSize () const {return size; }
        string getStatus () const {return status; }
        //get functions or getters for short

        void setName(string n) { name = n; }
        void setCategory(string g) { category = g; }
        void setSize(string s) { size = s; }
        void setStatus(string sts) { status = sts;}
        void setRentPrice(double p) { RentPrice = p; }
        //setters for changing and editing info also for moving data from one place to another
        
        void display() const{
            cout << "Code: " << code
                 << " | Name: " << name
                 << " | Category: " << category
                 << " | Size: " << size
                 << " | price " << RentPrice << " EGP"
                 << " | Status: [" << status << "]" << endl;
        }
};
 
// Next part : is singly linked list that stores the full costume inventory

class Inventory {
    public:
        Costume* data;
        Inventory* next;

        Inventory(Costume* c){
            data = c;
            next = nullptr;
        }
};

class CostumeLinkedList {
    private:
        Inventory* head;
        int count;

    public:
        CostumeLinkedList() {
            head = nullptr;
            count = 0;
        }

        ~CostumeLinkedList() {
            Inventory* current = head;
            while (current != nullptr) {
                Inventory* temp = current;
                current = current->next;
                delete temp->data;
                delete temp;
            }//delete everything, free up space nodes and objects
        }

            bool isEmpty() const {
                return head == nullptr;
            }

            int getSize() const {
                return count;
            }

            void addCostume(Costume* newCostume) {
                Inventory* NewNode = new Inventory(newCostume);
                if (head == nullptr) {
                    head = NewNode;
                }
                else{
                    Inventory* temp = head;
                    while ( temp->next != nullptr) {
                        temp = temp-> next;
                    }
                    temp->next = NewNode;
                }
                count++;
            }

        Costume* SearchCode(int code) const {
            Inventory* temp = head;
            while (temp != nullptr) {
                if (temp->data->getCode() == code ){
                    return temp->data;
                } 
                temp = temp->next;
            }//this searches for the costume by its given code and if its not found it returns nullptr
            return nullptr;
        }

        bool deletewithcode(int code) {
            if (head == nullptr){
                return false;
            }
            
            if (head->data->getCode() == code) {
                Inventory* temp = head;
                head = head->next;
                delete temp->data;
                delete temp;
                count--;
                return true;
            }//this is a case if needed to delete only the head node

            Inventory* prev = head;
            Inventory* current = head->next;
            while (current != nullptr) {
                if (current->data->getCode() == code) {
                    prev->next = current->next;
                    delete current->data;
                    delete current;
                    count--;
                    return true;
                }
                prev = current;
                current = current->next;
            }//this case is for deleting a middle or an end node
            return false;
        }

        void displayAll() const {
            if (isEmpty()) {
                cout << "[ Inventory is currently Empty. ]" << endl;
                return;
            }
            cout << "\n Costume Inventory (TOTAL: " << count << ")" << endl;
            Inventory* temp = head;
            while (temp != nullptr) {
                temp->data->display();
                temp = temp->next;
            }
        }

        //this next part is not required but i wanted to do it
        //i use bubble sort to sort the items by price

        void SortByPrice() const {
            if (isEmpty()) {
                cout << " [Inventory is empty. Nothing to sort]" << endl; 
                return;
            }

            Costume** arr = new Costume*[count];
            Inventory* temp = head;
            for(int i = 0; i < count; i++){
                arr[i] = temp->data;
                temp = temp->next;
            }

            for (int i = 0; i < count - 1; i++) {
                bool swapped = false;
                for (int j = 0; j < count - i - 1; j++) {
                    if (arr[j]->getRentPrice() > arr[j +1]->getRentPrice()) {
                       Costume* swapTemp = arr[j];
                            arr[j] = arr[j + 1];
                                arr[j + 1] = swapTemp;
                            swapped = true;
                    }//standard bubble sort 
                }
                if (!swapped) break; //breaks if its already sorted
            }

            cout << "\n Inventory Sorted by Rental Price (low to high)" << endl;
            for (int i = 0; i < count; i++) {
                arr[i]->display();
            }//display sorted result

            delete[] arr;
        }//frees temporary pointer array
};



#endif
