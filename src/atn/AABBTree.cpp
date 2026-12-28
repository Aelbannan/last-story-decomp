#include "atn/AABBTree.h"

#include "atn/Frustum.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"

#include <string.h>

namespace atn {

AABBTree::AABBTree() {}

AABBTree::~AABBTree() {}

}  // namespace atn

extern "C" atn::AABBTree::Handle fn_80045A24(atn::AABBTree* tree, const atn::AABB& box) {
    atn::AABBTree::Handle handle;
    handle.mNode = tree->mRoot->fn_80045D7C(box, 0);
    handle.mTree = tree;
    return handle;
}

namespace atn {

void AABBTree::Prerender(RenderManager* render) {
    int* visible = mVisible.GetData();
    if (RenderConfig::instance_->mOcclusionAabb != 0) {
        memset(visible, 0, mVisible.size());
        mRoot->fn_80045C88(RenderManager::instance_->mCamera.GetFrustum(), visible);
    } else {
        memset(visible, 1, mVisible.size());
    }
}

AABBTree::Node::~Node() {
    for (int i = 0; i < 4; i++) {
        delete mChildren[i];
    }
}

void AABBTree::Node::fn_80045C88(const Frustum& frustum, int* visible) const {
    int isVisible = frustum.IsVisible(mAabb);
    visible[mIndex] = isVisible;
    if (isVisible) {
        isVisible = RenderManager::instance_->IsBoxVisible(mAabb);
    }
    for (int i = 0; i < 4; i++) {
        if (mChildren[i] != 0 && isVisible) {
            mChildren[i]->fn_80045C88(frustum, visible);
        }
    }
}

AABBTree::Node* AABBTree::Node::fn_80045D7C(const AABB& box, int depth) {
    mAabb = mAabb.GetUnion(box);
    if (depth == 10) {
        return this;
    }
    Vector3 center = (mArea.mMax - mArea.mMin) * 0.5f + mArea.mMin;
    Vector3 difference = box.mMax - center;  // not used, but calculated in the game
    AABB areas[4];
    int count = 0;
    int index = -1;
    for (int i = 0; i < 4; i++) {
        AABB& area = areas[i];
        switch (i) {
            case 0:
                area.mMin = center;
                area.mMin.y = mArea.mMin.y;
                area.mMax = mArea.mMax;
                break;
            case 1:
                area.mMin.x = mArea.mMin.x;
                area.mMin.z = center.z;
                area.mMin.y = mArea.mMin.y;
                area.mMax.x = center.x;
                area.mMax.z = mArea.mMax.z;
                area.mMax.y = mArea.mMax.y;
                break;
            case 2:
                area.mMin = mArea.mMin;
                area.mMax = center;
                area.mMax.y = mArea.mMax.y;
                break;
            case 3:
                area.mMin.x = center.x;
                area.mMin.z = mArea.mMin.z;
                area.mMin.y = mArea.mMin.y;
                area.mMax.x = mArea.mMax.x;
                area.mMax.z = center.z;
                area.mMax.y = mArea.mMax.y;
                break;
        }
        if (area.IsCornerInside(box)) {
            index = i;
            count++;
        }
    }
    if (count > 1) {
        return this;
    }
    if (mChildren[index] == 0) {
        const AABB& area = areas[index];
        Vector3 areaCenter = area.GetCenter();  // these two are not used either
        Vector3 boxCenter = box.GetCenter();
        mChildren[index] = new (MEMORY_TAG_6, "", "", 0) Node(area);
    }
    return mChildren[index]->fn_80045D7C(box, depth + 1);
}

}  // namespace atn
