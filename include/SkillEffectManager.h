#pragma once
#ifndef SKILLEFFECTMANAGER_H
#define SKILLEFFECTMANAGER_H

#include "SkillEffect.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/Task.h"

// Owner of the running skill effects and of the effect files that they share. sizeof 0x2930 (allocation in
// 0x8059AB9C), constructor 0x8059AC0C, primary vtable 0x80796B28.
class SkillEffectManager : public atn::Task {
public:
    static SkillEffectManager* SetTask(atn::Task* parent);  // 0x8059AB9C, creates the instance when needed

    explicit SkillEffectManager(atn::Task* parent);
    virtual ~SkillEffectManager();  // slot 0, 0x8059AD10
    virtual bool Query();           // slot 1, 0x8059AF70
    virtual void LoopExecute();     // slot 2, 0x8059B32C
    virtual void Draw();            // slot 3, 0x8059B5FC

    // The names of the next three are descriptive.
    void LoadRequest();  // 0x8059AFDC
    void Release();      // 0x8059B0F4
    int IsLoading();     // 0x8059B1B8

    SkillEffect* Play(const db::SkillBase* skill, CharaTask* owner, CharaTask* target,
                      const atn::Vector3& position, const atn::Vector3& rotation, float scale,
                      const boost::function<void(SkillEffect*)>& callback);  // 0x8059B670, name descriptive
    // Without a callback. The place of the empty callback on the stack at 0x802F2864 and 0x802F8330 shows an inline
    // function. The name is descriptive.
    SkillEffect* Play(const db::SkillBase* skill, CharaTask* owner, CharaTask* target, const atn::Vector3& position,
                      const atn::Vector3& rotation, float scale) {
        return Play(skill, owner, target, position, rotation, scale, 0);
    }
    void fn_8059B8AC(const db::SkillBase* skill, CharaTask* owner, const atn::Vector3& position,
                     const atn::Vector3& rotation);

    // Each stops one group of the effects of a character: the bits 1 to 0x800 of CharaTask::mSkillEffectFlags. With keep the
    // particles that are there stay.
    void fn_8059C8DC(const CharaTask* chara);                  // group 10
    void fn_8059C990(const CharaTask* chara);                  // group 11
    void fn_8059CA78(const CharaTask* chara);                  // group 12
    void fn_8059CB30(const CharaTask* chara);                  // group 13
    void fn_8059CBE8(const CharaTask* chara);                  // group 14
    void fn_8059CCA0(const CharaTask* chara);                  // group 15
    void fn_8059CFB4(const CharaTask* chara, int keep);        // group 16
    void fn_8059D008(const CharaTask* chara, int keep);        // group 17
    void fn_8059D05C(const CharaTask* chara, int keep);        // group 18
    void fn_8059D0B0(const CharaTask* chara, int keep);        // group 19
    void fn_8059D16C(const CharaTask* chara);                  // group 20

    void fn_8059C088(CharaTask* chara);  // 0x8059C088: buffers the skills of the effects that apply to the character

    // Each starts one of these groups.
    void fn_8059C804(CharaTask* chara);  // group 10
    void fn_8059C8EC(CharaTask* chara);  // group 11
    void fn_8059C9A0(CharaTask* chara);  // group 12
    void fn_8059CA88(CharaTask* chara);  // group 13
    void fn_8059CB40(CharaTask* chara);  // group 14
    void fn_8059CBF8(CharaTask* chara);  // group 15
    void Stop(const CharaTask* chara, const db::Skill* skill);  // 0x8059C2AC, name descriptive: ends the effect of a skill
    void fn_8059C330(int clearCallback);
    bool fn_8059C6E0(const db::Skill* skill, const CharaTask* owner);
    void fn_8059CCB0(CharaTask* chara, int group, const atn::EffFile* eff, const atn::Vector3& offset);
    int fn_8059D310(const CharaTask* chara) const;  // number of effects of the skill type 5 on its side
    void fn_8059CF74(CharaTask* chara);  // group 16
    void fn_8059CFC8(CharaTask* chara);  // group 17
    void fn_8059D01C(CharaTask* chara);  // group 18
    void fn_8059D070(CharaTask* chara);  // group 19
    void fn_8059D0C4(CharaTask* chara);  // group 20
    int CountType4(const CharaTask* player);  // the same for the skill type 4, inlined
    void fn_8059D17C();
    void fn_8059D26C(int a);
    void fn_8059D3B4(CharaTask* chara);

    // 0x8059C5E0: the first active effect of this owner and this skill whose Skill::mFlags has all these flags; 0 is any.
    SkillEffect* fn_8059C5E0(const CharaTask* owner, int skillId, int flags);

    // Inlined in Em205Ogre; the name is descriptive.
    SkillEffect* GetEffect(unsigned int index) {
        if (index >= 32) {
            return 0;
        }
        return &mEffects[index];
    }

    // Inlined in 0x8059B670, the name is descriptive.
    SkillEffect* FindFree() {
        SkillEffect* effect = mEffects;
        for (int i = 0; i < 32; effect++, i++) {
            if (!effect->IsActive()) {
                return &mEffects[i];
            }
        }
        return 0;
    }

    void SetUnk2928(int a) { mUnk2928 = a; }  // inlined in 0x8036D2D0
    static SkillEffectManager* GetInstance() { return instance_; }  // 0x80356FFC
    static SkillEffectManager* instance_;  // 0x8087F9E8

private:
    SkillEffect mEffects[32];  // +0x0048
    int mLoaded;               // +0x2848: 1 from LoadRequest to Release
    // The first two groups are named by the pointers from 0x808881C0 on.
    atn::EfpFile mUnk284C;     // +0x284C
    atn::EfpFile mUnk2858;     // +0x2858
    atn::EfpFile mUnk2864;     // +0x2864
    atn::EfpFile mUnk2870;     // +0x2870
    atn::EfpFile mUnk287C;     // +0x287C
    atn::EfpFile mUnk2888;     // +0x2888
    atn::EfpFile mUnk2894;     // +0x2894
    atn::EffFile mUnk28A0;     // +0x28A0
    atn::EfpFile mUnk28AC;     // +0x28AC
    atn::EfpFile mUnk28B8;     // +0x28B8: never requested by LoadRequest
    atn::EffFile mUnk28C4;     // +0x28C4: ef_we017_01.eff
    atn::EffFile mUnk28D0;     // +0x28D0: ef_we029_01.eff
    atn::EffFile mUnk28DC;     // +0x28DC: ef_we027_01.eff
    atn::EffFile mUnk28E8;     // +0x28E8: ef_we028_01.eff
    atn::EfpFile mUnk28F4;     // +0x28F4
    atn::EfpFile mUnk2900;     // +0x2900
    atn::EfpFile mUnk290C;     // +0x290C
    atn::EfpFile mUnk2918;     // +0x2918
    int mUnk2924;              // +0x2924
    int mUnk2928;              // +0x2928
};

#endif  // SKILLEFFECTMANAGER_H
