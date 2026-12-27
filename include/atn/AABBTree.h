#pragma once
#ifndef ATN_AABBTREE_H
#define ATN_AABBTREE_H

#include <boost/scoped_ptr.hpp>

#include "atn/AABB.h"
#include "atn/IRender.h"
#include "atn/SimpleArray.h"

namespace atn {

class Frustum;

// Its vtable has the VFunc03 and VFunc05 of IRender (0x80046200, 0x800461FC), like the PostFx classes. The type
// information at 0x80777510 does not list the base; the reason is unknown.
class AABBTree : public IRender {
public:
    // Nested names and the scoped_ptr<Node> are in the RSO. The out-of-line destructor of Node is 0x80045B98.
    struct Node {
        // Inlined in 0x80045D7C.
        explicit Node(const AABB& area) : mUnk00(-1), mArea(area) {
            mAabb.mMax = mAabb.mMin = mArea.GetCenter();
            for (int i = 0; i < 4; i++) {
                mChildren[i] = 0;
            }
        }
        ~Node() {
            for (int i = 0; i < 4; i++) {
                delete mChildren[i];
            }
        }

        // 0x80045C88: finds out which nodes can be seen. The children of a node that is hidden are not tested.
        void fn_80045C88(const Frustum& frustum, int* visible) const;
        // 0x80045D7C: finds the smallest node that has the whole box in its area, and makes the nodes on the way.
        Node* fn_80045D7C(const AABB& box, int depth);

        int mUnk00;          // +0x00, index of the node
        AABB mArea;          // +0x04, a child has a quarter of the area seen from above
        AABB mAabb;          // +0x1C, box around everything in the node
        Node* mChildren[4];  // +0x34
    };

    struct Handle {
        Handle() {}
        Handle(AABBTree* tree, Node* node) : mTree(tree), mNode(node) {}

        AABBTree* mTree;  // +0x00
        Node* mNode;      // +0x04
    };

    AABBTree();
    // Inlined in 0x8008D78C; the name is descriptive.
    int IsVisible(const Node* node) const { return mUnk08[node->mUnk00]; }
    virtual ~AABBTree();
    virtual int VFunc01() { return 2; }              // 0x8004620C
    virtual void Render(RenderManager* render) {}    // 0x80046208
    virtual void VFunc04(RenderManager* render);     // 0x80045A68

    boost::scoped_ptr<Node> mRoot;    // +0x04
    atn::SimpleArray<int> mUnk08;     // +0x08, visibility of each node by its index, written by 0x80045A68
};

}  // namespace atn

extern "C" atn::AABBTree::Handle fn_80045A24(atn::AABBTree* tree, const atn::AABB& box);  // finds the node for a box

#endif  // ATN_AABBTREE_H
