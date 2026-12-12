#ifndef Stack_H
#define Stack_H //file handeling

#include <iostream>
#include <string>

using namespace std;
//entire next pile stack is for returned clothes to be 
//inspected before returned to the inventory for rent
struct ReturnPile {
    int costumeCode;
    string costumeName;
    string costumerName;
    string condition;
};

class StackPile{
public: 
    ReturnPile data;
    StackPile* next;

    StackPile(ReturnPile rec) {
        data = rec;
        next = nullptr;
    }
};

class ReturnStack {
private:
    StackPile* topPtr;
    int count;

public: 
    ReturnStack() {
        topPtr = nullptr;
        count = 0;
    }

    ~ReturnStack() {
        while (!isEmpty()) {
            ReturnPile dummy;
            pop(dummy);
        } //dummy is a placeholder variable for the pop of destructor
    }

    bool isEmpty() const {
        return topPtr == nullptr;
    }

    int getSize() const {
        return count;
    }

    void push(ReturnPile rec) {
        StackPile* newNode = new StackPile(rec);
        newNode->next = topPtr;
        topPtr = newNode;
        count++;
    }//code now used to push returned clothes back into the pile 
    //rec is the data for the clothes refer to line #22

    bool pop(ReturnPile& poppedrec) {
        if(isEmpty()) {
            return false;
        }
        StackPile* temp = topPtr;
        poppedrec = topPtr->data;
        topPtr = topPtr->next;
        delete temp;
        count--;
        return true;
    }//pops the recently returned costume and put it in inventory

    bool peak(ReturnPile& toprec) const {
        if (isEmpty()) {
            return false;
        }
        toprec = topPtr->data;
        return true;
    }//peaks at the top only without deleting

    void displayStack() const{
        if (isEmpty()) {
            cout << " [No costumes in stack waiting for inspection]" << endl;
            return;
        } //returns only if the stack is empty
        cout << " \n RECENT COSTME RETURNS" << count << endl;
        StackPile* temp = topPtr;
        while (temp != nullptr){
            cout << "--> Code: " << temp->data.costumeCode
                 << " ("<< temp->data.costumeName << ")"
                 << " | Returned by: " << temp->data.costumerName
                 << " | Note: " << temp->data.condition << endl;
            temp = temp->next;
        }//displays the info of the returned costumes, costume code name costumer name and the condition of the item
    }
};

#endif
