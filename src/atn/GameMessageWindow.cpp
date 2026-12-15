#include "GameMessageWindow.h"

struct Vec4 {
    float x, y, z, w;
};

// Callees that are not matched yet keep their fn_ symbol names (symbols.txt).
extern "C" {
extern unsigned char* gPlayEffectDrawGlobal__3gmk;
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
    if (mState == 1) {
        float rate = mMsg->mUnk50;
        if (rate >= fn_801F6C2C(mMsg)) mState = 2;
    } else if (mState == 3) {
        if ((mMsg->mFlags & 4) == 4 || mMsg->mUnk50 <= 1.0f) {
            mState = 0;
            mMsg->mFlags |= 4;
        }
    } else if (mState == 2) {
        if (mCounter > 0) {
            if (--mCounter == 0) {
                mState = 3;
                mMsg->mUnk54 = -1.5f;
            }
        }
    }

    Vec4 pos;
    fn_80124C6C(&pos, gPlayEffectDrawGlobal__3gmk + 0x48C, 0);
    fn_801F7590(mMsg, "btnUv", pos);
    fn_801F7590(mMsg, "btnUvMask", pos);
}
