#include "gmk/RandomItem.h"
#include "MemoryTag.h"

namespace gmk {

RandomItem* RandomItem::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) RandomItem(parent, id, no);
    }
    return 0;
}

RandomItem::RandomItem(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mUnk118(0),
      mUnk11C(0),
      mUnk120(10.0f),
      mUnk124(0),
      mUnk128(0),
      mUnk144(0),
      mUnk148(0),
      mUnk14C(0),
      mUnk150(0),
      mUnk154(0.0f, 0.0f, 0.0f),
      mUnk160(0),
      mUnk164(5),
      mUnk168(0),
      mUnk260(0) {
    mState = 0;
    mUnk16C.fn_8044D9BC(this);
}

RandomItem::~RandomItem() {}

bool RandomItem::Query() {
    return CheckCommonState() == 0;
}

bool RandomItem::Slot5() {
    if (mUnkF4.IsLoading() || mUnk100.IsLoading() || mUnk10C.IsLoading()) {
        return true;
    }
    return mUnk16C.fn_8044E1BC() != 0;
}

int RandomItem::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    return mState;
}

void RandomItem::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

}  // namespace gmk
