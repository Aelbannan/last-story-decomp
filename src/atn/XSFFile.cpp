#include "atn/XSFFile.h"

// Byte order of the processor: 1 if it is little endian. The name is unknown.
extern "C" int fn_8006969C();

namespace atn {

// Descriptive names.
static inline void WriteSwapped(unsigned int value, unsigned int* out) {
    __stwbrx(value, out, 0);
}
static inline void WriteSwapped(unsigned short value, unsigned short* out) {
    __sthbrx(value, out, 0);
}

static const char sMagic[] = "XSF@";
static const char sMagicSwapped[] = "@FSX";

// 0x805BEAD0
XSFFile::XSFFile(char* buffer) : mBuffer(buffer), mUnk04(buffer), mIsValid(0), mIsSwapped(0), mRoot(0) {
    fn_805BEB58();
}

// 0x805BEB18
XSFFile::~XSFFile() {}

// 0x805BEB58
void XSFFile::fn_805BEB58() {
    unsigned int magic = *(const unsigned int*)sMagic;
    unsigned int magicSwapped = *(const unsigned int*)sMagicSwapped;
    unsigned int fileMagic = *(const unsigned int*)mBuffer;
    if (fn_8006969C()) {
        magic = SwapEndian(magic);
        magicSwapped = SwapEndian(magicSwapped);
    }
    if (fileMagic == magic) {
        mIsValid = 1;
        mIsSwapped = 0;
    } else if (fileMagic == magicSwapped) {
        mIsValid = 1;
        mIsSwapped = 1;
        char* position = mBuffer + 4;
        XSFBlock* block = (XSFBlock*)position;
        while (block->mSize != 0) {
            WriteSwapped(block->mSize, &block->mSize);
            WriteSwapped(block->mDepth, &block->mDepth);
            WriteSwapped(block->mFlags, &block->mFlags);
            position += block->mSize;
            block = (XSFBlock*)position;
        }
    } else {
        mIsValid = 0;
    }
    mRoot.mBlock = (const XSFBlock*)(mBuffer + 4);
}

// 0x805BEC6C
XSFNode::XSFNode(const XSFBlock* block) : mBlock(block) {}

// 0x805BEC74
bool XSFNode::HasName() const {
    unsigned short flags = mBlock != 0 ? mBlock->mFlags : 0;
    if (flags & 1) {
        return true;
    }
    return false;
}

// 0x805BECA4
XSFNode XSFNode::GetNext() const {
    XSFNode node(*this);
    if (node.IsValid()) {
        unsigned int depth = node.GetDepth();
        do {
            node.mBlock = (const XSFBlock*)((const char*)node.mBlock + node.mBlock->mSize);
            if (!node.IsValid()) {
                break;
            }
            if (depth == node.GetDepth()) {
                return node;
            }
            if (depth > node.GetDepth()) {
                break;
            }
        } while (node.mBlock->mSize != 0);
    }
    return XSFNode(0);
}

// 0x805BED54
XSFNode XSFNode::GetChild() const {
    XSFNode node(*this);
    if (node.IsValid()) {
        unsigned int depth = node.GetDepth() + 1;
        do {
            node.mBlock = (const XSFBlock*)((const char*)node.mBlock + node.mBlock->mSize);
            if (!node.IsValid()) {
                break;
            }
            if (depth == node.GetDepth()) {
                return node;
            }
            if (depth > node.GetDepth()) {
                break;
            }
        } while (node.mBlock->mSize != 0);
    }
    return XSFNode(0);
}

// 0x805BEE08
unsigned int XSFNode::GetChildNum() const {
    const char* position = (const char*)mBlock;
    unsigned int depth = GetDepth() + 1;
    unsigned int num = 0;
    while (true) {
        XSFNode node((const XSFBlock*)(position + GetSize()));
        if (!node.IsValid()) {
            return num;
        }
        if (depth > node.GetDepth()) {
            return num;
        }
        if (depth == node.GetDepth()) {
            num++;
        }
        position += node.GetSize();
    }
}

}  // namespace atn
