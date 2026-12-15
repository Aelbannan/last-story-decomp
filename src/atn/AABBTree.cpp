#include "atn/AABBTree.h"

struct AABBTreeView {
    char* mField00;  // +0x00
    char* mField04;  // +0x04
};

struct AABBTreePair {
    atn::AABBTree* mFirst;  // +0x00
    char* mSecond;          // +0x04
};

extern "C" char* fn_80045D7C(char* base, int arg, int mode);

extern "C" AABBTreePair fn_80045A24(atn::AABBTree* tree, int arg) {
    AABBTreeView* view = (AABBTreeView*)tree;
    AABBTreePair result;
    result.mSecond = fn_80045D7C(view->mField04, arg, 0);
    result.mFirst = tree;
    return result;
}

namespace atn {

void AABBTree::Destroy(int flag) {
    (void)flag;
}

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
