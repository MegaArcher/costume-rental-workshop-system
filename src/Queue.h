#ifndef Queue_H
#define Queue_H //file handeling

#include <iostream>
#include <string>   
using namespace std;

struct PrepareRequest{
    int requestID;
    int costumeCode;
    string costumerName;
    string costumeName;
};//for the prepare request.

class QueuePart {
    public: 
        PrepareRequest data;
        QueuePart* next;

        QueuePart(PrepareRequest req) {
            data = req;
            next = nullptr;
        }//this part readies the requested costume for the costumer
};


class PrepareQueue {
private:
      QueuePart* frontPtr;
      QueuePart* backPtr;
      int count;
       
public:
    PrepareQueue (){
        frontPtr = nullptr;
        backPtr = nullptr;
        count = 0;
    } 
    
    ~PrepareQueue() {
        while (!isEmpty()){
            PrepareRequest dummy;
            dequeue(dummy);
        }
    }

    bool isEmpty() const {
        return frontPtr == nullptr;
    }

    int getSize() const {
        return count;
    }

    void enqueue(PrepareRequest req) {
        QueuePart* newNode = new QueuePart(req);
        if (isEmpty()) {
            frontPtr = newNode;
            backPtr = newNode;
        }
        else {
            backPtr->next = newNode;
            backPtr = newNode;
        }
        count++;
    }//this part makes a new node and links it to the front and rear pointers for addition mostly and subtraction
     
    bool dequeue(PrepareRequest& removedRequest) {
        if (isEmpty()) {
            return false;
        }//this makes the front of the queue aka the first and oldest request go through
        QueuePart* temp = frontPtr;
        removedRequest = frontPtr->data;
        frontPtr = frontPtr->next;

        if (frontPtr == nullptr){
            backPtr = nullptr;
        }//this empties the queue and restarts it
        
        delete temp;
        count--;
        return true;
    }//this frees up the memory 

    bool peakfront(PrepareRequest& frontreq) const {
        if (isEmpty()) {
          return false;
        }//this is used to look at the start of the queue without changing anything. const

        frontreq = frontPtr->data;
        return true;
    }
     void displayQueue() const {
        if(isEmpty()) {
          cout << " [Empty. No pending requests] " << endl;
            return;   
        }
        cout << "\n Preparation Request QUEUE | Pending: " << count << endl;
        QueuePart* temp = frontPtr;
        int position = 1;
        while(temp != nullptr) {
            cout << position << ". Req #"<< temp->data.requestID
                 << " | Costumer: " << temp->data.costumerName
                 << " | Costume Code: " << temp->data.costumeCode 
                 << " | Costume Name: "<<"(" << temp->data.costumeName << ")" << endl;
                 temp = temp-> next;
                 position++;
        }
    }
};


#endif
