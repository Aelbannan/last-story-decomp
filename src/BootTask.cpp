#include "BootTask.h"
#include "Config.h"
#include "MemoryTag.h"
#include "SetConfig.h"
#include "atn/AudioDevice.h"
#include "atn/Loader.h"
#include "atn/SequenceControl.h"
#include "atn/SoundManager.h"

extern "C" {

void fn_8046EC7C();
void fn_80046EE0(atn::AudioDevice* device, const char* name);
unsigned int fn_800499D0(atn::AudioDevice* device);
void fn_8057F0FC(SetConfig* config);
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
        if ((atn::Loader::sInstance->GetFlags() & 2) != 2) {
            break;
        }
        fn_8046EC7C();
        fn_80046EE0(atn::AudioDevice::GetInstance(), "/sound/LastWorld_xx.brsar");
        atn::SoundManager::instance_->mUnk2A10 = fn_800499D0(atn::AudioDevice::GetInstance());
        if (SetConfig::instance_ != 0) {
            fn_8057F0FC(SetConfig::instance_);
        }
        fn_802144A8();
        atn::AudioDevice::GetInstance()->SetSoundHeap(fn_803CE148());
        mState = 1;
        /* fallthrough */
    case 1:
        if (fn_8046ECC8(atn::Loader::sInstance) == 0) {
            mState = 3;
        }
        break;
    }

    return mState == 3;
}

void BootTask::LoopExecute() {
    DeleteTask();
    gSequenceControl->SetField50(
        fn_800C37FC(gSequenceControl, Config::instance_->mUnk1B4.c_str()));
}
