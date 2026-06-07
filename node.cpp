#include "node.h"

Node::Node(bool leaf){
    is_leaf = leaf;
    key_cnt = 0;
    keys = new int[MAX_KEYS+1];
    for(int i = 0; i<= MAX_KEYS; i++) keys[i] = -INF;
    child_cnt = 0;
    children = new Node*[ORDER+1];
    for(int i = 0; i<= ORDER; i++) children[i] = nullptr;
    next = nullptr;
    parent = nullptr;
}

Node::~Node() {
    if(!is_leaf){
        for(int i = 0; i< child_cnt; i++){
            delete children[i];
        }
    }
    delete[] children;
    delete[] keys;
    parent = nullptr; // does not own alloc or dealloc
}
