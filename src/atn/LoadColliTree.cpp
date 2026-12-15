#include "atn/LoadColliTree.h"

namespace atn {

struct ColliTreeBuilder {
    unsigned int mPad00[8];         // +0x00
    ColliTreeData* mTreeData;       // +0x20
    unsigned int mPad24[5];         // +0x24
};

} // namespace atn

extern "C" void fn_80473104(atn::LoadCore* core, int state);
extern "C" void fn_8043FA08(atn::ColliTreeBuilder* builder, char* buffer);
extern "C" void fn_8043FE90(atn::ColliTreeBuilder* builder, int flag);

namespace atn {

LoadColliTree::~LoadColliTree() {}

void LoadColliTree::VFunc01() {
    if (mState == 2) {
        ColliTreeBuilder builder;
        fn_8043FA08(&builder, mBuffer);
        mTreeData = builder.mTreeData;
        fn_80473104(this, 3);
        fn_8043FE90(&builder, -1);
    }
}

} // namespace atn
