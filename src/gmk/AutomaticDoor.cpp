#include "gmk/AutomaticDoor.h"
#include "Config.h"
#include "MemoryTag.h"
#include "atn/EffectManager.h"

namespace gmk {

AutomaticDoor* AutomaticDoor::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) AutomaticDoor(parent, id, no);
    }
    return 0;
}

AutomaticDoor::AutomaticDoor(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mModel(8, 0x20),
      mUnk5D4(0.0f),
      mUnk5D8(0.0f),
      mUnk5DC(0),
      mUnk5E0(0),
      mUnk5E4(0),
      mUnk5EC(0),
      mUnk5F0(0),
      mUnk5F4(-1),
      mUnk608(0),
      mUnk60C(0),
      mUnk6D0(0) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            mUnk610[i].mUnk00[j] = -1;
        }
    }
}

AutomaticDoor::~AutomaticDoor() {
    if (atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->GroupClear(this, 1, 1);
    }
}

void AutomaticDoor::Draw() {
    if (Config::instance_->mUnk018 != 0) {
        if (GetCurrentModel() != 0) {
            fn_803ED774(GetCurrentModel());
        }
    }
}

int AutomaticDoor::Slot23(int arg) {
    switch (arg) {
    case 0:
        return mUnk5E8;
    case 9:
        return mUnk5EC;
    }
    return 0;
}

atn::Model* AutomaticDoor::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
