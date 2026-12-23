#include "SkillEffectManager.h"

#include "MemoryTag.h"
#include "atn/EffectManager.h"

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

// 0x8059C8DC
void SkillEffectManager::fn_8059C8DC(const CharaTask* chara) { atn::EffectManager::instance_->GroupClear(chara, 10, 1); }

// 0x8059C990
void SkillEffectManager::fn_8059C990(const CharaTask* chara) { atn::EffectManager::instance_->GroupClear(chara, 11, 1); }

// 0x8059CA78
void SkillEffectManager::fn_8059CA78(const CharaTask* chara) { atn::EffectManager::instance_->GroupClear(chara, 12, 1); }

// 0x8059CB30
void SkillEffectManager::fn_8059CB30(const CharaTask* chara) { atn::EffectManager::instance_->GroupClear(chara, 13, 1); }

// 0x8059CBE8
void SkillEffectManager::fn_8059CBE8(const CharaTask* chara) { atn::EffectManager::instance_->GroupClear(chara, 14, 1); }

// 0x8059CCA0
void SkillEffectManager::fn_8059CCA0(const CharaTask* chara) { atn::EffectManager::instance_->GroupClear(chara, 15, 1); }

// 0x8059CFB4
void SkillEffectManager::fn_8059CFB4(const CharaTask* chara, int keep) { atn::EffectManager::instance_->GroupClear(chara, 16, !keep); }

// 0x8059D008
void SkillEffectManager::fn_8059D008(const CharaTask* chara, int keep) { atn::EffectManager::instance_->GroupClear(chara, 17, !keep); }

// 0x8059D05C
void SkillEffectManager::fn_8059D05C(const CharaTask* chara, int keep) { atn::EffectManager::instance_->GroupClear(chara, 18, !keep); }

// 0x8059D0B0
void SkillEffectManager::fn_8059D0B0(const CharaTask* chara, int keep) { atn::EffectManager::instance_->GroupClear(chara, 19, !keep); }

// 0x8059D16C
void SkillEffectManager::fn_8059D16C(const CharaTask* chara) { atn::EffectManager::instance_->GroupClear(chara, 20, 1); }
