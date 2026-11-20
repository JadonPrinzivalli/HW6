#include <iostream>
#include <cassert>
#include <climits>
#include <stdexcept>
#include "RedBlackTree.h"

using namespace std;

/*
 * Contains the provided test scenarios and additional student tests.
 * ChatGPT assisted with additional test examples and explanations.
 *
 * Each assert checks an expected result.
 * If an assert fails, the program stops at that line.
 */

void TestSimpleConstructor() {
    cout << "Testing empty constructor..." << endl;

    RedBlackTree rbt;

    // A new tree should have no nodes or traversal output.
    assert(rbt.Size() == 0);
    assert(rbt.ToInfixString() == "");
    assert(rbt.ToPrefixString() == "");
    assert(rbt.ToPostfixString() == "");
    assert(!rbt.Contains(6));

    cout << "PASSED!" << endl;
}

void TestConstructor() {
    cout << "Testing constructor with a value..." << endl;

    RedBlackTree rbt(15);

    // The first node must be a black root.
    assert(rbt.ToPrefixString() == " B15 ");
    assert(rbt.Size() == 1);

    cout << "PASSED!" << endl;
}

void TestInsertFirstNode() {
    cout << "Testing first insertion..." << endl;

    RedBlackTree rbt;
    rbt.Insert(30);

    // All traversals are identical when there is only one node.
    assert(rbt.ToPrefixString() == " B30 ");
    assert(rbt.ToInfixString() == " B30 ");
    assert(rbt.ToPostfixString() == " B30 ");
    assert(rbt.Size() == 1);
    assert(rbt.Contains(30));

    cout << "PASSED!" << endl;
}

void TestInsertSecondNode() {
    cout << "Testing second insertion..." << endl;

    // Test a child on each side of the root.
    RedBlackTree left;
    left.Insert(30);
    left.Insert(15);
    assert(left.ToPrefixString() == " B30  R15 ");
    assert(left.Size() == 2);

    RedBlackTree right;
    right.Insert(30);
    right.Insert(45);
    assert(right.ToPrefixString() == " B30  R45 ");
    assert(right.Size() == 2);

    cout << "PASSED!" << endl;
}

void TestInsertThirdNode() {
    cout << "Testing third insertion and rotations..." << endl;

    // Left-left: one right rotation.
    RedBlackTree ll;
    ll.Insert(30);
    ll.Insert(15);
    ll.Insert(10);
    assert(ll.ToPrefixString() == " B15  R10  R30 ");

    // Left-right: left rotation followed by right rotation.
    // The original file mislabeled this as right-left.
    RedBlackTree lr;
    lr.Insert(30);
    lr.Insert(15);
    lr.Insert(25);
    assert(lr.ToPrefixString() == " B25  R15  R30 ");

    // A red child on each side needs no rotation.
    RedBlackTree easy;
    easy.Insert(30);
    easy.Insert(15);
    easy.Insert(45);
    assert(easy.ToPrefixString() == " B30  R15  R45 ");

    // Right-right: one left rotation.
    RedBlackTree rr;
    rr.Insert(10);
    rr.Insert(20);
    rr.Insert(30);
    assert(rr.ToPrefixString() == " B20  R10  R30 ");

    // Right-left: right rotation followed by left rotation.
    RedBlackTree rl;
    rl.Insert(10);
    rl.Insert(30);
    rl.Insert(20);
    assert(rl.ToPrefixString() == " B20  R10  R30 ");

    cout << "PASSED!" << endl;
}

void TestInsertFourthNode() {
    cout << "Testing fourth insertion and recoloring..." << endl;

    RedBlackTree left;
    left.Insert(30);
    left.Insert(15);
    left.Insert(45);
    left.Insert(10);

    // The new node has a red parent and red uncle.
    // Recoloring makes both parent and uncle black.
    assert(left.ToPrefixString() == " B30  B15  R10  B45 ");
    assert(left.Size() == 4);

    // Check the same recoloring case on the opposite side.
    RedBlackTree right;
    right.Insert(30);
    right.Insert(15);
    right.Insert(45);
    right.Insert(50);
    assert(right.ToPrefixString() == " B30  B15  B45  R50 ");
    assert(right.Size() == 4);

    cout << "PASSED!" << endl;
}

void TestInsertFifthNode() {
    cout << "Testing fifth insertion..." << endl;

    RedBlackTree left;
    left.Insert(30);
    left.Insert(15);
    left.Insert(45);
    left.Insert(10);
    left.Insert(25);
    assert(left.ToPrefixString() == " B30  B15  R10  R25  B45 ");
    assert(left.Size() == 5);

    // Mirror the original case to exercise the other subtree.
    RedBlackTree right;
    right.Insert(30);
    right.Insert(15);
    right.Insert(45);
    right.Insert(35);
    right.Insert(50);
    assert(right.ToPrefixString() == " B30  B15  B45  R35  R50 ");
    assert(right.Size() == 5);

    cout << "PASSED!" << endl;
}

void TestToStrings() {
    cout << "Testing traversal methods..." << endl;

    RedBlackTree rbt;
    rbt.Insert(12);
    rbt.Insert(11);
    rbt.Insert(15);
    rbt.Insert(5);
    rbt.Insert(13);
    rbt.Insert(7);

    // Prefix checks root-first order and the final tree shape.
    assert(rbt.ToPrefixString() == " B12  B7  R5  R11  B15  R13 ");

    // Infix must list values in sorted order.
    assert(rbt.ToInfixString() == " R5  B7  R11  B12  R13  B15 ");

    // Postfix visits children before their parent.
    assert(rbt.ToPostfixString() == " R5  R11  B7  R13  B15  B12 ");

    cout << "PASSED!" << endl;
}

void TestInsertRandomTests() {
    cout << "Testing additional insertion sequences..." << endl;

    // These are the original fixed sequences, not random input.
    RedBlackTree first;
    first.Insert(15);
    first.Insert(13);
    first.Insert(20);
    first.Insert(12);
    assert(first.ToPrefixString() == " B15  B13  R12  B20 ");

    RedBlackTree second;
    second.Insert(12);
    second.Insert(11);
    second.Insert(15);
    second.Insert(5);
    second.Insert(13);
    second.Insert(7);
    assert(second.ToPrefixString() == " B12  B7  R5  R11  B15  R13 ");

    RedBlackTree third;
    third.Insert(12);
    third.Insert(10);
    third.Insert(8);
    assert(third.ToPrefixString() == " B10  R8  R12 ");

    cout << "PASSED!" << endl;
}

void TestCopyConstructor() {
    cout << "Testing copy constructor..." << endl;

    RedBlackTree original;
    original.Insert(11);
    original.Insert(23);
    original.Insert(9);
    original.Insert(52);
    original.Insert(31);
    original.Insert(4);

    assert(original.ToPrefixString() == " B11  B9  R4  B31  R23  R52 ");

    RedBlackTree copy(original);

    // Copying should preserve values, colors, shape, and size.
    assert(copy.ToPrefixString() == original.ToPrefixString());
    assert(copy.ToInfixString() == original.ToInfixString());
    assert(copy.ToPostfixString() == original.ToPostfixString());
    assert(copy.Size() == original.Size());

    // Changing the original must not change the copy.
    original.Insert(200);
    assert(copy.ToPrefixString() != original.ToPrefixString());
    assert(!copy.Contains(200));
    assert(copy.Size() == 6);

    // Changing the copy must not change the original.
    copy.Insert(-10);
    assert(!original.Contains(-10));
    assert(original.Size() == 7);
    assert(copy.Size() == 7);

    // Empty trees must also copy correctly.
    RedBlackTree empty;
    RedBlackTree emptyCopy(empty);
    assert(emptyCopy.Size() == 0);
    assert(emptyCopy.ToPrefixString() == "");

    emptyCopy.Insert(7);
    assert(empty.Size() == 0);

    // Check copying a single node.
    RedBlackTree single(12);
    RedBlackTree singleCopy(single);
    singleCopy.Insert(8);
    assert(single.ToPrefixString() == " B12 ");
    assert(singleCopy.Size() == 2);

    cout << "PASSED!" << endl;
}

void TestContains() {
    cout << "Testing Contains..." << endl;

    RedBlackTree rbt;
    assert(!rbt.Contains(6));

    int values[] = {40, 22, 15, 31, 55, 12, 17, 29, 34};

    for (int value : values) {
        rbt.Insert(value);
    }

    // Check every inserted value, not just one branch.
    for (int value : values) {
        assert(rbt.Contains(value));
    }

    // Missing values should return false.
    assert(!rbt.Contains(0));
    assert(!rbt.Contains(30));
    assert(!rbt.Contains(100));
    assert(rbt.Size() == 9);

    cout << "PASSED!" << endl;
}

void TestGetMinimumMaximum() {
    cout << "Testing minimum and maximum..." << endl;

    RedBlackTree rbt(15);

    // A one-node tree has the same minimum and maximum.
    assert(rbt.GetMin() == 15);
    assert(rbt.GetMax() == 15);

    rbt.Insert(-20);
    rbt.Insert(50);
    rbt.Insert(0);
    assert(rbt.GetMin() == -20);
    assert(rbt.GetMax() == 50);

    // Extreme integer values should work without overflow.
    rbt.Insert(INT_MIN);
    rbt.Insert(INT_MAX);
    assert(rbt.GetMin() == INT_MIN);
    assert(rbt.GetMax() == INT_MAX);

    cout << "PASSED!" << endl;
}

void TestEmptyMinimumMaximum() {
    cout << "Testing empty minimum and maximum errors..." << endl;

    RedBlackTree rbt;
    bool minThrown = false;
    bool maxThrown = false;

    // Empty trees have no minimum or maximum.
    // Our implementation reports this using invalid_argument.
    try {
        rbt.GetMin();
    } catch (const invalid_argument&) {
        minThrown = true;
    }

    try {
        rbt.GetMax();
    } catch (const invalid_argument&) {
        maxThrown = true;
    }

    assert(minThrown);
    assert(maxThrown);
    assert(rbt.Size() == 0);

    cout << "PASSED!" << endl;
}

void TestDuplicateInsertion() {
    cout << "Testing duplicate rejection..." << endl;

    RedBlackTree rbt;
    rbt.Insert(20);
    rbt.Insert(10);
    rbt.Insert(30);

    // Try duplicating the root and both children.
    int duplicates[] = {20, 10, 30};

    for (int value : duplicates) {
        string before = rbt.ToPrefixString();
        bool thrown = false;

        try {
            rbt.Insert(value);
        } catch (const invalid_argument&) {
            thrown = true;
        }

        // Rejecting a duplicate must not change the tree.
        assert(thrown);
        assert(rbt.Size() == 3);
        assert(rbt.ToPrefixString() == before);
    }

    cout << "PASSED!" << endl;
}

void TestLargeTrees() {
    cout << "Testing larger trees..." << endl;

    RedBlackTree ascending;
    RedBlackTree descending;
    RedBlackTree mixed;

    for (int value = 0; value < 1000; value++) {
        ascending.Insert(value);
    }

    for (int value = 999; value >= 0; value--) {
        descending.Insert(value);
    }

    // Insert evens first, then odds, for a different insertion pattern.
    for (int value = 0; value < 1000; value += 2) {
        mixed.Insert(value);
    }

    for (int value = 1; value < 1000; value += 2) {
        mixed.Insert(value);
    }

    assert(ascending.Size() == 1000);
    assert(descending.Size() == 1000);
    assert(mixed.Size() == 1000);

    // Every inserted value must remain searchable after balancing.
    for (int value = 0; value < 1000; value++) {
        assert(ascending.Contains(value));
        assert(descending.Contains(value));
        assert(mixed.Contains(value));
    }

    assert(ascending.GetMin() == 0);
    assert(ascending.GetMax() == 999);
    assert(descending.GetMin() == 0);
    assert(descending.GetMax() == 999);
    assert(mixed.GetMin() == 0);
    assert(mixed.GetMax() == 999);

    assert(!ascending.Contains(-1));
    assert(!descending.Contains(1000));
    assert(!mixed.Contains(1000));

    // A large copy must also be independent.
    RedBlackTree copy(mixed);
    assert(copy.Size() == 1000);
    assert(copy.ToPrefixString() == mixed.ToPrefixString());

    copy.Insert(1000);
    assert(!mixed.Contains(1000));
    assert(copy.Size() == 1001);

    cout << "PASSED!" << endl;
}

void TestConstructorWithValue() {
    cout << "Testing value constructor properties..." << endl;

    RedBlackTree rbt(15);

    assert(rbt.ToInfixString() == " B15 ");
    assert(rbt.Size() == 1);
    assert(rbt.Contains(15));
    assert(rbt.GetMin() == 15);
    assert(rbt.GetMax() == 15);

    cout << "PASSED!" << endl;
}

void TestRemoveRedLeaf() {
    RedBlackTree tree1;

    tree1.Insert(40);
    tree1.Insert(52);

    tree1.Remove(52);

    assert(tree1.Contains(52) == false);
    assert(tree1.Contains(40) == true);
    assert(tree1.Size() == 1);

    cout << "Remove red leaf PASSED!" << endl;
}

int main() {
    // Calling each function ensures every test actually runs.
    TestSimpleConstructor();
    TestConstructor();

    TestInsertFirstNode();
    TestInsertSecondNode();
    TestInsertThirdNode();
    TestInsertFourthNode();
    TestInsertFifthNode();

    TestToStrings();
    TestInsertRandomTests();
    TestCopyConstructor();
    TestContains();
    TestGetMinimumMaximum();
    TestConstructorWithValue();

    TestEmptyMinimumMaximum();
    TestDuplicateInsertion();
    TestLargeTrees();

    TestRemoveRedLeaf();

    cout << "ALL TESTS PASSED!" << endl;
    return 0;
}