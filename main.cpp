#include <iostream>
#include "bplustree.h"

using namespace std;

int main() {
    BPlusTree tree;

    // This specific insertion sequence tests every major tree lifecycle stage
    int keys_to_insert[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    int n = sizeof(keys_to_insert) / sizeof(keys_to_insert[0]);

    for (int i = 0; i < n; i++) {
        cout << "Inserting: " << keys_to_insert[i] << "...";
        tree.insert(keys_to_insert[i]);
        tree.printTree();
    }

    return 0;
}
