#include "CharaAIData.h"

#include <stdlib.h>
#include <string.h>

#include "AIManager.h"
#include "BattleCharaTask.h"
#include "CharaTask.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"

// Finds what a line from from to to hits first; hit may be null.

// 0x8011BD14
CharaAIData::CharaAIData()
    : mUnk00(0),
      mUnk04(0),
      mUnk08(0),
      mUnkB4(0),
      mUnkB8(0),
      mUnkBC(0),
      mUnkC0(0),
      mTarget(0),
      mPrevTarget(0),
      mUnkCC(0),
      mUnkD0(0),
      mUnkD4(0),
      mUnkD8(0),
      mUnkDC(0),
      mUnkE0_8000(0),
      mUnkE0_4000(0),
      mUnkE0_2000(0),
      mUnkE0_1000(0),
      mUnkE0_0800(0),
      mUnkE0_0400(0),
      mUnkE2(0),
      mUnkE4(0),
      mUnkE6(0),
      mUnkE8(0),
      mUnkEC(0),
      mUnkF8(0.0f, 0.0f, 0.0f),
      mUnk108(0.0f),
      mUnk10C(0),
      mUnk110(0),
      mUnk114(0),
      mUnk118(0),
      mUnk2B0(0),
      mUnk2B4(0),
      mUnk2B8(0) {
    fn_8011BE54();
    memset(mUnkF0, 0, sizeof(mUnkF0));
    mPointMove.fn_8012539C();
}

// 0x8011BE54
void CharaAIData::fn_8011BE54() {
    mUnkD8 &= ~6;
    memset(mUnk140, 0, sizeof(mUnk140));
    memset(mUnk1A0, 0, sizeof(mUnk1A0));
    memset(mUnk1B0, 0, sizeof(mUnk1B0));
}

// 0x8011BEB8
void CharaAIData::fn_8011BEB8(int a) {
    mUnk00 = 0;
    if (a != 0) {
        mUnkD0 = 0;
    }
    mUnkBC = 0;
    fn_8011C044(0);
    mPointMove.fn_8012539C();
    mUnkD8 |= 4;
}

// 0x8011BF3C
atn::Vector3 CharaAIData::fn_8011BF3C(int a) const {
    if (mUnkD0 != 0) {
        return mUnkD0->Slot19();
    }
    if (mTarget != 0) {
        return mTarget->GetTargetPosition(a);
    }
    return lbl_807C7030;
}

// 0x8011BF94
void CharaAIData::fn_8011BF94() {
    fn_8011BEB8(1);
    mUnkB4 = 0;
    mUnkD8 &= ~1;
    mUnkB8 = 0;
    mUnk118 = 0;
    mUnk2B0 = 0;
    mTarget = 0;
    mPrevTarget = 0;
    mUnkD0 = 0;
    mUnkCC = 0;
    mUnkD4 = 0;
    mUnkDC = 0;
    mUnkC0 = 0;
}

// 0x8011C044
void CharaAIData::fn_8011C044(int action) {
    mUnkE4 = mUnkE2;
    mUnkE2 = action;
    mUnkE6 = 0;
    mUnkE0_4000 = 0;
    mUnkE8 = 0;
    mUnkEC = 0;
    mPointMove.fn_8012539C();
}

// Is the character at its hide point?
static inline bool HasUnkC48(const CharaTask* chara) { return chara->mUnk12A4_80 && chara->mUnkC48 != 0; }

// 0x8011C074
void CharaAIData::fn_8011C074(CharaTask* chara, int action) {
    fn_8011C044(action);
    if (mUnkE2 == 4 || (mUnkE2 == 0 && !lbl_8087EE68->fn_80018BAC(chara))) {
        chara->mUnk12A7_20 = 1;
        chara->mUnkFC0 = mTarget;
    } else {
        chara->mUnkFC0 = 0;
        chara->mUnk12A7_20 = 0;
    }
    if (chara->mUnk12A4_80) {
        if (mUnkE2 != 0 && mUnkE2 != 6 && mUnkE2 != 7) {
            int side = chara->fn_80153B44();
            if ((side == 1 || side == 2) && chara->fn_8014FCC4() && rand() % 100 < 50) {
                chara->fn_80155790(chara->fn_80153B44() == 1 ? -chara->mUnkC14 : chara->mUnkC14);
            }
            chara->fn_801539E0();
        }
        if (!HasUnkC48(chara) && mUnkE2 == 6) {
            chara->fn_80153FA0();
        } else if (HasUnkC48(chara) && mUnkE4 == 6 && mUnkE2 != 6) {
            chara->fn_80154344();
        }
    } else if (!chara->mUnk12A7_40 && mUnkE2 == 6) {
        chara->fn_80155DAC(1);
    } else if (chara->mUnk12A7_40 && mUnkE4 == 6 && mUnkE2 != 6 && mUnkE2 != 0) {
        chara->fn_80155DAC(0);
    }
}

// 0x8011C2D4
void CharaAIData::fn_8011C2D4(CharaTask* chara, int time) {
    fn_8011C074(chara, 0);
    mUnkBC = time;
}

// 0x8011C314
void CharaAIData::fn_8011C314(CharaTask* chara, int no) {
    fn_8011C074(chara, 1);
    mPointMove.fn_80128508(no, chara->mPosition, 0);
    mPointMove.fn_801255C8();
}

// 0x8011C378
void CharaAIData::fn_8011C378(CharaTask* chara, int no) {
    fn_8011C074(chara, 2);
    if ((mUnkD8 & 4) == 4) {
        mUnkD8 &= ~4;
    }
    mPointMove.fn_801286F0(no, chara->mPosition, 0);
    mPointMove.fn_801255C8();
}

// 0x8011C3F4
void CharaAIData::fn_8011C3F4(CharaTask* chara, CharaTask* target, float distance) {
    fn_8011C074(chara, 3);
    mUnk108 = distance;
    mPointMove.fn_80128930(target, chara->mPosition, 0);
    mPointMove.mUnk28 = distance;
    mPointMove.fn_801255C8();
}

// 0x8011C46C
void CharaAIData::fn_8011C46C(CharaTask* chara, int time) {
    fn_8011C074(chara, 4);
    mUnkBC = time;
}

// 0x8011C4AC
void CharaAIData::fn_8011C4AC(CharaTask* chara) {
    if (chara->mType == 3 && !chara->fn_8016E484() && chara->mStatus.mUnk228 >= 1.0f &&
        chara->mStatus.mUnk2CC[3].mUnk00[0] > 0) {
        if (mTarget != 0 && mTarget->fn_8016F4D8(chara)) {
            mTarget->fn_8016F5EC(chara);
        }
        fn_8011C650(chara, 3, mTarget);
        return;
    }
    fn_8011C074(chara, 5);
    if (mTarget == 0) {
        return;
    }
    atn::Vector3 from = chara->mColliCapsule.GetEnd();
    atn::Vector3 to = mTarget->mColliCapsule.GetEnd();
    if (lbl_8087EE98->fn_8004ECC0(0, from, to, 0x80000000, 0, 0)) {
        mUnkE6 = 0;
        mPointMove.fn_80128930(mTarget, chara->mPosition, 0);
        mPointMove.fn_801255C8();
    } else {
        mUnkE6 = 1;
    }
}

// 0x8011C610
void CharaAIData::fn_8011C610(CharaTask* chara, int a) {
    fn_8011C074(chara, 6);
    mUnkEC = a;
}

// 0x8011C650
void CharaAIData::fn_8011C650(CharaTask* chara, unsigned int no, CharaTask* target) {
    fn_8011C074(chara, 7);
    mUnk10C = target;
    if (no < chara->mStatus.mUnk2CC.size()) {
        mUnkDC = &chara->mStatus.mUnk2CC[no];
    }
}

// 0x8011C6C4
void CharaAIData::fn_8011C6C4(CharaTask* chara, int pointId, float distance) {
    fn_8011C074(chara, 8);
    mUnk104 = pointId;
    mUnk108 = distance;
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    const gs::WarpPoint* point = scene != 0 ? scene->FindPoint(pointId) : 0;
    if (point != 0) {
        mUnkF8 = point->mPosition;
    } else {
        mUnkF8 = chara->mPosition;
    }
}

// 0x8011C7C0
void CharaAIData::fn_8011C7C0(CharaTask* chara, CharaTask* target, float distance) {
    fn_8011C074(chara, 9);
    mUnkCC = target;
    mUnk108 = distance;
    if (target != 0) {
        mUnkF8 = target->mPosition;
    } else {
        mUnkF8 = chara->mPosition;
    }
}

// 0x8011C850
void CharaAIData::fn_8011C850(CharaTask* chara) {
    fn_8011C074(chara, 15);
    atn::Vector3 position;
    float radius;
    if (lbl_8087EE68->fn_80018240(chara, &position, &radius)) {
        mUnkF8 = position;
        mUnk108 = 0.75f * radius;
    } else {
        mUnkE6 = -1;
        mUnkE0_4000 = 1;
    }
}

// 0x8011C8E4
void CharaAIData::fn_8011C8E4(CharaTask* chara) { fn_8011C074(chara, 10); }

// 0x8011C8EC
void CharaAIData::fn_8011C8EC(CharaTask* chara, int a) {
    fn_8011C074(chara, 11);
    mUnk104 = a;
}

// 0x8011C92C
void CharaAIData::fn_8011C92C(CharaTask* chara, int a, float distance) {
    fn_8011C074(chara, 12);
    mUnk104 = a;
    mUnk108 = distance;
}

// 0x8011C97C
void CharaAIData::fn_8011C97C(CharaTask* chara, CharaTask* target, float distance) {
    fn_8011C074(chara, 13);
    mUnk10C = target;
    mUnk108 = distance;
    chara->mAIData.mPointMove.fn_80128930(target, chara->mPosition, 0);
    chara->mAIData.mPointMove.mUnk28 = distance;
    chara->mAIData.mPointMove.fn_801255C8();
}

// 0x8011C9F8
void CharaAIData::fn_8011C9F8(CharaTask* chara) { fn_8011C074(chara, 14); }

// 0x8011CA00
void CharaAIData::fn_8011CA00(CharaTask* chara) { fn_8011C074(chara, 16); }

// 0x8011CA08
void CharaAIData::fn_8011CA08(CharaTask* chara, CharaTask* target, float distance) {
    fn_8011C074(chara, 17);
    mUnkCC = target;
    mUnk10C = target;
    mUnk108 = distance;
}

// 0x8011CA5C
void CharaAIData::fn_8011CA5C(CharaTask* chara, CharaTask* target, float distance, float a) {
    fn_8011C074(chara, 18);
    mUnk108 = distance;
    mPointMove.fn_80128C08(target, chara->mPosition, a, 0);
    mPointMove.mUnk28 = distance;
    mPointMove.fn_801255C8();
}

// 0x8011CAE4
void CharaAIData::fn_8011CAE4(CharaTask* chara, float distance) {
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (scene == 0) {
        return;
    }
    const atn::SimpleArray<gs::NpcSetPoint>* points = 0;
    if (chara->IsUnkF()) {
        points = &scene->mUnk80;
    } else if (chara->IsUnkG()) {
        points = &scene->mUnk88;
    } else if (chara->IsUnkL()) {
        points = &scene->mUnk90;
    }
    if (points == 0) {
        return;
    }
    const gs::NpcSetPoint* point = 0;
    for (unsigned int i = 0; i < points->size(); i++) {
        if ((*points)[i].mId == chara->GetUnk58()) {
            point = &(*points)[i];
            break;
        }
    }
    if (point != 0) {
        fn_8011C074(chara, 19);
        mUnk108 = distance;
        mPointMove.fn_80128A30(point->mPosition, chara->mPosition, point->mRotationY, 0);
        mPointMove.mUnk28 = distance;
        mPointMove.fn_801255C8();
    }
}

// 0x8011CC30
void CharaAIData::fn_8011CC30(CharaTask* chara, int motion, int a) {
    fn_8011C074(chara, 20);
    mUnkF0[0] = motion;
    mUnkF0[1] = mUnkF0[2] = mUnkF0[3] = -1;
    mUnkE0_2000 = a;
    mUnkEC = 1;
}

// 0x8011CCA0
void CharaAIData::fn_8011CCA0(CharaTask* chara, int motion0, int motion1, int a) {
    fn_8011C074(chara, 21);
    mUnkF0[0] = motion0;
    mUnkF0[1] = motion1;
    mUnkF0[2] = mUnkF0[3] = -1;
    mUnkE0_2000 = a;
    mUnkEC = 2;
}

// 0x8011CD1C
void CharaAIData::fn_8011CD1C(CharaTask* chara, int motion0, int motion1, int motion2, int a) {
    fn_8011C074(chara, 22);
    mUnkF0[0] = motion0;
    mUnkF0[1] = motion1;
    mUnkF0[2] = motion2;
    mUnkF0[3] = -1;
    mUnkE0_2000 = a;
    mUnkEC = 3;
}

// 0x8011CD84
void CharaPickData::fn_8011CD84(BattleCharaTask* chara, int state) {
    if (chara != 0 && (chara->mStatus.mUnk0C & 0x80) == 0x80) {
        chara->SetNextAction(BattleCharaTask::NextActionCommand(12, state));
        return;
    }
    int oldState = mState;
    mState = state;
    mUnk02 = 0;
    mUnk04 = 0;
    mFlags &= ~1;
    if (chara->HasPoint()) {
        chara->fn_80171DB0();
        chara->fn_8017BC4C();
    }
    switch (mState) {
        case 0:
            chara->mUnk14A8_04 = 1;
            mFirstState = mState;
            break;
        case 2:
            if (oldState != 3) {
                chara->fn_801656A4(60);
            }
            mUnk06 = 0;
            break;
        case 3:
            chara->fn_801656A4(60);
            chara->mUnk12C8 = 10;
            break;
        case 4: {
            PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
            if (player != 0) {
                if (mWarpPointId > 0) {
                    chara->fn_8017039C(mWarpPointId, 0);
                } else {
                    float length = (player->mPosition - chara->mPosition).fn_8000D3A4();
                    float nearest = 3.0f + (player->GetUnk5B0() + chara->GetUnk5B0());
                    float distance;
                    if (chara->mAIData.mPick.mSightRadius > 0.0f) {
                        if (mUnk06 < 1) {
                            distance = 0.2f * length > 30.0f ? 0.2f * length : 30.0f;
                        } else {
                            distance = nearest;
                        }
                    } else {
                        if (mUnk06 < 1) {
                            if (length < 60.0f) {
                                distance = 30.0f > nearest ? 30.0f : nearest;
                            } else {
                                distance = 0.4f * length > nearest ? 0.4f * length : nearest;
                            }
                        } else {
                            distance = nearest;
                        }
                    }
                    if (length < 90.0f) {
                        mFlags |= 1;
                    }
                    chara->fn_80170F20(player->mPosition, 8, 0.0f, distance);
                }
                chara->mUnk12C8 = 10;
                mUnk06++;
            } else {
                fn_8011CD84(chara, 3);
            }
            break;
        }
        case 5:
            chara->fn_801656A4(90);
            break;
        case 6: {
            if (chara->fn_80139F04() && chara->fn_8017B3C0()) {
                chara->fn_8017B434();
                mState = 2;
                mUnk06 = 0;
                break;
            }
            GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
            if (scene != 0) {
                for (unsigned int i = 0; i < scene->mUnk88.size(); i++) {
                    const gs::NpcSetPoint& point = scene->mUnk88[i];
                    if (point.mId == chara->mUnk58) {
                        chara->fn_80170F20(point.mPosition, 0, point.mRotationY, -1.0f);
                        mFlags |= 1;
                        break;
                    }
                }
            }
            break;
        }
        case 1:
            chara->fn_80171DB0();
            if ((chara->mStatus.mUnk0C & 0x10) == 0x10) {
                chara->fn_8016EB48(0, 0, 0);
                chara->fn_80167C34();
            } else if ((chara->mStatus.mUnk0C & 0x40) != 0x40) {
                chara->fn_8016EB48(0, 0, 0);
            }
            chara->mUnk14A8_04 = 1;
            if ((GetFlags() & 2) == 2) {
                mFlags |= 4;
            } else {
                mFlags &= ~4;
            }
            if ((mFlags & 4) != 4) {
                chara->mUnk12C8 = 10;
            }
            break;
    }
}

// 0x8011D1FC
bool CharaPickData::fn_8011D1FC() const { return mState >= 1; }

// 0x8011D21C
bool CharaPickData::fn_8011D21C() const { return !fn_8011D1FC() || mState == 1; }
