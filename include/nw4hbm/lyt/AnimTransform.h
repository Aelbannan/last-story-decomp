#pragma once
#ifndef NW4HBM_LYT_ANIMTRANSFORM_H
#define NW4HBM_LYT_ANIMTRANSFORM_H

struct TPLPalette {
    unsigned short numEntries; // at 0x0
    unsigned short padding;    // at 0x2
    unsigned int format;       // at 0x4
    unsigned char* tlut;       // at 0x8
};

namespace nw4hbm {
namespace ut {

class LinkListNode {
public:
    LinkListNode() { Init(); }
    void Init() {
        mNext = 0;
        mPrev = 0;
    }
    LinkListNode* GetNext() const { return mNext; }
    LinkListNode* GetPrev() const { return mPrev; }

    LinkListNode* mNext; // at 0x0
    LinkListNode* mPrev; // at 0x4
};

namespace detail {

class LinkListImpl {
public:
    class Iterator {
    public:
        Iterator() : mNode(0) {}
        explicit Iterator(LinkListNode* pNode) : mNode(pNode) {}
        Iterator& operator++() {
            mNode = mNode->mNext;
            return *this;
        }
        LinkListNode* operator->() const { return mNode; }
        LinkListNode* GetNode() const { return mNode; }
        bool operator==(const Iterator& rhs) const { return mNode == rhs.mNode; }
        bool operator!=(const Iterator& rhs) const { return mNode != rhs.mNode; }

    protected:
        LinkListNode* mNode;
    };

    LinkListImpl() : mSize(0) {
        mNode.mNext = &mNode;
        mNode.mPrev = &mNode;
    }
    ~LinkListImpl();

    Iterator GetBeginIter() { return Iterator(mNode.mNext); }
    Iterator GetEndIter() { return Iterator(&mNode); }
    Iterator Insert(Iterator it, LinkListNode* pNode);
    Iterator Erase(Iterator it);
    Iterator Erase(LinkListNode* pNode);
    unsigned int GetSize() const { return mSize; }
    bool IsEmpty() const { return mSize == 0; }
    void Clear();

    unsigned int mSize;      // at 0x0
    LinkListNode mNode;      // at 0x4
};

template <typename T>
inline LinkListNode* GetNodeFromObj(T* pObj, int ofs) {
    unsigned char* pBytes = (unsigned char*)pObj;
    return (LinkListNode*)(pBytes + ofs);
}
template <typename T>
inline T* GetObjFromNode(LinkListNode* pNode, int ofs) {
    unsigned char* pBytes = (unsigned char*)pNode;
    return (T*)(pBytes - ofs);
}

} // namespace detail

template <typename T, int Ofs>
class LinkList : public detail::LinkListImpl {
public:
    class Iterator {
    public:
        Iterator() : mNode(0) {}
        explicit Iterator(LinkListNode* pNode) : mNode(pNode) {}
        T& operator*() const { return *detail::GetObjFromNode<T>(mNode, Ofs); }
        T* operator->() const { return detail::GetObjFromNode<T>(mNode, Ofs); }
        Iterator& operator++() {
            mNode = mNode->mNext;
            return *this;
        }
        Iterator operator++(int) {
            Iterator tmp = *this;
            mNode = mNode->mNext;
            return tmp;
        }
        bool operator==(const Iterator& rhs) const { return mNode == rhs.mNode; }
        bool operator!=(const Iterator& rhs) const { return mNode != rhs.mNode; }
        LinkListNode* GetNode() const { return mNode; }

    protected:
        LinkListNode* mNode;
    };

    Iterator GetBeginIter() { return Iterator(mNode.mNext); }
    Iterator GetEndIter() { return Iterator(&mNode); }
    Iterator Insert(Iterator it, T* pObj) {
        detail::LinkListImpl::Insert(detail::LinkListImpl::Iterator(it.GetNode()), detail::GetNodeFromObj<T>(pObj, Ofs));
        return Iterator(detail::GetNodeFromObj<T>(pObj, Ofs));
    }
    void PushBack(T* pObj) {
        detail::LinkListImpl::Insert(detail::LinkListImpl::Iterator(&mNode), detail::GetNodeFromObj<T>(pObj, Ofs));
    }
    Iterator Erase(Iterator it) {
        return Iterator(detail::LinkListImpl::Erase(detail::LinkListImpl::Iterator(it.GetNode())).GetNode());
    }
    void Erase(T* pObj) { detail::LinkListImpl::Erase(detail::GetNodeFromObj<T>(pObj, Ofs)); }
};

} // namespace ut

namespace lyt {

class Pane;
class Material;
class ResourceAccessor;
class AnimTransform;

namespace res {
class AnimationBlock;
struct DataBlockHeader {
    char kind[4];
    unsigned int size;
};
} // namespace res

class AnimationLink {
public:
    AnimationLink() { Reset(); }

    AnimTransform* GetAnimTransform() const { return mAnimTrans; }
    unsigned short GetIndex() const { return mIdx; }
    void SetIndex(unsigned short val) { mIdx = val; }
    bool IsEnable() const { return !mbDisable; }
    void SetEnable(bool enable) { mbDisable = !enable; }

    void Reset() {
        mLink.Init();
        mbDisable = false;
        mAnimTrans = 0;
        mIdx = 0;
    }
    void Set(AnimTransform* pTransform, unsigned short idx) {
        mAnimTrans = pTransform;
        mIdx = idx;
    }
    void Set(AnimTransform* pTransform, unsigned short idx, bool bDisable) {
        mAnimTrans = pTransform;
        mIdx = idx;
        mbDisable = bDisable;
    }

    ut::LinkListNode mLink;    // at 0x0
    AnimTransform* mAnimTrans; // at 0x8
    unsigned short mIdx;       // at 0xC
    bool mbDisable;            // at 0xE
    unsigned char mPadding;    // at 0xF
};

class AnimTransform {
public:
    AnimTransform();
    virtual ~AnimTransform() {}
    virtual void SetResource(const res::AnimationBlock* pRes, ResourceAccessor* pResAccessor) = 0;
    virtual void Bind(Pane* pPane, bool bRecursive) = 0;
    virtual void Bind(Material* pMaterial) = 0;
    virtual void Animate(unsigned long idx, Pane* pPane) = 0;
    virtual void Animate(unsigned long idx, Material* pMaterial) = 0;

    unsigned short GetFrameSize() const;
    bool IsLoopData() const;
    const res::AnimationBlock* GetAnimResource() const { return mpRes; }
    float GetFrame() const { return mFrame; }
    void SetFrame(float frame) { mFrame = frame; }

    ut::LinkListNode mLink;            // at 0x4
protected:
    const res::AnimationBlock* mpRes;  // at 0xC
    float mFrame;                      // at 0x10
};

} // namespace lyt
} // namespace nw4hbm

#endif // NW4HBM_LYT_ANIMTRANSFORM_H
