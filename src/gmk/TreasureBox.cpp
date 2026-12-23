#include "gmk/TreasureBox.h"
#include "MemoryTag.h"

namespace gmk {

TreasureBox* TreasureBox::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) TreasureBox(parent, id, no);
    }
    return 0;
}

TreasureBox::~TreasureBox() {}

bool TreasureBox::Query() {
    if (CheckCommonState() == 0 && IsChildTaskAllQueried() && !mUnk560.fn_8044E1BC()) {
        mState = 1;
        return true;
    }
    return false;
}

void TreasureBox::Draw() {
    if (mState != 6) {
        if (GetCurrentModel() != 0) {
            fn_803ED774(GetCurrentModel());
        }
    }
}

bool TreasureBox::Slot5() {
    bool isLoading = false;
    if (mModel.IsLoading() || mColli.IsLoading() || mUnk54C.IsLoading()) {
        isLoading = true;
    }
    return isLoading;
}

int TreasureBox::Slot23(int arg) {
    return mUnk55C;
}

atn::Model* TreasureBox::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
