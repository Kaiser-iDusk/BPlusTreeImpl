#ifndef _NODE_H
#define _NODE_H

#include "config.h"

struct Node {
    bool is_leaf;
    int* keys;
    int key_cnt;
    Node** children;
    int child_cnt;

    Node* next;
    Node* parent;

    Node(bool leaf);
    ~Node();
};

#endif
