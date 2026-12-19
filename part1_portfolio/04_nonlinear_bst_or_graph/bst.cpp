#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

struct BstNode {
    int key;
    BstNode* left = nullptr;
    BstNode* right = nullptr;
    explicit BstNode(int k) : key(k) {}
};

class BST {
    BstNode* root_ = nullptr;

    BstNode* insert_rec(BstNode* node, int key) {
        if (node == nullptr) return new BstNode(key);
        if (key < node->key) node->left = insert_rec(node->left, key);
        else if (key > node->key) node->right = insert_rec(node->right, key);
        return node;
    }

    bool search_rec(const BstNode* node, int key) const {
        if (node == nullptr) return false;
        if (key == node->key) return true;
        return (key < node->key) ? search_rec(node->left, key)
                                 : search_rec(node->right, key);
    }

    BstNode* min_node(BstNode* node) {
        while (node && node->left) node = node->left;
        return node;
    }

    BstNode* erase_rec(BstNode* node, int key) {
        if (node == nullptr) return nullptr;
        if (key < node->key) {
            node->left = erase_rec(node->left, key);
        } else if (key > node->key) {
            node->right = erase_rec(node->right, key);
        } else {
            if (node->left == nullptr) {
                BstNode* r = node->right;
                delete node;
                return r;
            }
            if (node->right == nullptr) {
                BstNode* l = node->left;
                delete node;
                return l;
            }
            BstNode* succ = min_node(node->right);
            node->key = succ->key;
            node->right = erase_rec(node->right, succ->key);
        }
        return node;
    }

    void inorder_rec(const BstNode* node, std::vector<int>& out) const {
        if (node == nullptr) return;
        inorder_rec(node->left, out);
        out.push_back(node->key);
        inorder_rec(node->right, out);
    }

    void clear_rec(BstNode* node) {
        if (node == nullptr) return;
        clear_rec(node->left);
        clear_rec(node->right);
        delete node;
    }

public:
    BST() = default;
    ~BST() { clear_rec(root_); }

    void insert(int key) { root_ = insert_rec(root_, key); }
    bool search(int key) const { return search_rec(root_, key); }
    void erase(int key) { root_ = erase_rec(root_, key); }

    vector<int> inorder() const {
        vector<int> out;
        inorder_rec(root_, out);
        return out;
    }
};

int main() {
    BST tree;
    for (int k : {50, 30, 70, 20, 40, 60, 80}) tree.insert(k);

    assert(tree.search(60));
    assert(!tree.search(99));

    tree.erase(20); // yarpaq
    tree.erase(30); 
    auto seq = tree.inorder();
    assert((seq == std::vector<int>{40, 50, 60, 70, 80}));

    cout << "04_nonlinear_bst_or_graph OK\n";
    return 0;
}
