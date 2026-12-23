#include "atn/AABBTree.h"

extern "C" atn::AABBTree::Node* fn_80045D7C(atn::AABBTree::Node* node, int arg, int mode);

extern "C" atn::AABBTree::Handle fn_80045A24(atn::AABBTree* tree, int arg) {
    atn::AABBTree::Handle handle;
    handle.mNode = fn_80045D7C(tree->mRoot.get(), arg, 0);
    handle.mTree = tree;
    return handle;
}

namespace atn {

AABBTree::~AABBTree() {}

int AABBTree::GetObjectType() {
    return 2;
}

void AABBTree::EmptySlot2() {}

int AABBTree::GetTreeType() {
    return 1;
}

void AABBTree::Update() {}

void AABBTree::EmptySlot5() {}

}  // namespace atn
