#pragma once
#ifndef NW4HBM_LYT_LAYOUT_H
#define NW4HBM_LYT_LAYOUT_H
typedef void PlacementTarget;
inline PlacementTarget* operator new(unsigned long, PlacementTarget* p) { return p; }

#include "nw4hbm/lyt/AnimTransform.h"

struct MEMAllocator;

extern "C" {
unsigned char* MEMAllocFromAllocator(MEMAllocator* allocator, unsigned int size);
void MEMFreeToAllocator(MEMAllocator* allocator, unsigned char* block);
unsigned char* memset(unsigned char* pDst, int val, unsigned long num);
extern MEMAllocator* lbl_807CA1F8[3];
}

typedef const void ResBuffer;

namespace nw4hbm {
namespace ut {
template <typename T> class TagProcessorBase;
} // namespace ut

namespace lyt {

class DrawInfo;
class GroupContainer;
class Pane;

namespace res {

struct BinaryFileHeader {
    char signature[4];        // at 0x0
    unsigned short byteOrder; // at 0x4
    unsigned short version;   // at 0x6
    unsigned int fileSize;    // at 0x8
    unsigned short headerSize; // at 0xC
    unsigned short dataBlocks; // at 0xE
};

struct Size {
    float width;  // at 0x0
    float height; // at 0x4
};

struct Layout {
    DataBlockHeader blockHeader; // at 0x0
    unsigned char originType;    // at 0x8
    unsigned char padding[3];    // at 0x9
    Size layoutSize;             // at 0xC
};
} // namespace res


namespace res {
struct TextureList;
struct FontList;
struct MaterialList;
struct Group {
    DataBlockHeader blockHeader; // at 0x0
    char name[16];               // at 0x8
    unsigned short paneNum;      // at 0x18
    unsigned short padding;      // at 0x1A
};
} // namespace res

struct ResBlockSet {
    const res::TextureList* pTextureList;     // at 0x0
    const res::FontList* pFontList;           // at 0x4
    const res::MaterialList* pMaterialList;   // at 0x8
    ResourceAccessor* pResAccessor;           // at 0xC
};

namespace detail {
struct PaneLink;
}

class Group {
public:
    Group(const res::Group* pRes, Pane* pRootPane);
    virtual ~Group();

protected:
    unsigned int mField4;                    // at 0x4
    unsigned int mField8;                    // at 0x8
    ut::LinkList<detail::PaneLink, 0> mPaneLinkList; // at 0xC
    char mName[16];                          // at 0x18
    bool mbUserAllocated;                    // at 0x28
    unsigned char mPadding29[3];             // at 0x29
};

class GroupContainer {
public:
    ~GroupContainer();
    void AppendGroup(Group* pGroup);
    Group* FindGroupByName(const char* pName);

protected:
    ut::LinkList<Group, 4> mGroupList; // at 0x0
};

namespace detail {
bool TestFileHeader(const res::BinaryFileHeader& fileHeader, unsigned int signature);
bool TestFileVersion(const res::BinaryFileHeader& fileHeader);
} // namespace detail

struct Rect {
    float left;   // at 0x0
    float top;    // at 0x4
    float right;  // at 0x8
    float bottom; // at 0xC

    Rect() : left(0.0f), top(0.0f), right(0.0f), bottom(0.0f) {}
    Rect(float l, float t, float r, float b) : left(l), top(t), right(r), bottom(b) {}
};

class Layout {
public:
    Layout();
    virtual ~Layout();
    virtual bool Build(const ResBuffer* pLytRes, ResourceAccessor* pResAcsr);
    virtual AnimTransform* CreateAnimTransform(const ResBuffer* pAnimRes, ResourceAccessor* pResAcsr);
    virtual void BindAnimation(AnimTransform* pAnimTrans);
    virtual void UnbindAnimation(AnimTransform* pAnimTrans);
    virtual void UnbindAllAnimation();
    virtual void SetAnimationEnable(AnimTransform* pAnimTrans, bool bEnable);
    virtual void CalculateMtx(const DrawInfo& drawInfo);
    virtual void Draw(const DrawInfo& drawInfo);
    virtual void Animate(unsigned long option);
    virtual void SetTagProcessor(ut::TagProcessorBase<wchar_t>* pTagProcessor);

    Rect GetLayoutRect() const;

    ut::LinkList<AnimTransform, 4>& GetAnimTransformList() { return mAnimTransList; }
    Pane* GetRootPane() const { return mpRootPane; }
    GroupContainer* GetGroupContainer() const { return mpGroupContainer; }

    static unsigned char* AllocMemory(unsigned int size) {
        return MEMAllocFromAllocator(lbl_807CA1F8[0], size);
    }
    static void FreeMemory(unsigned char* pBlock) {
        MEMFreeToAllocator(lbl_807CA1F8[0], pBlock);
    }

    template <typename T>
    static T* NewArray(unsigned int num) {
        unsigned char* pMem = AllocMemory(num * sizeof(T));
        if (pMem == 0) {
            return 0;
        }
        T* pAry = (T*)pMem;
        for (unsigned int i = 0; i < num; i++) {
            new (&pAry[i]) T();
        }
        return pAry;
    }

    template <typename T>
    static T* NewObj() {
        unsigned char* pMem = AllocMemory(sizeof(T));
        if (pMem != 0) {
            return new ((T*)pMem) T();
        }
        return 0;
    }

    template <typename T, typename P1>
    static T* NewObj(P1 param1) {
        unsigned char* pMem = AllocMemory(sizeof(T));
        if (pMem != 0) {
            return new ((T*)pMem) T(param1);
        }
        return 0;
    }

    template <typename T, typename P1, typename P2>
    static T* NewObj(P1 param1, P2 param2) {
        unsigned char* pMem = AllocMemory(sizeof(T));
        if (pMem != 0) {
            return new ((T*)pMem) T(param1, param2);
        }
        return 0;
    }

    template <typename T>
    static void DeleteObj(T* pObj) {
        if (pObj) {
            pObj->~T();
            FreeMemory((unsigned char*)pObj);
        }
    }

    template <typename T>
    static void DeletePrimArray(T* pAry) {
        if (pAry) {
            FreeMemory((unsigned char*)pAry);
        }
    }

protected:
    static Pane* BuildPaneObj(long kind, const ResBuffer* pData, const ResBlockSet& resBlockSet);

    ut::LinkList<AnimTransform, 4> mAnimTransList; // at 0x4
    Pane* mpRootPane;                              // at 0x10
    GroupContainer* mpGroupContainer;              // at 0x14
    res::Size mLayoutSize;                         // at 0x18
    unsigned char mbOriginCenter;                    // at 0x20
    unsigned char mPadding21[3];                   // at 0x21
};

} // namespace lyt
} // namespace nw4hbm

#endif // NW4HBM_LYT_LAYOUT_H
