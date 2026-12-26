#include "SkillEffect.h"

#include "BattleTask.h"
#include "CharaTask.h"
#include "GameTask.h"
#include "MapManager.h"
#include "MapTask.h"
#include "SkillEffectManager.h"
#include "atn/ColliBase.h"
#include "atn/EffectManager.h"
#include "atn/EfpFile.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/Sphere.h"

#include <math.h>
#include <string.h>

extern "C" const atn::EfpFile* fn_800EFC64(int id);  // effect of the table 0x8087F030 or 0
extern "C" const char* fn_800EFE3C(int id);
extern "C" const char* fn_800EFEA0(int id);

// 0x80598878
SkillEffect::SkillEffect()
    : mState(3),
      mSkill(0),
      mOwner(0),
      mPosition(0.0f, 0.0f, 0.0f),
      mRotation(0.0f, 0.0f, 0.0f),
      mScale(1.0f),
      mUnk60(0),
      mUnk7C(0),
      mUnk13C(0) {}

// 0x80598904
SkillEffect::~SkillEffect() {}

// 0x805989A8
void SkillEffect::fn_805989A8(const db::SkillBase* skill, CharaTask* owner, CharaTask* target,
                              const atn::Vector3& position, const atn::Vector3& rotation, float scale,
                              boost::function<void(SkillEffect*)> callback) {
    if (skill == 0) {
        return;
    }
    mState = 0;
    mSkill = static_cast<const db::Skill*>(skill);
    mOwner = owner;
    if (owner != 0) {
        owner->fn_8017639C(this);
    }
    mTarget = target;
    mRadius = mSkill->mEffect.mUnk44;
    mScale = scale;
    mUnk60 = 0;
    mUnk68 = callback;
    mUnk7C = 0;
    mUnk13C = 0;

    if (mSkill->mUnk02 == 0) {
        mPosition = mTarget->mPosition;
        mRotation = mTarget->mRotation;
    } else if (mSkill->mUnk02 == 4) {
        mPosition = mOwner->mPosition;
        mRotation = mOwner->mRotation;
    } else if (mSkill->mUnk02 == 3) {
        mPosition = position;
        mRotation = rotation;
    } else {
        mPosition = position;
        mRotation = rotation;
    }

    atn::SetIdentity(mMatrix);
    mMatrix *= atn::EulerMatrix(mRotation);
    mMatrix.m[0][3] = mPosition.x;
    mMatrix.m[1][3] = mPosition.y;
    mMatrix.m[2][3] = mPosition.z;

    mUnk080 = *skill;
    if (fn_8021A960(mSkill) || fn_8021A984(mSkill)) {
        mUnk080.mEffect.mUnk48 = mSkill->mEffect.mUnk48;
        for (int i = 0; i < 2; i++) {
            int v0 = mUnk080.mUnk98[i * 2];
            if (v0 > 0) {
                mUnk080.mUnk98[i * 2] = -(v0 >= 5 ? 5 : v0);
            } else {
                mUnk080.mUnk98[i * 2] = -(v0 <= -5 ? -5 : v0);
            }
            int v1 = mUnk080.mUnk98[i * 2 + 1];
            if (v1 > 0) {
                mUnk080.mUnk98[i * 2 + 1] = -(v1 >= 5 ? 5 : v1);
            } else {
                mUnk080.mUnk98[i * 2 + 1] = -(v1 <= -5 ? -5 : v1);
            }
        }
        if (mUnk080.mType == 5) {
            mUnk080.mType = 4;
            const db::Skill* s = db::GetSkill(1684);
            if (s != 0) {
                mUnk080.mId = s->mId;
                mUnk080.mName = s->mName;
                mUnk080.mHelp = s->mHelp;
                mUnk080.mEffect.mUnk50 = s->mEffect.mUnk50;
                mUnk080.mEffect.mUnk58 = s->mEffect.mUnk58;
                mUnk080.mEffect.mUnk5C = s->mEffect.mUnk5C;
                mUnk080.mUnk02 = s->mUnk02;
                mUnk080.mCondition.mUnk00 = s->mCondition.mUnk00;
                mUnk080.mCondition.mUnk04 = s->mCondition.mUnk04;
                mUnk080.mUnkAC = s->mUnkAC & ~0x20;
                memcpy(mUnk080.mUnk74, s->mUnk74, sizeof(mUnk080.mUnk74));
            }
        } else if (mUnk080.mType == 4) {
            mUnk080.mType = 5;
            const db::Skill* s1 = db::GetSkill(2028);
            const db::Skill* s2 = db::GetSkill(20216);
            if (s1 != 0 && s2 != 0) {
                mUnk080.mId = s2->mId;
                mUnk080.mName = s2->mName;
                mUnk080.mHelp = s2->mHelp;
                mUnk080.mEffect.mUnk50 = s1->mEffect.mUnk50;
                mUnk080.mEffect.mUnk58 = s1->mEffect.mUnk58;
                mUnk080.mEffect.mUnk5C = s1->mEffect.mUnk5C;
                mUnk080.mUnk02 = s1->mUnk02;
                mUnk080.mCondition.mUnk00 = s1->mCondition.mUnk00;
                mUnk080.mCondition.mUnk04 = s1->mCondition.mUnk04;
                mUnk080.mUnkAC = s1->mUnkAC;
                memcpy(mUnk080.mUnk74, s1->mUnk74, sizeof(mUnk080.mUnk74));
                if ((skill->mUnkAC & 0x20) == 0x20) {
                    mUnk080.mEffect.mUnk44 = s1->mEffect.mUnk44;
                    mUnk080.mEffect.mUnk48 = s1->mEffect.mUnk48;
                }
            }
        }
    }
    if ((skill->mUnkAC & 0x800000) == 0x800000) {
        SkillEffectManager::instance_->fn_8059D3B4(mOwner);
    }
}

// 0x805991E4
void SkillEffect::fn_805991E4() {
    if (mUnk68) {
        mUnk68(this);
    }
    atn::EffectManager::instance_->GroupClear(this, mSkill->mId, 1);
    mSound.Stop(30, 0);
    fn_8059A200(0);
    mState = 3;
    if (mOwner != 0) {
        mOwner->fn_801763E0(this);
        if (mSkill->mId == 6004) {
            mOwner->fn_80178864(mSkill, mOwner);
        }
    }
    mOwner = 0;
    mTarget = 0;
    mSkill = 0;
    mUnk60 = 0;
    mUnk68.clear();
}

// 0x80599458
void SkillEffect::fn_80599458(int a) {
    if (mState == 0) {
        mState = 1;
        const atn::EfpFile* effect = fn_800EFC64(mSkill->mUnkB0);
        float scale = fn_80599FB8(1);
        switch (mSkill->mUnk02) {
            case 0:
            case 1:
            case 2:
            case 6:
            case 8:
            case 9:
                if (effect != 0) {
                    atn::Sphere sphere(mTarget->mPosition, 10.0f);
                    atn::Color color = MapManager::instance_->fn_80491D50(sphere);
                    atn::eff::nbEffGroup(this, mSkill->mId);
                    atn::EffectManager::instance_->PlayEfp(*effect, &mTarget->mModel, lbl_807C7030, lbl_807C7030,
                                                           scale, color);
                }
                break;
            case 4:
                if (effect != 0) {
                    atn::Sphere sphere(mTarget->mPosition, 10.0f);
                    atn::Color color = MapManager::instance_->fn_80491D50(sphere);
                    atn::eff::nbEffGroup(this, mSkill->mId);
                    atn::EffectManager::instance_->PlayEfp(*effect, &mTarget->mModel, lbl_807C7030, lbl_807C7030,
                                                           scale, color);
                }
                break;
            case 3:
            case 5: {
                bool fail = !fn_8059A29C(mPosition, mRotation, mSkill->mUnk02 == 5);
                if (fail) {
                    fn_805991E4();
                    return;
                }
                if (effect != 0) {
                    atn::Sphere sphere(mPosition, 10.0f);
                    atn::Color color = MapManager::instance_->fn_80491DF8(sphere);
                    atn::eff::nbEffGroup(this, mSkill->mId);
                    atn::EffectManager::instance_->PlayEfp(*effect, mPosition, mRotation, scale, color);
                }
                break;
            }
            case 7:
                break;
        }
        const char* se1 = fn_800EFE3C(mSkill->mUnkB0);
        const char* se2 = fn_800EFEA0(mSkill->mUnkB0);
        atn::SE::Play(se1, mPosition, 1.0f, 0, -1);
        mSound = atn::SE::Play(se2, mPosition, 1.0f, 0, -1);
    } else if (mState == 1) {
        if (a == 0) {
            int duration = mSkill->mEffect.mUnk48;
            if (mUnk13C != 0) {
                duration = mUnk080.mEffect.mUnk48;
            }
            if (duration >= 0) {
                if (mUnk60 >= duration) {
                    mState = 2;
                } else {
                    mUnk60++;
                }
            }
            if (mSkill->mId == 6004 || mSkill->mId == 6047) {
                if (mOwner != 0 && mOwner->IsFreezeTask()) {
                    mState = 2;
                }
                if (mTarget != 0 && mTarget->IsFreezeTask()) {
                    mState = 2;
                }
            } else {
                if (mOwner != 0 && !mOwner->IsUnkD()) {
                    mState = 2;
                }
                if (mTarget != 0 && !mTarget->IsUnkD()) {
                    mState = 2;
                }
            }
            if (mSkill->mUnk02 == 5 || mSkill->mUnk02 == 3) {
                if (lbl_8087EE98->fn_8004ECC0(0, mPosition + atn::Vector3(0.0f, 10.0f, 0.0f),
                                              mPosition + atn::Vector3(0.0f, -12.0f, 0.0f), 0x80000000, 0, 0) == 0) {
                    mState = 2;
                }
            }
            if (mTarget != 0 && mSkill->mUnk02 == 0) {
                mPosition = mTarget->mPosition;
                mRotation = mTarget->mRotation;
                mSound.SetPosition(mPosition);
            }
            if (mOwner != 0 && mSkill->mUnk02 == 4) {
                mPosition = mOwner->mPosition;
                mRotation = mOwner->mRotation;
                mSound.SetPosition(mPosition);
            }
        }
    } else if (mState == 2) {
        fn_805991E4();
        return;
    }

    atn::SetIdentity(mMatrix);
    mMatrix *= atn::EulerMatrix(mRotation);
    mMatrix.m[0][3] = mPosition.x;
    mMatrix.m[1][3] = mPosition.y;
    mMatrix.m[2][3] = mPosition.z;
}

// 0x80599C70
void SkillEffect::fn_80599C70() {
    if (!IsActive()) {
        return;
    }
}

// 0x80599C94
bool SkillEffect::fn_80599C94(const CharaTask* chara) const {
    const db::SkillBase* skill = GetSkill();
    if (skill->mEffect.mUnk50 == 0) {
        if (chara != mOwner) {
            return false;
        }
    } else if (skill->mEffect.mUnk50 >= 1 && skill->mEffect.mUnk50 <= 2) {
        if (!chara->fn_8016F3D0(mOwner, 0)) {
            return false;
        }
    } else if (skill->mEffect.mUnk50 >= 3 && skill->mEffect.mUnk50 <= 4) {
        if (chara->fn_8016F3D0(mOwner, 1)) {
            return false;
        }
    }
    return true;
}

// 0x80599D64
bool SkillEffect::fn_80599D64(const CharaTask* chara, int checkSide) const {
    if (mState != 1) {
        return false;
    }
    if (checkSide != 0 && !fn_80599C94(chara)) {
        return false;
    }
    const db::SkillBase* skill = GetSkill();
    if ((skill->mUnkAC & 0x100000) == 0x100000) {
        const CharaStatus& status = mOwner->mStatus;
        if (status.fn_8013A16C(0x20) || status.fn_8013A16C(0x10) || status.fn_8013A16C(0x40) || status.fn_8013A16C(0x80) ||
            status.fn_8013A16C(0x100) || status.fn_8013A16C(0x4000) || status.fn_8013A16C(0x10000)) {
            return false;
        }
    }
    if (skill->mUnk02 == 3 || skill->mUnk02 == 4 || skill->mUnk02 == 5 || skill->mUnk02 == 0) {
        atn::Vector3 diff = chara->mPosition - mPosition;
        float radius = GetRadius();
        if (diff.GetSquareLength() <= radius * radius) {
            return true;
        }
    }
    return false;
}

// 0x80599FB8
float SkillEffect::fn_80599FB8(int a) const {
    float scale = 1.0f;
    if (a == 0 || (15.0f <= mRadius && mRadius <= 150.0f)) {
        scale = mRadius / 15.0f;
    }
    scale *= mScale;
    return scale;
}

// 0x8059A000
void SkillEffect::fn_8059A000(const atn::Vector3& position) {
    if (mSkill == 0) {
        return;
    }
    const atn::EfpFile* effect = fn_800EFC64(mSkill->mUnkB0);
    if (effect != 0) {
        atn::eff::nbEffGroup(this, mSkill->mId);
        atn::EffectManager::instance_->PlayEfp(*effect, position, lbl_807C7030, 1.0f);
    }
}

// 0x8059A0B8
void SkillEffect::fn_8059A0B8(const atn::EffFile* eff) {
    if (mUnk7C != 0) {
        return;
    }
    atn::EffectManager::instance_->mUnkD0 = 1;
    atn::EffectManager::instance_->SetUnkB8(5);
    if (atn::EffectManager::instance_->GroupCheck(&mMatrix, 1) == 0) {
        atn::Vector3 offset(0.0f, 5.0f, 0.0f);
        atn::Sphere sphere;
        sphere.mCenter = atn::GetTranslation(mMatrix);
        sphere.mRadius = 2.0f;
        atn::Color color = MapManager::instance_->fn_80491DF8(sphere);
        atn::eff::nbEffGroup(&mMatrix, 1);
        atn::EffectManager::instance_->PlayEx(eff, -1, 5, &mMatrix, &offset, 0, (1.0f + mRadius) / 15.0f * mScale,
                                              &color, 0, -1, 1);
    }
    atn::EffectManager::instance_->SetUnkB8(0);
    atn::EffectManager::instance_->mUnkD0 = 0;
    mUnk7C = 1;
}

// 0x8059A200
void SkillEffect::fn_8059A200(int a) {
    if (mUnk7C != 0) {
        atn::EffectManager::instance_->mUnkD0 = 1;
        atn::EffectManager::instance_->GroupClear(&mMatrix, 1, a == 0);
        atn::EffectManager::instance_->mUnkD0 = 0;
        mUnk7C = 0;
    }
}

// 0x8059A268
bool SkillEffect::fn_8059A268() const {
    if (mOwner != 0 && mSkill != 0 && mUnk13C != 0) {
        return true;
    }
    return false;
}

// 0x8059A29C
bool fn_8059A29C(atn::Vector3& position, atn::Vector3& rotation, int flag) {
    int fail = 0;
    atn::Vector3 dir = atn::Vector3(0.0f, 0.0f, 1.0f) * atn::EulerMatrix(rotation);

    atn::Vector3 origPos = position;
    atn::Vector3 start = position;
    start += dir * 0.001f;
    start.y += 3.0f;

    atn::Vector3 end = position;
    end += dir * 0.001f;
    end.y -= 350.0f;

    unsigned int mask = 0x80080000;
    atn::ColliEntry entry;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, mask, 0, 0) != 0) {
        if (flag != 0 && entry.mUnk28.fn_801A03E8(atn::Vector3(0.0f, 1.0f, 0.0f)) < 0.8660254f) {
            fail = 1;
        } else {
            if (flag == 0) {
                float minCos = (float)cos(atn::math::DegreeToRadian(50.0f));
                if (entry.mUnk28.fn_801A03E8(atn::Vector3(0.0f, 1.0f, 0.0f)) < minCos) {
                    entry.mUnk28 = atn::Vector3(0.0f, 1.0f, 0.0f);
                    entry.mPosition.y += 2.0f;
                }
            }
            int isAttr20 = entry.IsAttribute(20);
            position = entry.mPosition;
            rotation = atn::fn_80011034(entry.mUnk28);
            rotation.x += (float)(M_PI / 2);

            float flatCos = (float)cos(atn::math::DegreeToRadian(5.0f));
            if (entry.mUnk28.fn_801A03E8(atn::Vector3(0.0f, 1.0f, 0.0f)) >= flatCos) {
                atn::Vector3 p3;
                atn::Vector3 p4;
                atn::Vector3 offset(0.0f, 0.0f, 15.0f);
                float minY = 10000000000000000.0f;
                for (int i = 0; i < 4; i++) {
                    atn::Vector3 p1 = position + atn::Vector3(0.0f, 1.0f, 0.0f);
                    atn::Vector3 p2 = position + offset + atn::Vector3(0.0f, 1.0f, 0.0f);
                    if (lbl_8087EE98->fn_8004ED34(&entry, p1, p2, mask, 0, 0) != 0) {
                        p2 = entry.mPosition;
                        p2 += entry.mUnk28 * 2.0f;
                    }
                    p3 = p2;
                    p4 = p2 + atn::Vector3(0.0f, -25.0f, 0.0f);
                    if (lbl_8087EE98->fn_8004ED34(&entry, p3, p4, mask, 0, 0) != 0) {
                        float stepCos = (float)cos(atn::math::DegreeToRadian(5.0f));
                        if (entry.mUnk28.fn_801A03E8(atn::Vector3(0.0f, 1.0f, 0.0f)) >= stepCos) {
                            if (entry.mPosition.y < minY) {
                                minY = entry.mPosition.y;
                                if (entry.mPosition.y < position.y) {
                                    isAttr20 = entry.IsAttribute(20);
                                }
                            }
                        }
                    }
                    offset.fn_80011410(atn::RotMatrixY((float)(M_PI / 2)));
                }
                if (minY < position.y) {
                    position.y = minY;
                }
            } else {
                position.y += 2.0f;
            }
            if (isAttr20) {
                MapTask* map = GameTask::instance_ != 0 ? GameTask::instance_->GetCurrentMap() : 0;
                if (map != 0 && map->mType == 2 &&
                    ((map->mId == 5 && map->mSubId == 3) || (map->mId == 14 && map->mSubId == 3) ||
                     (map->mId == 24 && map->mSubId == 3) || (map->mId == 35 && map->mSubId == 3))) {
                    position.y += 2.0f;
                }
            }
        }
    } else {
        fail = 1;
    }
    return fail == 0;
}
