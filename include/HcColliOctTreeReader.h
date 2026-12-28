#ifndef HCCOLLIOCTTREEREADER_H
#define HCCOLLIOCTTREEREADER_H

#include "HcChunkFile.h"
#include "atn/ColliData.h"
#include "std/ostream.h"

// Reader of the files of ColliTree, sizeof 0x34 (0x80472CDC). It corrects the byte order and turns the offsets in the
// buffer into pointers. The names of the class, its members and the header are descriptive. LastWorld_tools.rso has a
// type HC_COLLI_OCT_TREE_IMAGE, very probably atn::ColliTreeData; the files begin with "@HOC".
class HcColliOctTreeReader {
public:
    explicit HcColliOctTreeReader(char* buffer);  // 0x8043FA08
    ~HcColliOctTreeReader();                      // 0x8043FE90

    void PrintItemNum(std::basic_ostream<char, std::char_traits<char> >& os) const;  // removed by the linker

    HcChunkFile mFile;              // +0x00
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

    void SwapChunks();                                           // 0x8043FEE8, name descriptive: corrects the byte order of all chunks
    void SwapNode(atn::ColliTreeNode* node);                     // 0x80440184, name descriptive: corrects the byte order
    void SwapItems(atn::ColliTreeItemData* items, unsigned int num);  // 0x80440280, name descriptive: corrects the byte order
    void RelocateNode(atn::ColliTreeNode* node);  // 0x80440360, name descriptive: offsets of the node and its children
    void RelocateItemList(atn::ColliTreeItem** items, unsigned int num);  // 0x8044058C, name descriptive: offsets of the list

    void SwapTree(atn::ColliTreeData* tree);
    void SwapTransforms(atn::ColliTransform* transforms, unsigned int num);
    void RelocateTree(atn::ColliTreeData* tree);
    void RelocateItems(atn::ColliTreeItem* items, unsigned int num);
    void RelocateChunks();
};

#endif  // HCCOLLIOCTTREEREADER_H
