#include "atn/LH_ColliTree.h"

#include "Unk8043FA08.h"
#include "atn/LoadColliTree.h"
#include "atn/Loader.h"

namespace atn {

LoadColliTree::~LoadColliTree() {}

void LoadColliTree::VFunc01() {
    if (mState == 2) {
        Unk8043FA08 file(mBuffer);
        mTreeData = file.mTreeData;
        SetState(3);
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
