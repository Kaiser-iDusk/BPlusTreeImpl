#include "bplustree.h"
#include <iostream>
#include <queue>

using namespace std;

int BPlusTree::findPos(Node* leaf, int val){
    int last = leaf->key_cnt;
    for(int i = leaf->key_cnt - 1; i>= 0; i--){
        if(val >= leaf->keys[i]) return last;
        last--;
    }
    return last;
}

void BPlusTree::pushUp(Node* left, int val, Node* right){
    if(!left->parent){
        left->parent = new Node(false);
        left->parent->children[0] = left;
        left->parent->child_cnt = 1;       
        root = left->parent;
    }

    insertVal(left->parent, val, right);
    right->parent = left->parent;
}

void BPlusTree::insertVal(Node* par, int key, Node* child) {
    int pos = findPos(par, key);
    realloc(par, pos, key, child);

    Node* new_par = split(par);
}

Node* BPlusTree::split(Node* curr){
    if(curr->key_cnt < MAX_KEYS+1) return nullptr;
    int mid = (curr->key_cnt) >> 1;
    int midVal = curr->keys[mid];

    Node* new_node = new Node((curr->is_leaf));

    int start = (curr->is_leaf) ? mid : (mid+1);

    for(int i = start; i < curr->key_cnt; i++){
        new_node->keys[i-start] = curr->keys[i];
        curr->keys[i] = -INF; 
    }

    if (curr->is_leaf) {
        curr->key_cnt = mid;
        new_node->key_cnt = (MAX_KEYS + 1 - mid);
        curr->child_cnt = 0;
        new_node->child_cnt = 0;
    }else {
        // FIX 3: Note the '<=' to catch the rightmost (N+1) child pointer
        for(int i = start; i <= curr->key_cnt; i++) {
            new_node->children[i-start] = curr->children[i];
            
            // FIX 4: Child adoption setup
            if (new_node->children[i-start]) {
                new_node->children[i-start]->parent = new_node; 
            }
            curr->children[i] = nullptr;
        }
        curr->keys[mid] = -INF; // Remove the pushed key from the internal node level

        curr->key_cnt = mid;
        new_node->key_cnt = (MAX_KEYS - mid);
        curr->child_cnt = mid + 1;
        new_node->child_cnt = (MAX_KEYS + 1 - mid);
    }

    pushUp(curr, midVal, new_node);
    return new_node;
}

void BPlusTree::realloc(Node* curr, int pos, int val, Node* new_child){
    for(int i = curr->key_cnt; i> pos; i--) {
        curr->keys[i] = curr->keys[i-1];
        curr->children[i+1] = curr->children[i];
    }
    curr->keys[pos] = val;
    (curr->key_cnt)++;

    curr->children[pos+1] = new_child;
    if (!curr->is_leaf) {
        (curr->child_cnt)++; 
    }
}

BPlusTree::BPlusTree(){
    root = new Node(true);
}

BPlusTree::~BPlusTree(){
    delete root;
}

Node* BPlusTree::search(int target){
    Node* curr = root;
    while(curr != nullptr && !(curr->is_leaf)){
        int i = 0;
        bool branched = false;
        for(; i< curr->child_cnt-1; i++){
            if(target < curr->keys[i]){
                branched = true;
                curr = curr->children[i];
                break;
            }
        }
        if(!branched){
            curr = curr->children[curr->child_cnt-1];
        }
    }
    return curr;
}

void BPlusTree::insert(int val){
    Node* leaf = search(val);

    if(!leaf) return;

    int pos = findPos(leaf, val);

    // realloc
    realloc(leaf, pos, val, nullptr);
    
    // splitting
    Node* new_leaf = split(leaf);

    // merging
    if(new_leaf != nullptr) {
        new_leaf->next = leaf->next;
        leaf->next = new_leaf;
    }
}

void BPlusTree::printTree() {
    if (!root) {
        cout << "Tree is empty.\n";
        return;
    }

    queue<Node*> q;
    q.push(root);
    int level = 0;

    cout << "\n--- B+ Tree Structure (Order 4) ---\n";
    while (!q.empty()) {
        int level_size = q.size();
        cout << "Level " << level << ": ";

        for (int i = 0; i < level_size; i++) {
            Node* curr = q.front();
            q.pop();

            // Print keys in current node
            cout << "[";
            for (int j = 0; j < curr->key_cnt; j++) {
                cout << curr->keys[j];
                if (j < curr->key_cnt - 1) cout << ",";
            }
            cout << "] ";

            // Queue up child nodes if it's an internal node
            if (!curr->is_leaf) {
                for (int j = 0; j < curr->child_cnt; j++) {
                    if (curr->children[j] != nullptr) {
                        q.push(curr->children[j]);
                    }
                }
            }
        }
        cout << "\n";
        level++;
    }
    cout << "-----------------------------------\n\n";
}