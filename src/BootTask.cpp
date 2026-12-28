#include "BootTask.h"
#include "Config.h"
#include "GameSoundControl.h"
#include "MemoryTag.h"
#include "SetConfig.h"
#include "atn/AudioDevice.h"
#include "atn/Loader.h"
#include "atn/SequenceControl.h"
#include "atn/SoundManager.h"
#include "db/Database.h"
#include "db/MapEnvSe.h"

atn::Task* BootTask::Create(atn::Task* const parent) {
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
        atn::Loader::sInstance->fn_8046EC7C();
        atn::AudioDevice::GetInstance()->fn_80046EE0("/sound/LastWorld_xx.brsar");
        atn::SoundManager::instance_->mUnk2A10 = atn::AudioDevice::GetInstance()->fn_800499D0();
        if (SetConfig::instance_ != 0) {
            SetConfig::instance_->fn_8057F0FC();
        }
        fn_802144A8();
        atn::AudioDevice::GetInstance()->SetSoundHeap(fn_803CE148());
        mState = 1;
        /* fallthrough */
    case 1:
        if (!atn::Loader::sInstance->fn_8046ECC8()) {
            mState = 3;
        }
        break;
    }

    return mState == 3;
}

void BootTask::LoopExecute() {
    DeleteTask();
    atn::SequenceControl::m_pSequenceControl->SetNextId(atn::SequenceControl::m_pSequenceControl->GetSequenceId(Config::instance_->mUnk1B4.c_str()));
}
