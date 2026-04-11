#include "avl.h"
#include <fstream>
#include <iostream>
#include <stack>

struct AVLNode {
    Movie data;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(const Movie& m) : data(m), left(nullptr), right(nullptr), height(1) {}
};

static int height(AVLNode* n) {
    return n ? n->height : 0;
}

static int balanceFactor(AVLNode* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

static void updateHeight(AVLNode* n) {
    int lh = height(n->left);
    int rh = height(n->right);
    n->height = 1 + (lh > rh ? lh : rh);
}

static AVLNode* rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

static AVLNode* rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

static AVLNode* balance(AVLNode* node) {
    updateHeight(node);
    int bf = balanceFactor(node);

    if (bf > 1) {
        if (balanceFactor(node->left) < 0)
            node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (bf < -1) {
        if (balanceFactor(node->right) > 0)
            node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

static AVLNode* insert(AVLNode* node, const Movie& m) {
    if (!node) return new AVLNode(m);

    if (m.rating <= node->data.rating)
        node->left = insert(node->left, m);
    else
        node->right = insert(node->right, m);

    return balance(node);
}

static void inorderWrite(AVLNode* node, std::ofstream& out) {
    std::stack<AVLNode*> stk;
    AVLNode* curr = node;
    while (curr || !stk.empty()) {
        while (curr) {
            stk.push(curr);
            curr = curr->left;
        }
        curr = stk.top();
        stk.pop();
        out << curr->data.rating << "\t" << curr->data.title << "\t" << curr->data.tconst << "\n";
        curr = curr->right;
    }
}

static void freeTree(AVLNode* node) {
    if (!node) return;
    std::stack<AVLNode*> stk;
    stk.push(node);
    while (!stk.empty()) {
        AVLNode* n = stk.top();
        stk.pop();
        if (n->left) stk.push(n->left);
        if (n->right) stk.push(n->right);
        delete n;
    }
}

void saveWithAVL(const std::vector<Movie>& sortedData, const std::string& filename) {
    AVLNode* root = nullptr;
    for (const auto& m : sortedData) {
        root = insert(root, m);
    }

    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cerr << "Nie mozna otworzyc pliku do zapisu: " << filename << std::endl;
        freeTree(root);
        return;
    }

    out << "rating\ttitle\ttconst\n";
    inorderWrite(root, out);
    out.close();
    freeTree(root);

    std::cout << "Zapisano " << sortedData.size() << " rekordow do " << filename << std::endl;
}
