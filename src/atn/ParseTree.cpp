#include "atn/ParseTree.h"

#include <string.h>

namespace atn {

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

}  // namespace atn
