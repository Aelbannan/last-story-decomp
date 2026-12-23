#include "atn/ParseTree.h"

#include "MemoryTag.h"
#include "atn/StringUtil.h"
#include "atn/ValueNode.h"
#include "atn/VariableNode.h"

#include <new>
#include <string.h>

namespace atn {

static int sNodeOffset;    // place of the next node in mNodeBuffer
static int sIsSingleNode;  // the next node is the first one, which goes to mValueBuffer

ParseTree::ParseTree() : mRoot(0), mNodeBuffer(0), mOperatorNum(0) {
    memset(mValueBuffer, 0, sizeof(mValueBuffer));
}

ParseTree::~ParseTree() {
    if (mNodeBuffer != 0) {
        delete[] mNodeBuffer;
        mNodeBuffer = 0;
    }
    memset(mValueBuffer, 0, sizeof(mValueBuffer));
    mOperatorNum = 0;
    mRoot = 0;
}

int ParseTree::Parse(const char* text) {
    if (mNodeBuffer != 0) {
        delete[] mNodeBuffer;
        mNodeBuffer = 0;
    }
    memset(mValueBuffer, 0, sizeof(mValueBuffer));
    mOperatorNum = 0;
    mRoot = 0;

    int error = 0;
    if (fn_800A5F18(text, &error, &mOperatorNum)) {
        if (mOperatorNum > 0) {
            unsigned int size = mOperatorNum * sizeof(ValueNode) + mOperatorNum * 16;
            mNodeBuffer = new (MEMORY_TAG_8, "", "", 0) unsigned char[size];
            memset(mNodeBuffer, 0, size);
        }
        sNodeOffset = 0;
        sIsSingleNode = 1;
        mRoot = fn_800A6198(text, -1);
    }
    if (mRoot == 0) {
        return 0;
    }
    return 1;
}

// Not written: 0x800A5F18 and 0x800A6198.

BaseNode* ParseTree::CreateLeaf(const char* text) {
    ValueNode* node = CreateValue();
    node->SetValue(atof(text));
    return node;
}

ValueNode* ParseTree::CreateValue() {
    ValueNode* node;
    if (sIsSingleNode) {
        node = new (mValueBuffer) ValueNode();
        sIsSingleNode = 0;
    } else {
        node = new (mNodeBuffer + sNodeOffset) ValueNode();
        sNodeOffset += sizeof(ValueNode);
    }
    return node;
}

VariableNode* ParseTree::CreateVariable() {
    VariableNode* node;
    if (sIsSingleNode) {
        node = new (mValueBuffer) VariableNode();
        sIsSingleNode = 0;
    } else {
        node = new (mNodeBuffer + sNodeOffset) VariableNode();
        sNodeOffset += sizeof(VariableNode);
    }
    return node;
}

}  // namespace atn
