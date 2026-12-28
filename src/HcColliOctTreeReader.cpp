#include "HcColliOctTreeReader.h"

// All names but the addresses are descriptive, also that of the file (see the header).

static const char sMagic[] = "@HOC";

// The files have offsets in the place of the pointers, relative to the address of the pointer itself.
template <typename T>
static inline void Relocate(T** pointer) {
    *pointer = (T*)((int)pointer + (int)*pointer);
}

inline void HcColliOctTreeReader::SwapTree(atn::ColliTreeData* tree) {
    WriteSwapped(tree->mUnk00, &tree->mUnk00);
    WriteSwapped(tree->mUnk04, &tree->mUnk04);
    for (int i = 0; i < 3; i++) {
        WriteSwapped(tree->mUnk08[i], &tree->mUnk08[i]);
    }
    if (mIsOffsetSwapped != 0) {
        WriteSwapped(tree->mRoot, &tree->mRoot);
    }
}

inline void HcColliOctTreeReader::SwapTransforms(atn::ColliTransform* transforms, unsigned int num) {
    for (unsigned int i = 0; i < num; i++, transforms++) {
        WriteSwapped(transforms->mField00, &transforms->mField00);
        WriteSwapped(transforms->mField08, &transforms->mField08);
        WriteSwapped(transforms->mField04, &transforms->mField04);
    }
}

inline void HcColliOctTreeReader::RelocateTree(atn::ColliTreeData* tree) {
    if (tree == 0) {
        return;
    }
    if (mIsSwapNeeded != 0) {
        SwapTree(tree);
    }
    if (tree->mRoot != 0) {
        Relocate(&tree->mRoot);
        fn_80440360(tree->mRoot);
    }
}

inline void HcColliOctTreeReader::RelocateItems(atn::ColliTreeItem* items, unsigned int num) {
    if (items == 0) {
        return;
    }
    if (mIsSwapNeeded != 0) {
        fn_80440280((atn::ColliTreeItemData*)items, num);
    }
    for (unsigned int i = 0; i < num; i++, items++) {
        if ((unsigned int)items->mTransform != 1) {
            Relocate(&items->mTransform);
        }
    }
}

inline void HcColliOctTreeReader::RelocateChunks() {
    const ChunkEntry* entry = mFile.fn_80442ECC(CHUNK_TREE, 0);
    if (entry != 0) {
        mTreeData = (atn::ColliTreeData*)entry->mData;
    }
    if (mTreeData != 0) {
        RelocateTree(mTreeData);
        entry = mFile.fn_80442ECC(CHUNK_ITEM, 0);
        if (entry != 0) {
            mItems = (atn::ColliTreeItem*)entry->mData;
            mItemNum = entry->mSize / sizeof(atn::ColliTreeItem);
            RelocateItems(mItems, mItemNum);
        }
        entry = mFile.fn_80442ECC(CHUNK_TRANSFORM, 0);
        if (entry != 0) {
            atn::ColliTransform* transforms = (atn::ColliTransform*)entry->mData;
            unsigned int num = entry->mSize / sizeof(atn::ColliTransform);
            if (transforms != 0 && mIsSwapNeeded != 0) {
                SwapTransforms(transforms, num);
            }
        }
    }
}

// 0x8043FA08
HcColliOctTreeReader::HcColliOctTreeReader(char* buffer)
    : mFile(buffer, *(const unsigned int*)sMagic),
      mTreeData(0),
      mItems(0),
      mItemNum(0),
      mIsOffsetSwapped(mFile.mHeader->mUnk0C & 4),
      mIsSwapNeeded(mFile.fn_80442EA4()) {
    if (mIsOffsetSwapped == 0 && mIsSwapNeeded != 0) {
        fn_8043FEE8();
    }
    RelocateChunks();
}

// 0x8043FE90
HcColliOctTreeReader::~HcColliOctTreeReader() {}

// 0x8043FEE8
void HcColliOctTreeReader::fn_8043FEE8() {
    ChunkEntry* entry = mFile.mDirectory->mEntries;
    unsigned int num = mFile.fn_80442EAC();
    for (unsigned int i = 0; i < num; i++, entry++) {
        switch (entry->mId) {
            case CHUNK_NODE:
                fn_80440184((atn::ColliTreeNode*)entry->mData);
                break;
            case CHUNK_TREE:
                SwapTree((atn::ColliTreeData*)entry->mData);
                break;
            case CHUNK_ITEM: {
                unsigned int itemNum = entry->mSize / sizeof(atn::ColliTreeItemData);
                fn_80440280((atn::ColliTreeItemData*)entry->mData, itemNum);
                break;
            }
            case CHUNK_TRANSFORM:
                SwapTransforms((atn::ColliTransform*)entry->mData, entry->mSize / sizeof(atn::ColliTransform));
                break;
        }
    }
}

// 0x80440184
void HcColliOctTreeReader::fn_80440184(atn::ColliTreeNode* node) {
    WriteSwapped(node->mItemNum, &node->mItemNum);
    for (int i = 0; i < 3; i++) {
        WriteSwapped(node->mBox.mMin[i], &node->mBox.mMin[i]);
        WriteSwapped(node->mBox.mMax[i], &node->mBox.mMax[i]);
    }
    if (mIsOffsetSwapped != 0) {
        for (int i = 0; i < 8; i++) {
            WriteSwapped(node->mChildren[i], &node->mChildren[i]);
        }
        WriteSwapped(node->mItems, &node->mItems);
    }
}

// 0x80440280
void HcColliOctTreeReader::fn_80440280(atn::ColliTreeItemData* items, unsigned int num) {
    for (unsigned int i = 0; i < num; i++) {
        WriteSwapped(items[i].mTransform, &items[i].mTransform);
        WriteSwapped(items[i].mUnk04, &items[i].mUnk04);
        for (int j = 0; j < 3; j++) {
            WriteSwapped(items[i].mTriangle.mVertex0[j], &items[i].mTriangle.mVertex0[j]);
            WriteSwapped(items[i].mTriangle.mVertex1[j], &items[i].mTriangle.mVertex1[j]);
            WriteSwapped(items[i].mTriangle.mVertex2[j], &items[i].mTriangle.mVertex2[j]);
            WriteSwapped(items[i].mTriangle.mNormal[j], &items[i].mTriangle.mNormal[j]);
            WriteSwapped(items[i].mTriangle.mCenter[j], &items[i].mTriangle.mCenter[j]);
        }
        WriteSwapped(items[i].mTriangle.mRadius, &items[i].mTriangle.mRadius);
    }
}

// 0x80440360
void HcColliOctTreeReader::fn_80440360(atn::ColliTreeNode* node) {
    if (node == 0) {
        return;
    }
    if (mIsSwapNeeded != 0) {
        fn_80440184(node);
    }
    for (int i = 0; i < 8; i++) {
        if (node->mChildren[i] != 0) {
            Relocate(&node->mChildren[i]);
            fn_80440360(node->mChildren[i]);
        }
    }
    if (node->mItems != 0) {
        Relocate(&node->mItems);
        fn_8044058C(node->mItems, node->mItemNum);
    }
}

// 0x8044058C
void HcColliOctTreeReader::fn_8044058C(atn::ColliTreeItem** items, unsigned int num) {
    if (items == 0) {
        return;
    }
    for (unsigned int i = 0; i < num; i++, items++) {
        if (mIsSwapNeeded != 0) {
            WriteSwapped(*items, items);
        }
        Relocate(items);
    }
}

// Removed by the linker. Reconstructed from the guards of the num_put and numpunct facets in 0x804405CC, which a file only
// gets when it writes a number to a stream; the name and body are not proven. Which number it was is unknown.
void HcColliOctTreeReader::PrintItemNum(std::basic_ostream<char, std::char_traits<char> >& os) const {
    os << mItemNum;
}
