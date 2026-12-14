#include "atn/AABBTree.h"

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
