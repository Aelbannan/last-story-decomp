#include "SkillEffectManager.h"

#include "Arms.h"
#include "BattleTask.h"
#include "CharaTask.h"
#include "EnemyManager.h"
#include "EnemyTask.h"
#include "GameTask.h"
#include "GameUI.h"
#include "MP/Manager2.h"
#include "MapManager.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/EffectManager.h"
#include "atn/Sphere.h"
#include "atn/static_vector.h"

#include <string.h>
#include "std/pair.h"

static const char* const sUnk808881C0 = "effect/ef_sc001a.efp";
static const char* const sUnk808881C4 = "effect/ef_sc021a.efp";
static const char* const sUnk808881C8 = "effect/ef_sc006a.efp";
static const char* const sUnk808881CC = "effect/ef_sc028a.efp";
static const char* const sUnk808881D0 = "effect/ef_sc020a.efp";
static const char* const sUnk808881D4 = "effect/ef_sc034.efp";
static const char* const sUnk808881D8 = "effect/ef_sc016a.efp";
static const char* const sUnk808881DC = "ef_mw003f_01.eff";
static const char* const sUnk808881E0 = "/effect/ef_ui002a.efp";
static const char* const sUnk808881E4 = "/effect/ef_sc033d.efp";
static const char* const sUnk808881E8 = "/effect/ef_ms003e.efp";
static const char* const sUnk808881EC = "/effect/ef_sp013c.efp";
static const char* const sUnk808881F0 = "/effect/ef_mw003e.efp";

namespace {

// Inlined in 0x8059CCB0, the name is descriptive.
inline bool IsSpecialWeapon(const CharaTask* chara) {
    if (chara->mUnk648 == 0 || chara->mUnk648->mParam == 0 || chara->mUnk648->mParam->mCategory != 0) {
        return false;
    }
    int number = chara->mUnk648->mParam->mNumber % 1000;
    if ((406 <= number && number <= 412) || (883 <= number && number <= 886)) {
        return true;
    }
    return false;
}

}  // namespace

SkillEffectManager* SkillEffectManager::instance_;

// 0x8059AB9C
SkillEffectManager* SkillEffectManager::SetTask(atn::Task* parent) {
    if (parent != 0 && instance_ == 0) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) SkillEffectManager(parent);
    }
    return instance_;
}

// 0x8059AC0C
SkillEffectManager::SkillEffectManager(atn::Task* parent)
    : atn::Task(parent), mLoaded(0), mUnk2924(0), mUnk2928(0) {}

// 0x8059AD10
SkillEffectManager::~SkillEffectManager() {
    instance_ = 0;
}

// 0x8059AF70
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

// 0x8059AFDC
void SkillEffectManager::LoadRequest() {
    if (mLoaded == 0) {
        mLoaded = 1;
        mUnk284C.LoadRequest(sUnk808881C0);
        mUnk2858.LoadRequest(sUnk808881C4);
        mUnk2864.LoadRequest(sUnk808881C8);
        mUnk2870.LoadRequest(sUnk808881CC);
        mUnk287C.LoadRequest(sUnk808881D0);
        mUnk2888.LoadRequest(sUnk808881D4);
        mUnk2894.LoadRequest(sUnk808881D8);
        mUnk28A0.LoadRequest(sUnk808881DC);
        mUnk28AC.LoadRequest(sUnk808881E0);
        mUnk28C4.LoadRequest("data/efp/ef_we017_01.eff");
        mUnk28D0.LoadRequest("data/efp/ef_we029_01.eff");
        mUnk28DC.LoadRequest("data/efp/ef_we027_01.eff");
        mUnk28E8.LoadRequest("data/efp/ef_we028_01.eff");
        mUnk28F4.LoadRequest(sUnk808881E4);
        mUnk2900.LoadRequest(sUnk808881E8);
        mUnk290C.LoadRequest(sUnk808881EC);
        mUnk2918.LoadRequest(sUnk808881F0);
    }
}

// 0x8059B0F4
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

// 0x8059B1B8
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

// Number of effects of the skill type 4 on the side of the character, like fn_8059D310 for type 5. Inlined in LoopExecute,
// the name is descriptive.
inline int SkillEffectManager::CountType4(const CharaTask* player) {
    int count = 0;
    for (int j = 0; j < 32; j++) {
        if (mEffects[j].mOwner != 0 && mEffects[j].mOwner->fn_8016F3D0(player, 1)) {
            if (mEffects[j].mSkill != 0 && fn_8021A960(mEffects[j].GetSkill())) {
                count++;
            }
        }
    }
    return count;
}

// 0x8059B32C
void SkillEffectManager::LoopExecute() {
    SkillEffect* effects = mEffects;
    int i;
    for (i = 0; i < 32; i++) {
        effects[i].fn_80599458(mUnk2928);
    }
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (player != 0 && player->mStatus.mHP < 0.3f * player->mStatus.mUnkE8.mUnk84) {
        fn_8059D17C();
    } else if (lbl_8087F610 != 0) {
        for (i = 0; i < 32; i++, effects++) {
            if (effects->IsActive() && effects->mUnk60 > 90) {
                effects->fn_8059A200(0);
            }
        }
    } else {
        fn_8059D26C(0);
    }
    if (GameTask::instance_ != 0 && player != 0) {
        GameTask::instance_->SetGlobalFlag(199, CountType4(player), 0);
    }
}

// 0x8059B5FC
void SkillEffectManager::Draw() {
    SkillEffect* effect = mEffects;
    for (int i = 0; i < 32; i++, effect++) {
        if (effect->IsActive()) {
            effect->fn_80599C70();
        }
    }
}

// 0x8059B670
SkillEffect* SkillEffectManager::fn_8059B670(const db::SkillBase* skill, CharaTask* owner, CharaTask* target,
                                             const atn::Vector3& position, const atn::Vector3& rotation, float scale,
                                             const boost::function<void(SkillEffect*)>& callback) {
    if (skill->mUnk02 == 7) {
        fn_8059B8AC(skill, owner, position, rotation);
    } else {
        SkillEffect* effect = FindFree();
        if (effect != 0) {
            effect->fn_805989A8(skill, owner, target, position, rotation, scale, callback);
            if (lbl_8087F610 != 0 && fn_8021A984(skill)) {
                effect->fn_8059A0B8(&mUnk28A0);
            }
        }
        return effect;
    }
    return 0;
}

// Removes the skill of this character from all players and enemies. Inlined in 0x8059B8AC, the name is descriptive.
static inline void ClearSkill(const db::Skill* skill, const CharaTask* chara) {
    if (PlayerManager::instance_ != 0) {
        for (PlayerTask* p = PlayerManager::instance_->GetHead(); p != 0; p = p->GetNext()) {
            p->fn_80178864(skill, chara);
        }
    }
    if (EnemyManager::instance_ != 0) {
        for (EnemyTask* e = EnemyManager::instance_->GetHead(); e != 0; e = e->GetNext()) {
            e->fn_80178864(skill, chara);
        }
    }
}

// 0x8059B8AC
void SkillEffectManager::fn_8059B8AC(const db::SkillBase* skill, CharaTask* owner, const atn::Vector3& position,
                                     const atn::Vector3& rotation) {
    atn::static_vector<std::pair<const db::Skill*, CharaTask*>, 32> list1;
    atn::static_vector<std::pair<const db::Skill*, CharaTask*>, 32> list2;
    atn::static_vector<std::pair<SkillEffect*, const db::Skill*>, 32> list3;
    for (unsigned int i = 0; i < 32; i++) {
        SkillEffect* effect = SkillEffectManager::instance_->GetEffect(i);
        const db::SkillBase* effectSkill = 0;
        if (effect != 0) {
            effectSkill = effect->GetSkill();
        }
        if (effect != 0 && effect->IsActive() && (effectSkill->mUnkAC & 0x40) != 0x40) {
            atn::Vector3 diff = effect->mPosition - position;
            float range = effect->GetRadius() + 0.3f * skill->mEffect.mUnk44;
            if (diff.GetSquareLength() < range * range) {
                int flag = 1;
                if (effect->mOwner->fn_8016F3D0(owner, 1)) {
                    flag = 0;
                    const db::Skill* nextSkill =
                        effectSkill->mEffect.mUnk5C > 0 ? db::GetSkill(effectSkill->mEffect.mUnk5C) : 0;
                    if (nextSkill != 0) {
                        if ((skill->mUnkAC & 0x20) != 0x20 && nextSkill->mUnkC8 > 0) {
                            nextSkill = db::GetSkill(nextSkill->mUnkC8);
                        }
                        if (fn_8021A8D0(nextSkill) || fn_8021A918(nextSkill)) {
                            list2.push_back(std::make_pair(nextSkill, lbl_8087F610 == 0 ? effect->mOwner : owner));
                        } else {
                            list1.push_back(std::make_pair(nextSkill, lbl_8087F610 == 0 ? effect->mOwner : owner));
                        }
                    }
                    if (owner->mUnk12A7_04) {
                        flag = 1;
                    }
                }
                if (flag != 0) {
                    const db::Skill* clearSkill = db::GetSkill(effectSkill->mEffect.mUnk58);
                    ClearSkill(clearSkill, effect->mOwner);
                    const db::Skill* nextSkill =
                        effectSkill->mEffect.mUnk5C > 0 ? db::GetSkill(effectSkill->mEffect.mUnk5C) : 0;
                    if (nextSkill != 0) {
                        list3.push_back(std::make_pair(effect, nextSkill));
                    }
                }
                effect->fn_805991E4();
            }
        }
    }
    for (unsigned int i = 0; i < list2.size(); i++) {
        if (!owner->mUnk12A7_04 || fn_8021A9CC(list2[i].first)) {
            BattleTask* battle = BattleTask::instance_;
            battle->fn_800FB4B0(list2[i].second, list2[i].first, battle->GetHitId(), position, 1, 30, -1, 0);
            if (list2[i].first != 0 && owner != 0) {
                BattleTask::instance_->fn_801070C8(list2[i].first->mUnkB0, 0, 0, 0, owner->mPosition, owner->mRotation,
                                                   1.0f, atn::Color(1.0f, 1.0f, 1.0f, 1.0f));
                BattleTask::instance_->fn_80107208(list2[i].first->mUnkB0, owner->mPosition, 1.0f);
            }
        }
        if (GameUI::instance_ != 0) {
            GameUI::GetInstance()->fn_803E6890(list2[i].second, list2[i].first);
        }
    }
    for (unsigned int i = 0; i < list1.size(); i++) {
        if (!owner->mUnk12A7_04) {
            BattleTask* battle = BattleTask::instance_;
            battle->fn_800FBA30(list1[i].second, owner, list1[i].first, battle->GetHitId(), position,
                                owner->mRotation);
        }
        if (GameUI::instance_ != 0) {
            GameUI::GetInstance()->fn_803E6890(list1[i].second, list1[i].first);
        }
    }
    for (unsigned int i = 0; i < list3.size(); i++) {
        if (!owner->mUnk12A7_04) {
            float scale = list3[i].first->fn_80599FB8(1);
            BattleTask::instance_->fn_800FB1BC(list3[i].first->mOwner, list3[i].second, list3[i].first->mPosition,
                                               list3[i].first->mRotation, 0, 0, scale);
        }
        if (GameUI::instance_ != 0) {
            GameUI::GetInstance()->fn_803E6890(list3[i].first->mOwner, list3[i].second);
        }
    }
}

// 0x8059C088
void SkillEffectManager::fn_8059C088(CharaTask* chara) {
    if (chara->IsFreezeTask() || chara->IsUnkI()) {
        chara->fn_80178A6C();
        return;
    }
    int check = 1;
    if (chara->mCtrlMode == 6 && (chara->mUnk560 == 27 || chara->mUnk560 == 28)) {
        check = 0;
    }
    if (check == 0) {
        return;
    }
    SkillEffect* effect = mEffects;
    for (int i = 0; i < 32; i++, effect++) {
        if (!effect->IsActive()) {
            continue;
        }
        if (effect->fn_80599D64(chara, 1)) {
            if (fn_8021A960(effect->mSkill)) {
                if (chara->mUnk12A5_40 == 1 && !chara->mUnk12AA_80) {
                    continue;
                }
                if (chara->mUnk12A5_20 == 1) {
                    continue;
                }
                if (chara->IsUnkI()) {
                    continue;
                }
                if (chara->mUnk12AB_02) {
                    continue;
                }
                if (chara->mType == 0 && chara->mCtrlMode == 6 && chara->mUnk560 == 14) {
                    continue;
                }
            }
            if (chara->mUnk12A5_40 == 1 && (chara->fn_80179730(effect->mSkill, 0) & 0x100u) == 0x100u) {
                continue;
            }
            chara->fn_801784BC(effect, 0);
        } else if (fn_8021A960(effect->mSkill) && effect->fn_80599D64(chara, 0)) {
            const db::Skill* skill = effect->mSkill;
            if (skill->mUnk74[0] > 0.0f || skill->mUnk74[1] > 0.0f || skill->mUnk74[4] > 0.0f ||
                skill->mUnk74[3] > 0.0f) {
                chara->fn_801784BC(effect, 1);
            }
        }
    }
}

// 0x8059C2AC
void SkillEffectManager::fn_8059C2AC(const CharaTask* chara, const db::Skill* skill) {
    SkillEffect* effect = mEffects;
    for (int i = 0; i < 32; i++, effect++) {
        if (effect->mTarget == chara && (skill == 0 || effect->mSkill == skill)) {
            effect->fn_805991E4();
        }
    }
}

// 0x8059C330
void SkillEffectManager::fn_8059C330(int clearCallback) {
    SkillEffect* effect = mEffects;
    for (int i = 0; i < 32; i++, effect++) {
        if (effect->IsActive()) {
            if (clearCallback != 0) {
                effect->fn_8059C3F8(0);
            }
            effect->fn_805991E4();
        }
    }
}

// 0x8059C5E0
SkillEffect* SkillEffectManager::fn_8059C5E0(const CharaTask* owner, int skillId, int flags) {
    SkillEffect* effect = mEffects;
    for (int i = 0; i < 32; effect++, i++) {
        if (effect->IsActive()) {
            if (owner != 0 && effect->mOwner != owner) {
                continue;
            }
            if (skillId > 0 && skillId != effect->mSkill->mId) {
                continue;
            }
            if (flags > 0 && (flags & effect->mSkill->mUnkAC) != flags) {
                continue;
            }
            return effect;
        }
    }
    return 0;
}

// 0x8059C6E0
bool SkillEffectManager::fn_8059C6E0(const db::Skill* skill, const CharaTask* owner) {
    if (skill == 0) {
        return false;
    }
    return fn_8059C5E0(owner, skill->mId, skill->mUnkAC) != 0;
}

// 0x8059C804
void SkillEffectManager::fn_8059C804(CharaTask* chara) {
    atn::eff::nbEffGroup(chara, 10);
    const atn::EfpFile& efp = (chara->mType == 2 && lbl_8087F610 == 0) ? mUnk2858 : mUnk284C;
    atn::EffectManager::instance_->PlayEfp(efp, &chara->mModel, atn::Vector3(0.0f, 0.0f, 0.0f),
                                           atn::Vector3(0.0f, 0.0f, 0.0f), chara->mUnk1258);
}

// 0x8059C8DC
void SkillEffectManager::fn_8059C8DC(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 10, 1);
}

// 0x8059C8EC
void SkillEffectManager::fn_8059C8EC(CharaTask* chara) {
    atn::eff::nbEffGroup(chara, 11);
    atn::EffectManager::instance_->PlayEfp(mUnk2864, &chara->mModel, 1.0f);
}

// 0x8059C990
void SkillEffectManager::fn_8059C990(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 11, 1);
}

// 0x8059C9A0
void SkillEffectManager::fn_8059C9A0(CharaTask* chara) {
    atn::eff::nbEffGroup(chara, 12);
    const atn::EfpFile& efp = (chara->mType == 2 && lbl_8087F610 == 0) ? mUnk287C : mUnk2870;
    atn::EffectManager::instance_->PlayEfp(efp, &chara->mModel, atn::Vector3(0.0f, 0.0f, 0.0f),
                                           atn::Vector3(0.0f, 0.0f, 0.0f), chara->mUnk1258);
}

// 0x8059CA78
void SkillEffectManager::fn_8059CA78(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 12, 1);
}

// 0x8059CA88
void SkillEffectManager::fn_8059CA88(CharaTask* chara) {
    atn::eff::nbEffGroup(chara, 13);
    atn::EffectManager::instance_->PlayEfp(mUnk2888, &chara->mModel, atn::Vector3(0.0f, 0.0f, 0.0f),
                                           atn::Vector3(0.0f, 0.0f, 0.0f), chara->mUnk1258);
}

// 0x8059CB30
void SkillEffectManager::fn_8059CB30(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 13, 1);
}

// 0x8059CB40
void SkillEffectManager::fn_8059CB40(CharaTask* chara) {
    atn::eff::nbEffGroup(chara, 14);
    atn::EffectManager::instance_->PlayEfp(mUnk2894, &chara->mModel, atn::Vector3(0.0f, 0.0f, 0.0f),
                                           atn::Vector3(0.0f, 0.0f, 0.0f), chara->mUnk1258);
}

// 0x8059CBE8
void SkillEffectManager::fn_8059CBE8(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 14, 1);
}

// 0x8059CBF8
void SkillEffectManager::fn_8059CBF8(CharaTask* chara) {
    atn::eff::nbEffGroup(chara, 15);
    atn::EffectManager::instance_->PlayEfp(mUnk28AC, &chara->mModel, atn::Vector3(0.0f, 0.0f, 0.0f),
                                           atn::Vector3(0.0f, 0.0f, 0.0f), chara->mUnk1258);
}

// 0x8059CCA0
void SkillEffectManager::fn_8059CCA0(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 15, 1);
}

// 0x8059CCB0
void SkillEffectManager::fn_8059CCB0(CharaTask* chara, int group, const atn::EffFile* eff, const atn::Vector3& offset) {
    if (chara->mUnk648 == 0) {
        return;
    }
    ArmsParam* param = chara->mUnk648->mParam;
    if (strlen(param->mUnk8C.c_str()) == 0) {
        return;
    }
    float scale = param->mUnkB8 == 1 ? 0.5f : 1.0f;
    atn::Vector3 pos(offset * scale);
    if (IsSpecialWeapon(chara)) {
        pos.y += -9.0f * scale;
    }
    atn::eff::nbEffGroup(chara, group);
    atn::EffectManager::GetInstance()->PlayEx(eff, -1, 3, chara->mUnk648->fn_8026615C(), &pos, 0, scale, 0, 0, -1, 1);
    if (chara->mUnk64C != 0) {
        float scale2 = chara->mUnk64C->mParam->mUnkB8 == 1 ? 0.5f : 1.0f;
        pos = offset * scale2;
        if (IsSpecialWeapon(chara)) {
            pos.y += -9.0f * scale2;
        }
        atn::EffectManager::instance_->PlayEx(eff, -1, 3, &chara->mUnk64C->mModel, &pos, 0, scale2, 0, 0, -1, 1);
    }
}

// 0x8059CF74
void SkillEffectManager::fn_8059CF74(CharaTask* chara) {
    fn_8059CCB0(chara, 16, &mUnk28C4, atn::Vector3(0.0f, 7.0f, 0.0f));
}

// 0x8059CFB4
void SkillEffectManager::fn_8059CFB4(const CharaTask* chara, int keep) {
    atn::EffectManager::instance_->GroupClear(chara, 16, !keep);
}

// 0x8059CFC8
void SkillEffectManager::fn_8059CFC8(CharaTask* chara) {
    fn_8059CCB0(chara, 17, &mUnk28D0, atn::Vector3(0.0f, 4.0f, 0.0f));
}

// 0x8059D008
void SkillEffectManager::fn_8059D008(const CharaTask* chara, int keep) {
    atn::EffectManager::instance_->GroupClear(chara, 17, !keep);
}

// 0x8059D01C
void SkillEffectManager::fn_8059D01C(CharaTask* chara) {
    fn_8059CCB0(chara, 18, &mUnk28DC, atn::Vector3(0.0f, 4.0f, 0.0f));
}

// 0x8059D05C
void SkillEffectManager::fn_8059D05C(const CharaTask* chara, int keep) {
    atn::EffectManager::instance_->GroupClear(chara, 18, !keep);
}

// 0x8059D070
void SkillEffectManager::fn_8059D070(CharaTask* chara) {
    fn_8059CCB0(chara, 19, &mUnk28E8, atn::Vector3(0.0f, 4.0f, 0.0f));
}

// 0x8059D0B0
void SkillEffectManager::fn_8059D0B0(const CharaTask* chara, int keep) {
    atn::EffectManager::instance_->GroupClear(chara, 19, !keep);
}

// 0x8059D0C4
void SkillEffectManager::fn_8059D0C4(CharaTask* chara) {
    atn::eff::nbEffGroup(chara, 20);
    atn::EffectManager::instance_->PlayEfp(mUnk28F4, &chara->mModel, atn::Vector3(0.0f, 0.0f, 0.0f),
                                           atn::Vector3(0.0f, 0.0f, 0.0f), chara->mUnk1258);
}

// 0x8059D16C
void SkillEffectManager::fn_8059D16C(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 20, 1);
}

// 0x8059D17C
void SkillEffectManager::fn_8059D17C() {
    for (unsigned int i = 0; i < 32; i++) {
        SkillEffect* effect = SkillEffectManager::instance_->GetEffect(i);
        if (effect != 0 && effect->IsActive() && (effect->mOwner->mType == 3 || effect->mOwner->mType == 0) &&
            fn_8021A984(!effect->fn_8059A268() ? static_cast<const db::SkillBase*>(effect->mSkill)
                                               : static_cast<const db::SkillBase*>(&effect->mUnk080))) {
            effect->fn_8059A0B8(&mUnk28A0);
        }
    }
}

// 0x8059D26C
void SkillEffectManager::fn_8059D26C(int a) {
    for (unsigned int i = 0; i < 32; i++) {
        SkillEffect* effect = SkillEffectManager::instance_->GetEffect(i);
        if (effect != 0 && effect->IsActive()) {
            effect->fn_8059A200(a);
        }
    }
}

// 0x8059D310
int SkillEffectManager::fn_8059D310(const CharaTask* chara) const {
    int count = 0;
    for (int i = 0; i < 32; i++) {
        if (mEffects[i].mOwner != 0 && mEffects[i].mOwner->fn_8016F3D0(chara, 1)) {
            const db::SkillBase* skill = mEffects[i].mSkill;
            if (skill != 0) {
                if (mEffects[i].fn_8059A268()) {
                    skill = mEffects[i].GetUnk080();
                }
                if (fn_8021A984(skill)) {
                    count++;
                }
            }
        }
    }
    return count;
}

// 0x8059D3B4
void SkillEffectManager::fn_8059D3B4(CharaTask* chara) {
    if (chara == 0) {
        return;
    }
    for (int i = 0; i < 32; i++) {
        SkillEffect* effect = &mEffects[i];
        if (!effect->IsActive()) {
            continue;
        }
        if (effect->mOwner == 0 || effect->mOwner->fn_8016F3D0(chara, 1)) {
            continue;
        }
        if (effect->fn_8059A268()) {
            continue;
        }
        const db::Skill* skill = effect->mSkill;
        if (fn_8021A960(skill) && (skill->mCondition.mUnk00 & 1u) != 1u &&
            (skill->mCondition.mUnk00 & 0x400000u) != 0x400000u &&
            (skill->mCondition.mUnk00 & 0x40u) != 0x40u) {
            atn::Vector3 pos = chara->mPosition;
            atn::Vector3 rot = chara->mRotation;
            if (fn_8059A29C(pos, rot, 0)) {
                effect->mPosition = pos;
                effect->mRotation = rot;
                effect->SetRadius(&effect->mUnk080);
                effect->mUnk13C = 1;
                effect->mUnk60 = 0;
                effect->mOwner = chara;
                float scale = effect->fn_80599FB8(0);
                atn::Sphere sphere(effect->mPosition, 10.0f);
                atn::Color color = MapManager::instance_->fn_80491DF8(sphere);
                atn::EffectManager::instance_->GroupClear(effect, effect->mSkill->mId, 1);
                atn::eff::nbEffGroup(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk2900, effect->mPosition, effect->mRotation, scale);
                atn::eff::nbEffGroup(effect, effect->mSkill->mId);
                if (fn_8021A960(skill)) {
                    atn::EffectManager::instance_->PlayEfp(mUnk2918, effect->mPosition, effect->mRotation, scale, color);
                } else {
                    atn::EffectManager::instance_->PlayEfp(mUnk290C, effect->mPosition, effect->mRotation, scale, color);
                }
            }
        } else if (fn_8021A960(skill) || fn_8021A984(skill)) {
            effect->mUnk13C = 1;
            effect->mUnk60 = 0;
            effect->mOwner = chara;
            float scale = effect->fn_80599FB8(0);
            atn::Sphere sphere(effect->mPosition, 10.0f);
            atn::Color color = MapManager::instance_->fn_80491DF8(sphere);
            atn::EffectManager::instance_->GroupClear(effect, effect->mSkill->mId, 1);
            atn::eff::nbEffGroup(0, 0);
            atn::EffectManager::instance_->PlayEfp(mUnk2900, effect->mPosition, effect->mRotation, scale);
            atn::eff::nbEffGroup(effect, effect->mSkill->mId);
            if (fn_8021A960(skill)) {
                atn::EffectManager::instance_->PlayEfp(mUnk2918, effect->mPosition, effect->mRotation, scale, color);
            } else {
                atn::EffectManager::instance_->PlayEfp(mUnk290C, effect->mPosition, effect->mRotation, scale, color);
            }
        }
    }
}
