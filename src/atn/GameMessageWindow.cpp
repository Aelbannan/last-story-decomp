#include "GameMessageWindow.h"

struct Vec4 {
    __vec2x32float__ mPair0;
    __vec2x32float__ mPair1;
    Vec4() {}
    Vec4(const Vec4& other) : mPair0(other.mPair0), mPair1(other.mPair1) {}
};

// Callees that are not matched yet keep their fn_ symbol names (symbols.txt).
extern "C" {
extern unsigned char* gPlayEffectDrawGlobal__3gmk;
extern char lbl_8074FD38[];
extern float lbl_80885C34;
extern float lbl_80885C40;
int CheckCommonTask__13GimmickCommonFv(atn::Task* task);
float fn_801F6C2C(GameMessageWindowTask* msg);
void fn_801F7590(GameMessageWindowTask* msg, const char* name, Vec4 value);
void fn_80124C6C(Vec4* out, unsigned char* context, int id);
}

GameMessageWindow::~GameMessageWindow() {}

bool GameMessageWindow::Query() {
    if (CheckCommonTask__13GimmickCommonFv(this)) {
        mMsg->SetTaskPause(0);
        mMsg->mFlags |= 4;
        return true;
    }
    return false;
}

void GameMessageWindow::LoopExecute() {
    switch (mState) {
    case 1: {
        float rate = mMsg->mUnk50;
        if (rate >= fn_801F6C2C(mMsg)) mState = 2;
        break;
    }
    case 3:
        if ((mMsg->mFlags & 4) == 4 || mMsg->mUnk50 <= lbl_80885C34) {
            mState = 0;
            mMsg->mFlags |= 4;
        }
        break;
    case 2:
        if (mCounter > 0) {
            if (--mCounter == 0) {
                mState = 3;
                mMsg->mUnk54 = lbl_80885C40;
            }
        }
        break;
    }

    Vec4 pos;
    fn_80124C6C(&pos, gPlayEffectDrawGlobal__3gmk + 0x48C, 0);
    fn_801F7590(mMsg, lbl_8074FD38 + 0x11F, pos);
    fn_801F7590(mMsg, lbl_8074FD38 + 0x125, pos);
}
