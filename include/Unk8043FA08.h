#ifndef UNK8043FA08_H
#define UNK8043FA08_H

#include "Unk80442B50.h"
#include "atn/ColliData.h"
#include "std/ostream.h"

// Reader of the files of ColliTree, sizeof 0x34 (0x80472CDC). It corrects the byte order and turns the offsets in the
// buffer into pointers. The names of the members are descriptive.
class Unk8043FA08 {
public:
    explicit Unk8043FA08(char* buffer);  // 0x8043FA08
    ~Unk8043FA08();                      // 0x8043FE90

    void PrintItemNum(std::basic_ostream<char, std::char_traits<char> >& os) const;  // removed by the linker

    Unk80442B50 mFile;              // +0x00
    atn::ColliTreeData* mTreeData;  // +0x20
    atn::ColliTreeItem* mItems;     // +0x24
    unsigned int mItemNum;          // +0x28
    int mIsOffsetSwapped;           // +0x2C, the offsets have the byte order of the other numbers
    int mIsSwapNeeded;              // +0x30

private:
    enum ChunkId {
        CHUNK_TREE = 0x200,
        CHUNK_NODE = 0x201,
        CHUNK_ITEM = 0x203,
        CHUNK_TRANSFORM = 0x204
    };

    void fn_8043FEE8();                                          // 0x8043FEE8: corrects the byte order of all chunks
    void fn_80440184(atn::ColliTreeNode* node);                  // 0x80440184: corrects the byte order
    void fn_80440280(atn::ColliTreeItemData* items, unsigned int num);  // 0x80440280: corrects the byte order
    void fn_80440360(atn::ColliTreeNode* node);                  // 0x80440360: offsets of the node and its children
    void fn_8044058C(atn::ColliTreeItem** items, unsigned int num);  // 0x8044058C: offsets of the list

    void SwapTree(atn::ColliTreeData* tree);
    void SwapTransforms(atn::ColliTransform* transforms, unsigned int num);
    void RelocateTree(atn::ColliTreeData* tree);
    void RelocateItems(atn::ColliTreeItem* items, unsigned int num);
    void RelocateChunks();
};

#endif  // UNK8043FA08_H
