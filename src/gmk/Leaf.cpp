#include "gmk/Leaf.h"
#include "MemoryTag.h"
#include "atn/ModelInstance.h"

namespace gmk {

Leaf* Leaf::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Leaf(parent, id, no);
    }
    return 0;
}

Leaf::~Leaf() {
    for (unsigned int i = 0; i < mPieces.size(); i++) {
        if (mPieces[i].mInstance != 0) {
            delete mPieces[i].mInstance;
        }
    }
}

float Leaf::Slot20() {
    return mSize;
}

}  // namespace gmk
