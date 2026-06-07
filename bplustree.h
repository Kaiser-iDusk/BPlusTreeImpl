#ifndef _BPLUSTREE_H
#define _BPLUSTREE_H

#include "node.h"

class BPlusTree{
private:
    Node* root;

    int findPos(Node* leaf, int val);
    void pushUp(Node* left, int val, Node* right);
    void insertVal(Node* par, int key, Node* child);
    Node* split(Node* curr);
    void realloc(Node* curr, int pos, int val, Node* new_child);

public:
    BPlusTree();
    ~BPlusTree();

    Node* search(int target);
    void insert(int val);
    void printTree();
};

#endif
