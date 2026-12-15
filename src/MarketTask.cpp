#include "MarketTask.h"

namespace gmk {
struct ShakeOwner {
    unsigned char mPad00[0x10];
    atn::Task mTask;
};

extern ShakeOwner* gShakeCameraScriptObject;
atn::Task* GetScriptObject(atn::Task* arg, char* nameBuf);
int GetScriptParamInt(atn::Task* obj, const char* name, int* dest, int a, int def, int c, int d, int e);
int GetScriptParamFloat(atn::Task* obj, const char* name, float* dest, float minF, float maxF, float defF, int a, int b);
}

struct MarketGlobal {
    unsigned char mPad00[22340];
    unsigned int mField5744;
};

extern "C" {
extern unsigned int lbl_8087F578;
extern MarketGlobal* lbl_8087F430;
extern char lbl_807570D4[];
extern float lbl_808871B4;
extern float lbl_808871B8;
extern float lbl_808871BC;

int rand();
int fn_802179B4();
int fn_80370174(MarketGlobal* global, int value);
void fn_80370320(MarketGlobal* global, int entry, int value, int flag);
void fn_804A233C(MarketTask* task);
void fn_800897D8(gmk::ShakeOwner* owner, atn::Task* script);
}

MarketTask::~MarketTask() {
    lbl_8087F578 = 0;
    mSub.Reset(0, 0);
    if (&mScriptObject244 != 0) {
        atn::Task* script = mScriptObject244;
        if (script != 0 && gmk::gShakeCameraScriptObject != 0) {
            fn_800897D8(gmk::gShakeCameraScriptObject, script);
        }
    }
    gmk::DestroyPlayEffectSub(&mSub, -1);
}

bool MarketTask::Query() {
    atn::Task* script;
    if (lbl_8087F430 != 0) {
        MarketEntry* entry = mEntries;
        for (unsigned int i = 0; i < mCount58; entry++, i++) {
            int count = fn_802179B4();
            int value = rand() % count * 58 + rand() % 58;
            fn_80370320(lbl_8087F430, entry->mField04, value, 1);
        }
    }

    char* scriptName = lbl_807570D4 + 1;
    if (mScriptObject244 == 0 && gmk::gShakeCameraScriptObject != 0) {
        mScriptObject244 = gmk::GetScriptObject(&gmk::gShakeCameraScriptObject->mTask, scriptName);
        script = mScriptObject244;
    } else {
        script = 0;
    }
    gmk::GetScriptParamInt(script, lbl_807570D4 + 8, &mField4C, 1, 999999, 1, 0, 0);
    gmk::GetScriptParamFloat(script, lbl_807570D4 + 17, &mField50, lbl_808871B4, lbl_808871B8, lbl_808871BC, 0, 0);
    gmk::GetScriptParamInt(script, lbl_807570D4 + 23, &mField54, 0, 999999, 1, 0, 0);
    return true;
}

void MarketTask::LoopExecute() {
    if ((int)mSub.mField04 > 0) {
        mSub.mField04--;
    }
    if ((int)mSub.mField04 <= 0 && mSub.mField00 != 0) {
        mSub.Reset(90, 0);
    }
    if (fn_80370174(lbl_8087F430, 250) != 1) {
        if (lbl_8087F430->mField5744 != 0) {
            if (lbl_8087F430->mField5744 % mField4C == 0) {
                fn_804A233C(this);
            }
        }
    }
}

void MarketTask::Draw() {
}
