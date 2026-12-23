#include "gmk/WindyItem.h"
#include "MemoryTag.h"

namespace gmk {

WindyItem* WindyItem::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) WindyItem(parent, id, no);
    }
    return 0;
}

WindyItem::WindyItem(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mUnkF4(0),
      mUnkEC8(0),
      mUnkECC(5),
      mUnkED0(2),
      mUnkED4(-1),
      mUnkED8(0),
      mUnkEDC(300),
      mUnkEE0(90),
      mUnkEE4(0),
      mUnkEE8(5),
      mUnkEEC(0),
      mUnkEF0(1500),
      mUnkEF4(10.0f),
      mUnkEF8(0),
      mUnkEFC(0),
      mUnkF00(300),
      mUnkF04(10),
      mUnkF08(0) {
    mState = 0;
    for (int i = 0; i < 8; i++) {
        mUnk288[i].mUnk90.fn_8044D9BC(this);
    }
}

WindyItem::~WindyItem() {}

bool WindyItem::Query() {
    return CheckCommonState() == 0;
}

bool WindyItem::Slot5() {
    if (mUnkF0C.IsLoading() || mUnkF18.IsLoading()) {
        return true;
    }
    for (int i = 0; i < 8; i++) {
        Unk288& unit = mUnk288[i];
        if (unit.mUnk90.fn_8044E1BC()) {
            return true;
        }
    }
    return false;
}

int WindyItem::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    return mState;
}

void WindyItem::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

}  // namespace gmk
