#include "atn/AABBTree.h"

#include "atn/Frustum.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"

#include <string.h>

extern "C" atn::AABBTree::Node* fn_80045D7C(atn::AABBTree::Node* node, const atn::AABB& box, int mode);

namespace atn {

extern "C" void fn_80045C88(const AABBTree::Node* node, const Frustum& frustum, int* visible);

AABBTree::AABBTree() {}

AABBTree::~AABBTree() {}

}  // namespace atn

extern "C" atn::AABBTree::Handle fn_80045A24(atn::AABBTree* tree, const atn::AABB& box) {
    atn::AABBTree::Handle handle;
    handle.mNode = fn_80045D7C(tree->mRoot.get(), box, 0);
    handle.mTree = tree;
    return handle;
}

namespace atn {

void AABBTree::VFunc04(RenderManager* render) {
    int* visible = mUnk08.GetData();
    if (RenderConfig::instance_->mOcclusionAabb != 0) {
        memset(visible, 0, mUnk08.size());
        fn_80045C88(mRoot.get(), RenderManager::instance_->mCamera.GetFrustum(), visible);
    } else {
        memset(visible, 1, mUnk08.size());
    }
}

// Finds out which nodes can be seen. The children of a node that is hidden are not tested.
extern "C" void fn_80045C88(const AABBTree::Node* node, const Frustum& frustum, int* visible) {
    int isVisible = frustum.fn_800502A8(node->mAabb);
    visible[node->mUnk00] = isVisible;
    if (isVisible) {
        isVisible = RenderManager::instance_->fn_800C0A50(node->mAabb);
    }
    for (int i = 0; i < 4; i++) {
        if (node->mChildren[i] != 0 && isVisible) {
            fn_80045C88(node->mChildren[i], frustum, visible);
        }
    }
}

}  // namespace atn
