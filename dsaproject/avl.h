#ifndef AVL_H
#define AVL_H

#include <iostream>
#include <fstream>
#include "bst.h"   

using namespace std;

struct AVLNode {
    ItemType key;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(const ItemType& k) {
        key = k;
        left = NULL;
        right = NULL;
        height = 1;
    }
};

class AVL {
private:
    AVLNode* root;
    int rotationCount;

    int heightOf(AVLNode* n) { return n ? n->height : 0; }

    void updateHeight(AVLNode* n) {
        if (!n) return;
        int hl = heightOf(n->left);
        int hr = heightOf(n->right);
        n->height = (hl > hr ? hl : hr) + 1;
    }

    int balanceFactor(AVLNode* n) {
        if (!n) return 0;
        return heightOf(n->left) - heightOf(n->right);
    }

    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* t2 = x->right;

        x->right = y;
        y->left = t2;

        updateHeight(y);
        updateHeight(x);

        rotationCount++;
        return x;
    }

    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* t2 = y->left;

        y->left = x;
        x->right = t2;

        updateHeight(x);
        updateHeight(y);

        rotationCount++;
        return y;
    }

    AVLNode* insertHelper(AVLNode* node, const ItemType& key) {
        if (!node) return new AVLNode(key);

        int cmp = key.ComparedTo(node->key);

        if (cmp < 0)
            node->left = insertHelper(node->left, key);
        else
            node->right = insertHelper(node->right, key);

        updateHeight(node);
        int bf = balanceFactor(node);

        if (bf > 1 && key.ComparedTo(node->left->key) < 0)
            return rotateRight(node);
        if (bf < -1 && key.ComparedTo(node->right->key) > 0)
            return rotateLeft(node);
        if (bf > 1 && key.ComparedTo(node->left->key) > 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (bf < -1 && key.ComparedTo(node->right->key) < 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    AVLNode* searchHelper(AVLNode* r, const string& id) {
        if (!r) return NULL;

        ItemType temp;
        temp.Initialize(id, "", "00:00", 0.0);

        int cmp = temp.ComparedTo(r->key);

        if (cmp == 0) return r;
        if (cmp < 0) return searchHelper(r->left, id);
        return searchHelper(r->right, id);
    }

    AVLNode* minValue(AVLNode* n) {
        while (n && n->left)
            n = n->left;
        return n;
    }

    AVLNode* deleteHelper(AVLNode* node, const string& id) {
        if (!node) return NULL;

        ItemType temp;
        temp.Initialize(id, "", "00:00", 0.0);

        int cmp = temp.ComparedTo(node->key);

        if (cmp < 0) {
            node->left = deleteHelper(node->left, id);
        }
        else if (cmp > 0) {
            node->right = deleteHelper(node->right, id);
        }
        else {
            if (!node->left || !node->right) {
                AVLNode* t = node->left ? node->left : node->right;
                delete node;
                return t;
            }

            AVLNode* t = minValue(node->right);
            node->key = t->key;
            node->right = deleteHelper(node->right, t->key.GetFlightID());
        }

        updateHeight(node);
        int bf = balanceFactor(node);

        if (bf > 1 && balanceFactor(node->left) >= 0)
            return rotateRight(node);
        if (bf > 1 && balanceFactor(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (bf < -1 && balanceFactor(node->right) <= 0)
            return rotateLeft(node);
        if (bf < -1 && balanceFactor(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    void inorder(AVLNode* r) {
        if (!r) return;
        inorder(r->left);
        r->key.PrintSummary();
        inorder(r->right);
    }

    void clear(AVLNode* r) {
        if (!r) return;
        clear(r->left);
        clear(r->right);
        delete r;
    }

    void saveHelper(AVLNode* r, ofstream& fout) {
        if (!r) return;
        saveHelper(r->left, fout);
        fout << r->key.ToLine() << "\n";
        saveHelper(r->right, fout);
    }


    void printTreeHelper(AVLNode* node, int space) {
        if (!node) return;

        space += 10;

        printTreeHelper(node->right, space);

        cout << "\n";
        for (int i = 10; i < space; i++)
            cout << " ";
        cout << node->key.GetFlightID() << "\n";

        printTreeHelper(node->left, space);
    }

public:
    AVL() {
        root = NULL;
        rotationCount = 0;
    }

    ~AVL() { clear(root); }

    void Insert(const ItemType& it) { root = insertHelper(root, it); }

    bool DeleteByID(const string& id) {
        if (!Search(id)) return false;
        root = deleteHelper(root, id);
        return true;
    }

    AVLNode* Search(const string& id) { return searchHelper(root, id); }

    void DisplayInorder() {
        cout << "---- AVL Flight List ----\n";
        inorder(root);
    }

    int RotationCount() { return rotationCount; }

    bool LoadFromFile(const string& filename) {
        ifstream fin(filename.c_str());
        if (!fin) return false;

        string line;
        while (getline(fin, line)) {
            if (line.size() == 0) continue;
            ItemType it;
            if (it.FromLine(line)) Insert(it);
        }
        fin.close();
        return true;
    }

    bool SaveToFile(const string& filename) {
        ofstream fout(filename.c_str());
        if (!fout) return false;
        saveHelper(root, fout);
        fout.close();
        return true;
    }

    
    void PrintTree() {
        cout << "\n------ AVL Tree (Top-Down Rotated) ------\n";
        printTreeHelper(root, 0);
        cout << "------------------------\n";
    }
};

#endif
