#include "gmk/MotionObject.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "CharaTask.h"
#include "Config.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/MathConstant.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "chr/ControlBreakOpen.h"
#include "db/MapTable.h"
#include "db/Skill.h"

namespace gmk {

MotionObject* MotionObject::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MotionObject(parent, id, no);
    }
    return 0;
}

MotionObject::MotionObject(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no), mUnkF4(0), mUnkF8(0), mUnk215C(0), mInitState(-1) {
    mState = 0;
    memset(mUnk1F7C, 0, sizeof(mUnk1F7C));
    memset(mUnk22A4, 0, sizeof(mUnk22A4));
}

MotionObject::~MotionObject() {}

bool MotionObject::Query() {
    if (CheckCommonState() == 0) {
        for (int i = 0; i < 8; i++) {
            if (mUnk1F7C[i] != 0) {
                ApplyLightMap(&mModels[i]);
                if (mBoundCenterNode.size() != 0 && mModels[i].mBoundNodeNo < 0) {
                    mModels[i].fn_80095D44(mModels[i].GetNodeNoByName(mBoundCenterNode.c_str(), 0), -1);
                }
            }
        }
        return true;
    }
    return false;
}

void MotionObject::Slot8() {
    ScriptParam param;
    if (mLocData > 0) {
        param.mState = mLocData;
    } else {
        param.mState = mInitState >= 0 ? mInitState : mLocData;
    }
    ScriptTrigger(&param);
    Slot9();
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    fn_804137F4();
}

void MotionObject::LoopExecute() {
    if (mUnk215C != 0) {
        mUnk215C = 0;
        ScriptParam param(mStateSetting[mState].mUnk00);
        ScriptTrigger(&param);
    }
    atn::Model* model = GetCurrentModel();
    MotionParam& motion = mMotion[mState];
    ColliParam& colli = mUnk203C[mState];
    EfpParam& efp = mEfp[mState];
    StateSetting& setting = mStateSetting[mState];
    if (mState != mUnkF4) {
        EfpParam& prevEfp = mEfp[mUnkF4];
        ColliParam& prevColli = mUnk203C[mUnkF4];
        if (mUnk1F7C[mState] != 0) {
            mModels[mState].SetMotion(0, motion.mUnk00, motion.mUnk04, motion.mUnk08, motion.mUnk09, 0.1f, 1);
            mModels[mState].SetMotionFrame(0, motion.mUnk0C);
        } else {
            mMotionCommand.fn_803F10AC(0);
        }
        if (prevColli.mUnk00 != 0) {
            prevColli.mUnk00->ClearFlags(1);
        }
        if (colli.mUnk00 != 0) {
            colli.mUnk00->SetFlags(1);
        }
        atn::EffectManager::instance_->GroupClear(this, 0, (prevEfp.mUnk0C & 1) == 0);
        if (efp.mUnk00.mField00 != 0) {
            if (efp.mUnk00.GetEndFrame() <= 0) {
                atn::EffectManager::instance_->mDirector.mKind = 1;
            }
            atn::eff::nbEffGroup(this, 0);
            if (mUnk1F7C[mState] != 0) {
                atn::EffectManager::instance_->PlayEfp(efp.mUnk00, &mModels[mState], 1.0f);
            } else {
                atn::EffectManager::instance_->PlayEfp(efp.mUnk00, mPosition, mRotation, mScale.x);
            }
            if ((efp.mUnk0C & 2) == 2) {
                atn::EffectManager::instance_->GroupSetFlag(this, 0, 8);
            }
            if (efp.mUnk00.GetEndFrame() <= 0) {
                atn::EffectManager::instance_->mDirector.mKind = 0;
            }
        }
        if (prevColli.mColli != 0) {
            prevColli.mColli->mColli.ClearFlags(1);
        }
        if (colli.mColli != 0) {
            colli.mColli->mColli.SetFlags(1);
        }
        mUnkF4 = mState;
        mUnkF8 = 0;
    }
    if (GetCurrentModel() != 0) {
        UpdateMotion(GetCurrentModel());
    }
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    fn_804137F4();
    fn_804139D8();
    if (model != 0 && setting.mUnk00 >= 0 && colli.mColli == 0) {
        if (setting.mUnk04 > 0) {
            if (model->GetMotionEndFrame(0) >= setting.mUnk04) {
                if (model->GetMotionFrame(0) >= setting.mUnk04) {
                    mUnk215C = 1;
                }
            } else if (mUnkF8 >= setting.mUnk04) {
                mUnk215C = 1;
            }
        } else if (model->GetMotionEndFrame(0) > 0.0f && model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
            mUnk215C = 1;
        }
    }
    if (model != 0 && PlayerManager::instance_ != 0 && colli.mUnk00 != 0 && mUnk22A4[mState] != 0 &&
        model->GetMotionFrame(0) < model->GetMotionEndFrame(0)) {
        atn::ColliSegment line;
        for (PlayerTask* player = PlayerManager::instance_->GetCharaTop(); player != 0; player = player->GetNext()) {
            atn::Vector3 pos = player->mPosition;
            line.mStart = pos;
            line.mEnd = pos;
            line.mStart.y += 10.0f;
            line.mEnd.y -= 10.0f;
            atn::ColliEntry entry;
            if (lbl_8087EE98->FindSegmentHit(&entry, line.mStart, line.mEnd, 0x80000000, 0, 0) != 0 &&
                entry.mOwner == colli.mUnk00) {
                player->mPosition = entry.mContact;
                player->CalcBaseMatrix();
                player->mModel.CalcMatrixStack(0);
                player->fn_80148B38(0.0f);
            }
        }
    }
    mUnkF8++;
}

atn::Model* MotionObject::GetCurrentModel() {
    if (mUnk1F7C[mState] != 0) {
        return &mModels[mState];
    }
    return 0;
}

void MotionObject::fn_804137F4() {
    atn::Model* model = GetCurrentModel();
    ColliParam& colli = mUnk203C[mState];
    if (model != 0 && colli.mUnk00 != 0) {
        if (colli.mUnk04 != 0) {
            colli.mUnk00->SetMatrix(*colli.mUnk04);
        } else {
            colli.mUnk00->SetMatrix(model->mPose.mMtx);
        }
    }
    ColliParam::TargetColli* target = colli.mColli;
    if (target != 0) {
        atn::Vector3 pos = model != 0 ? model->mPose.mMtx.GetTranslation() : lbl_807C7060.GetTranslation();
        atn::Sphere sphere;
        sphere.mCenter = pos + target->mBase.mCenter.GetTransformed(atn::RotMatrixY(mRotation.y));
        sphere.mRadius = target->mBase.mRadius;
        target->mColli.SetShape(sphere);
    }
}

void MotionObject::fn_804139D8() {
    atn::Model* model = GetCurrentModel();
    if (model == 0) {
        return;
    }
    for (unsigned int i = 0; i < mMatAlpha[mState].size(); i++) {
        MaterialAlphaRow& item = mMatAlpha[mState][i];
        item.fn_803EBE74(model);
    }
    for (unsigned int i = 0; i < mNodeVis[mState].size(); i++) {
        NodeVisibleRow& item = mNodeVis[mState][i];
        item.fn_803EC0F8(model);
    }
}

void MotionObject::Draw() {
    if (Config::instance_->mDrawMap != 0) {
        if (GetCurrentModel() != 0) {
            DrawModel(GetCurrentModel());
        }
    }
}

bool MotionObject::Slot5() {
    for (int i = 0; i < 8; i++) {
        if (mModels[i].IsLoading()) {
            return true;
        }
        if (mUnk203C[i].mUnk00 != 0 && mUnk203C[i].mUnk00->IsLoading()) {
            return true;
        }
        if (mEfp[i].mUnk00.IsLoading()) {
            return true;
        }
    }
    return false;
}

void MotionObject::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    int state = 0;
    int alphaNum = 0;
    int visibleNum = 0;
    do {
        const char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        char name[256];
        if (strcmp(token, "MODEL") == 0) {
            if (alphaNum != 0) {
                mMatAlpha[state].Create(alphaNum, MEMORY_TAG_1, "");
                alphaNum = 0;
            }
            if (visibleNum != 0) {
                mNodeVis[state].Create(visibleNum, MEMORY_TAG_1, "");
                visibleNum = 0;
            }
            state++;
            mModels[state].LoadRequest(csv.GetNextCell(), 0);
            ReadModelAttributes(&mModels[state], &csv);
            mUnk1F7C[state] = 1;
        } else if (strcmp(token, "MODEL_LOD") == 0) {
            strcpy(name, csv.GetNextCell());
            mModels[state].AddLod(name, 0, atn::atof(csv.GetNextCell()));
        } else if (strcmp(token, "MOTION") == 0) {
            strcpy(name, csv.GetNextCell());
            mMotion[state].mUnk00 = db::GetMotionIdFromMotionName(csv.GetNextCell());
            mModels[state].LoadMotion(mMotion[state].mUnk00, name);
            mMotion[state].mUnk04 = atn::atof(csv.GetNextCell());
            mMotion[state].mUnk08 = atoi(csv.GetNextCell()) == 1;
            mMotion[state].mUnk09 = atoi(csv.GetNextCell()) == 1;
            mMotion[state].mUnk0C = atn::atof(csv.GetNextCell());
        } else if (strcmp(token, "COLLI_OBJECT") == 0) {
            ColliParam& colli = mUnk203C[state];
            colli.mUnk00 = new (MEMORY_TAG_12, "", "", 0) atn::ColliObject;
            colli.mUnk00->LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "TARGET_COLLI") == 0) {
            ColliParam& row = mUnk203C[state];
            ColliParam::TargetColli* colli = new (MEMORY_TAG_12, "", "", 0) ColliParam::TargetColli;
            row.mColli = colli;
            colli->mBase.mCenter.x = atn::atof(csv.GetNextCell());
            colli->mBase.mCenter.y = atn::atof(csv.GetNextCell());
            colli->mBase.mCenter.z = atn::atof(csv.GetNextCell());
            colli->mBase.mRadius = atn::atof(csv.GetNextCell());
            colli->mColli.SetShape(colli->mBase);
            unsigned int attribute = 0x808F8;
            if (mId == 28120) {
                attribute |= 6;
            }
            colli->mColli.SetAttribute(attribute);
            colli->mColli.SetFlags(8);
            colli->mColli.SetOwner(this);
        } else if (strcmp(token, "EFP") == 0) {
            EfpParam& efp = mEfp[state];
            efp.mUnk00.LoadRequest(csv.GetNextCell());
            for (const char* opt = csv.GetNextCell(); opt[0] != 0; opt = csv.GetNextCell()) {
                if (strcmp(opt, "EFF_CLEAR_IMMEDIATE") == 0) {
                    efp.mUnk0C |= 1;
                }
                if (strcmp(opt, "EFF_REFLECT") == 0) {
                    efp.mUnk0C |= 2;
                }
            }
        } else if (strcmp(token, "PLAYER_ACTION") == 0) {
            mPlayerAction[state].mUnk00 = 1;
            mPlayerAction[state].mUnk04 = atn::atof(csv.GetNextCell());
            mPlayerAction[state].mUnk08 = atn::atof(csv.GetNextCell());
            mPlayerAction[state].mUnk0C = atn::atof(csv.GetNextCell());
            mPlayerAction[state].mUnk10 = atn::atof(csv.GetNextCell());
            mPlayerAction[state].mUnk14.x = atn::atof(csv.GetNextCell());
            mPlayerAction[state].mUnk14.y = atn::atof(csv.GetNextCell());
            mPlayerAction[state].mUnk14.z = atn::atof(csv.GetNextCell());
            mPlayerAction[state].mUnk20 = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
            mUnkE8 = 6;
            mUnkEC = 0;
        } else if (strcmp(token, "MATALPHA") == 0) {
            alphaNum++;
        } else if (strcmp(token, "NODEVIS") == 0) {
            visibleNum++;
        } else if (strcmp(token, "INIT_STATE") == 0) {
            mInitState = atoi(csv.GetNextCell());
        }
    } while (csv.NextLine());
    if (alphaNum != 0) {
        mMatAlpha[state].Create(alphaNum, MEMORY_TAG_1, "");
    }
    if (visibleNum != 0) {
        mNodeVis[state].Create(visibleNum, MEMORY_TAG_1, "");
    }
}

void MotionObject::Slot7() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    int state = 0;
    int alphaIdx = 0;
    int visibleIdx = 0;
    do {
        const char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        if (strcmp(token, "MODEL") == 0) {
            state++;
            alphaIdx = 0;
            visibleIdx = 0;
        } else if (strcmp(token, "COLLI_OBJECT") == 0) {
            csv.GetNextCell();
            mUnk203C[state].mUnk04 = mModels[state].GetNodeMatrix(csv.GetNextCell());
            mUnk22A4[state] = atoi(csv.GetNextCell());
        } else if (strcmp(token, "STATE_SETTING") == 0) {
            int s = atoi(csv.GetNextCell());
            mStateSetting[s].mUnk00 = atoi(csv.GetNextCell());
            mStateSetting[s].mUnk04 = atoi(csv.GetNextCell());
        } else if (strcmp(token, "BOUND_CENTER_NODE") == 0) {
            mBoundCenterNode = csv.GetNextCell();
        } else if (strcmp(token, "MATALPHA") == 0) {
            mMatAlpha[state][alphaIdx].fn_803EBC44(&csv, &mModels[state]);
            alphaIdx++;
        } else if (strcmp(token, "NODEVIS") == 0) {
            mNodeVis[state][visibleIdx].fn_803EC0A4(&csv, &mModels[state]);
            visibleIdx++;
        }
    } while (csv.NextLine());
}

int MotionObject::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    if (mState < 0 || mState > 7) {
        mState = 0;
    }
    return mState;
}

int MotionObject::Slot15(GimmickDamageParam* param) {
    if (param == 0) {
        return 0;
    }
    if (mUnk203C[mState].mColli == 0) {
        return 0;
    }
    if (mId == 28120) {
        CharaTask* attacker = param->mUnk28;
        if (attacker == 0 || !attacker->IsPlayer()) {
            return 0;
        }
        if (param->mUnk2C == 0) {
            return 0;
        }
        if (param->mUnk2C->mId != 205 && param->mUnk2C->mId != 2000) {
            return 0;
        }
    }
    if (mStateSetting[mState].mUnk00 >= 0) {
        ScriptParam scriptParam(mStateSetting[mState].mUnk00);
        ScriptTrigger(&scriptParam);
    }
    return 0;
}

void MotionObject::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
    atn::Model* model = GetCurrentModel();
    if (model != 0 && !model->mMotionSets[0].mLoop && model->mMotionSets[0].mMotion != 0) {
        model->SetMotionFrame(0, model->GetMotionEndFrame(0));
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        if (GetCurrentModel() != 0) {
            Update(*GetCurrentModel(), 1);
        }
    }
    if (mStateCommand != 0) {
        mStateCommand->mUnk58 = 1;
    }
}

bool MotionObject::Slot16(const atn::Vector3& position, const atn::Vector3& direction, int arg) {
    return false;
}

void MotionObject::Slot17(CharaTask* chara) {
    if (mPlayerAction[mState].mUnk00 != 0) {
        atn::Vector3 pos = mPlayerAction[mState].mUnk14;
        pos.Transform(mModels[mState].mPose.mMtx);
        atn::Vector3 rot = mRotation;
        rot.y = atn::NormalizeAngle(rot.y + mPlayerAction[mState].mUnk20);
        chara->mPosition = pos;
        chara->mRotation = rot;
        chara->SetProgramControl(new (MEMORY_TAG_1, "", "", 0) chr::ControlBreakOpen(chara, this));
    }
}

int MotionObject::Slot21() const {
    return mUnk203C[mState].mColli != 0;
}

float MotionObject::Slot20() const {
    if (Slot21()) {
        return mUnk203C[mState].mColli->mColli.GetRadius();
    }
    return 0.0f;
}

atn::Vector3 MotionObject::Slot19() const {
    return Slot21() ? mUnk203C[mState].mColli->mColli.GetCenter() : mPosition;
}

const atn::ColliBase* MotionObject::Slot18() const {
    if (Slot21()) {
        return &mUnk203C[mState].mColli->mColli;
    }
    return 0;
}

}  // namespace gmk
