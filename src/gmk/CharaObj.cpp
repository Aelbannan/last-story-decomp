#include "gmk/CharaObj.h"
#include "Config.h"
#include "gmk/GmkChara.h"

namespace gmk {

CharaObj::~CharaObj() {
}

void CharaObj::Draw() {
    if (mVisible != 0) {
        if (Config::instance_->mUnk074 != 0) {
            fn_803EDCF4();
        }
    }
}

bool CharaObj::Slot5() {
    return false;
}

int CharaObj::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    if ((unsigned int)mState > 1) {
        mState = 0;
    }
    return mState;
}

bool CharaObj::Slot22() {
    return mState == 1;
}

void GmkChara::Draw() {
    DrawRegister();
}

void GmkChara::LoopExecute() {
    Update();
}

bool GmkChara::Query() {
    return !IsLoading();
}

} // namespace gmk
