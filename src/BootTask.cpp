#include "BootTask.h"
#include "MemoryTag.h"
#include "atn/AudioDevice.h"
#include "atn/SequenceControl.h"
#include "gmk/PlayEffect.h"

struct BootTaskStorage {
    unsigned char mUnknown[10768];
    unsigned int mField;
};

struct BootCallback;

extern "C" {
extern atn::Task* lbl_8087F518;
extern BootTaskStorage* lbl_8087EFE8;
extern BootCallback* lbl_8087F9C0;

void fn_800D2338();
void fn_8046EC7C();
void fn_80046EE0(atn::AudioDevice* device, const char* name);
unsigned int fn_800499D0(atn::AudioDevice* device);
void fn_8057F0FC(BootCallback* callback);
void fn_802144A8();
unsigned int fn_803CE148();
int fn_8046ECC8(atn::Task* task);
atn::SequenceUnitHandle* fn_800C37FC(atn::SequenceControl* control, const char* name);
}

BootTask* BootTask::Create(atn::Task* parent) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) BootTask(parent);
    }
    return 0;
}

bool BootTask::Query() {
    switch (mState) {
    case 0:
        if ((lbl_8087F518->GetFlags() & 2) != 2) {
            break;
        }
        fn_8046EC7C();
        fn_80046EE0(atn::AudioDevice::GetInstance(), "/sound/LastWorld_xx.brsar");
        lbl_8087EFE8->mField = fn_800499D0(atn::AudioDevice::GetInstance());
        if (lbl_8087F9C0 != 0) {
            fn_8057F0FC(lbl_8087F9C0);
        }
        fn_802144A8();
        atn::AudioDevice::GetInstance()->SetSoundHeap(fn_803CE148());
        mState = 1;
        /* fallthrough */
    case 1:
        if (fn_8046ECC8(lbl_8087F518) == 0) {
            mState = 3;
        }
        break;
    }

    return mState == 3;
}

void BootTask::LoopExecute() {
    fn_800D2338();
    gSequenceControl->SetField50(
        fn_800C37FC(gSequenceControl, gmk::gPlayEffectDrawGlobal->mField1B4));
}
