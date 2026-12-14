#ifndef BST_H
#define BST_H

#include<iostream>
#include "Linked_List.h"
using namespace std;

class BstNode {
    public:
    int key;
    Costume* costumeptr;
    BstNode* left;
    BstNode* right;

    BstNode(int k, Costume* ptr) {
        key = k;
        costumeptr = ptr;
        left = nullptr;
        right = nullptr;
    }
};

class CostumeBST {
    private:
    BstNode* root;
    int nodeCount;

    BstNode* insert(BstNode* node, int key, Costume* ptr, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            nodeCount++;
            return new BstNode(key,ptr);
        }
        if (key < node->key) {
            node->left = insert(node->left, key, ptr, inserted);
        }
            else if (key > node->key) {
                node->right = insert(node->right, key, ptr, inserted);
        }
                else {
                    inserted=false;
        }   // it takes the inserted code and check, and also returns false if it is a duplicate key
        return node;       
    }

    BstNode* search(BstNode* node, int key) const {
        if (node == nullptr || node->key == key){
            return node;
        }
            if (key < node->key) {
                return search(node->left, key);
        }
                    return search(node->right, key);
    }//searcher

    BstNode* Findsmall(BstNode* node) const {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }//finds the smallest node in the subtree


    BstNode* deleter(BstNode* node, int key, bool& deleted) {
        if (node == nullptr) {
            return nullptr;
        }//recursive delete helper

        if (key < node->key){
            node->left = deleter(node->left, key, deleted);
        }
        else if (key > node->key) {
            node->right =deleter(node->right, key, deleted);
        }
        else{
            //found the node
            deleted = true;
            nodeCount--;

            //case 1, no children leaf
            if (node->left == nullptr && node->right == nullptr) {
                    delete node; 
                        return nullptr;
            }

            //case 2.1, one child right only 
                else if (node->left == nullptr) {
                        BstNode* temp = node->right;
                            delete node;
                                return temp; 
            }
            
            //case 2.2, one child left only
                    else if(node->right == nullptr) {
                            BstNode* temp = node->left;
                                delete node;
                                    return temp;
            }

            //case 3, two children replace with successor
                else{
                    BstNode* successor = Findsmall(node->right);
                        node->key = successor->key;
                            node->costumeptr = successor->costumeptr;
                        nodeCount++;
            //delete the duplicate successor node            
                    bool dummy = false;
                        node->right = deleter(node->right, successor->key, dummy);
            }
        }
                    return node;
    }
     
        void InorderTraversal(BstNode* node) const {
            if (node == nullptr) return;
            InorderTraversal(node->left);
            node->costumeptr->display();
            InorderTraversal(node->right);
        }//inorder traversal (left then root then right)


        void PreorderTraversal(BstNode* node) const {
            if (node == nullptr) return;
            cout << "[" << node->key << " - " << node->costumeptr->getName() << "]";
            PreorderTraversal(node->left);
            PreorderTraversal(node->right);
        }//preorder traversal (root then left then right)


        void DestroyTree(BstNode* node) {
        if (node == nullptr) return;
        DestroyTree(node->left);
        DestroyTree(node->right);
        delete node;
        }//postorder. helps with destructor cleanup

        public:
            CostumeBST() {
                root = nullptr;
                nodeCount = 0;
    }

            ~CostumeBST() {
                DestroyTree(root);
    }

    bool isEmpty() const { return root == nullptr; }
    int getSize() const { return nodeCount; }

    // Public Insert
    bool insert(int key, Costume* ptr) {
        bool inserted = false;
        root = insert(root, key, ptr, inserted);
        return inserted;
    }

    // Public Search (returns Costume* or nullptr)
    Costume* search(int key) const {
        BstNode* result = search(root, key);
        if (result != nullptr) {
            return result->costumeptr;
        }
        return nullptr;
    }

    // Public Delete
    bool remove(int key) {
        bool deleted = false;
        root = deleter(root, key, deleted);
        return deleted;
    }

    // Public Inorder Traversal
    void displayInorder() const {
        if (isEmpty()) {
            cout << "  [BST is empty.]" << endl;
            return;
        }
        cout << "\n--- BST INORDER TRAVERSAL (Sorted by Costume Code) ---" << endl;
        InorderTraversal(root);
    }

    // Public Preorder Traversal
    void displayPreorder() const {
        if (isEmpty()) {
            cout << "  [BST is empty.]" << endl;
            return;
        }
        cout << "\n--- BST PREORDER TRAVERSAL (Root -> Left -> Right) ---\n  ";
        PreorderTraversal(root);
        cout << endl;
    }

};

#endif 
