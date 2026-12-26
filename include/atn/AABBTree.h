#pragma once
#ifndef ATN_AABBTREE_H
#define ATN_AABBTREE_H

#include <boost/scoped_ptr.hpp>

#include "atn/AABB.h"
#include "atn/SimpleArray.h"

namespace atn {

class AABBTree {
public:
    // Nested names and the scoped_ptr<Node> are in the RSO. The out-of-line destructor of Node is 0x80045B98.
    struct Node {
        ~Node() {
            for (int i = 0; i < 4; i++) {
                delete mChildren[i];
            }
        }

        int mUnk00;                  // +0x00, index of the node
        unsigned char mUnk04[0x30];  // +0x04
        Node* mChildren[4];          // +0x34
    };

    struct Handle {
        Handle() {}
        Handle(AABBTree* tree, Node* node) : mTree(tree), mNode(node) {}

        AABBTree* mTree;  // +0x00
        Node* mNode;      // +0x04
    };

    AABBTree();
    virtual ~AABBTree();
    virtual int GetObjectType();
    virtual void EmptySlot2();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();

    boost::scoped_ptr<Node> mRoot;    // +0x04
    atn::SimpleArray<int> mUnk08;     // +0x08, visibility of each node by its index, written by 0x80045A68
};

}  // namespace atn

extern "C" atn::AABBTree::Handle fn_80045A24(atn::AABBTree* tree, const atn::AABB& box);  // finds the node for a box

#endif  // ATN_AABBTREE_H
