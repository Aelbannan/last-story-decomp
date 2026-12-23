#pragma once
#ifndef ATN_AABBTREE_H
#define ATN_AABBTREE_H

#include <boost/scoped_ptr.hpp>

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

        unsigned char mUnk00[0x34];  // +0x00
        Node* mChildren[4];          // +0x34
    };

    struct Handle {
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
    atn::SimpleArray<unsigned char> mUnk08;  // +0x08, bytes: 0x80045A68 sets all to 1
};

}  // namespace atn

#endif  // ATN_AABBTREE_H
