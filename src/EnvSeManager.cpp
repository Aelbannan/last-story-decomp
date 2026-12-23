#include "EnvSeManager.h"

#include "EnvSeBase.h"
#include "MemoryTag.h"

EnvSeManager* EnvSeManager::SetTask(atn::Task* parent) {
    if (parent != 0 && instance_ == 0) {
        instance_ = new (MEMORY_TAG_12, "", "", 0) EnvSeManager(parent);
    }
    return instance_;
}

bool EnvSeManager::Query() {
    int ready = IsChildTaskAllQueried();
    return ready != 0;
}

EnvSeBase* EnvSeManager::FindPoint(int number) {
    int point = 0;
    for (unsigned int i = 0; i < mSounds.size(); i++) {
        EnvSe& slot = mSounds[i];
        if (slot.mParam.mType == EnvSeParam::ENV_SE_TYPE_POINT) {
            if (point == number) {
                return slot.mTask;
            }
            point++;
        }
    }
    return 0;
}

void EnvSeManager::Stop(int index, int fadeFrames) {
    EnvSe& slot = mSounds[index];
    EnvSeBase* task = slot.mTask;
    slot.mParam.mSound.Stop(fadeFrames, 0);
    if (task != 0) {
        task->SetPlaying(0);
    }
}
