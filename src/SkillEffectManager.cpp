#include "SkillEffectManager.h"

#include "MemoryTag.h"

SkillEffectManager* SkillEffectManager::instance_;

SkillEffectManager* SkillEffectManager::SetTask(atn::Task* parent) {
    if (parent != 0 && instance_ == 0) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) SkillEffectManager(parent);
    }
    return instance_;
}

SkillEffectManager::SkillEffectManager(atn::Task* parent)
    : atn::Task(parent), mLoaded(0), mUnk2924(0), mUnk2928(0) {}

SkillEffectManager::~SkillEffectManager() {
    instance_ = 0;
}

bool SkillEffectManager::Query() {
    int result = 1;
    if (IsLoading() != 0) {
        result = 0;
    }
    if (!IsChildTaskAllQueried()) {
        result = 0;
    }
    if (result != 0) {
        return true;
    }
    return false;
}

void SkillEffectManager::Release() {
    if (mLoaded != 0) {
        mLoaded = 0;
        mUnk284C.Destroy();
        mUnk2858.Destroy();
        mUnk2864.Destroy();
        mUnk2870.Destroy();
        mUnk287C.Destroy();
        mUnk2888.Destroy();
        mUnk2894.Destroy();
        mUnk28A0.Destroy();
        mUnk28AC.Destroy();
        mUnk28B8.Destroy();
        mUnk28C4.Destroy();
        mUnk28D0.Destroy();
        mUnk28DC.Destroy();
        mUnk28E8.Destroy();
        mUnk28F4.Destroy();
        mUnk2900.Destroy();
        mUnk290C.Destroy();
    }
}

int SkillEffectManager::IsLoading() {
    if (mLoaded == 0) {
        return 0;
    }
    int loading = 0;
    if (mUnk284C.IsLoading() || mUnk2858.IsLoading() || mUnk2864.IsLoading() || mUnk2870.IsLoading() ||
        mUnk287C.IsLoading() || mUnk2888.IsLoading() || mUnk2894.IsLoading() || mUnk28C4.IsLoading() ||
        mUnk28D0.IsLoading() || mUnk28DC.IsLoading() || mUnk28E8.IsLoading() || mUnk28F4.IsLoading() ||
        mUnk2900.IsLoading() || mUnk290C.IsLoading() || mUnk2918.IsLoading()) {
        loading = 1;
    }
    if (mUnk28A0.IsLoading() || mUnk28AC.IsLoading() || mUnk28B8.IsLoading()) {
        loading = 1;
    }
    return loading;
}
