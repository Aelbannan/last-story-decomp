#include "atn/LH_ColliTree.h"

#include "atn/LoadColliTree.h"
#include "atn/Loader.h"

namespace atn {

struct ColliTreeBuilder {
    unsigned int mPad00[8];         // +0x00
    ColliTreeData* mTreeData;       // +0x20
    unsigned int mPad24[5];         // +0x24
};

} // namespace atn

extern "C" void fn_8043FA08(atn::ColliTreeBuilder* builder, char* buffer);
extern "C" void fn_8043FE90(atn::ColliTreeBuilder* builder, int flag);

namespace atn {

LoadColliTree::~LoadColliTree() {}

void LoadColliTree::VFunc01() {
    if (mState == 2) {
        ColliTreeBuilder builder;
        fn_8043FA08(&builder, mBuffer);
        mTreeData = builder.mTreeData;
        SetState(3);
        fn_8043FE90(&builder, -1);
    }
}

ColliTreeData* LH_ColliTree::fn_80472D64() const {
    return mCore != 0 ? ((LoadColliTree*)mCore)->mTreeData : 0;
}

void LH_ColliTree::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadColliTree>(name, 1);
}

} // namespace atn
