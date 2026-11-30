#ifndef RED_BLACK_TREE_H
#define RED_BLACK_TREE_H

#include <string>
#include <stdexcept>

using namespace std;

#define COLOR_RED 0
#define COLOR_BLACK 1

struct RBTNode {
    int data;
    int color;

    RBTNode* left;
    RBTNode* right;
    RBTNode* parent;
};

class RedBlackTree {

public:

    RedBlackTree();
    RedBlackTree(int value);
    // Build a separate tree with the same values, colors, and shape.
    RedBlackTree(const RedBlackTree& other);
    int GetMin() const;
    int GetMax() const;

    void Insert(int value);
    unsigned long long int Size() const;
    bool Contains(int value) const;
    void Remove(int data);
    ~RedBlackTree();

    string ToInfixString() const {
        return ToInfixString(root);
    }

    string ToPrefixString() const {
        return ToPrefixString(root);
    }

    string ToPostfixString() const {
        return ToPostfixString(root);
    }

private:

    unsigned long long int numItems = 0;
    RBTNode* root = nullptr;
    void FixInsert(RBTNode* node);
    void LeftRotate(RBTNode* node);
    void RightRotate(RBTNode* node);
    void DeleteTree(RBTNode* node);
    // Recursively copy a subtree and connect its new parent pointers.
    RBTNode* CopyTree(const RBTNode* node, RBTNode* parent);
    RBTNode* FindMinimumNode(RBTNode* node) const;

    string ToInfixString(RBTNode* node) const;
    string ToPrefixString(RBTNode* node) const;
    string ToPostfixString(RBTNode* node) const;
    void FixDoubleBlack(RBTNode* node, RBTNode* parent);
};

#endif