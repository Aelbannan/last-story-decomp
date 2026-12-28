#include "gmk/FragileObject.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Config.h"
#include "EnemyManager.h"
#include "EnemyTask.h"
#include "EventHookList.h"
#include "GameTask.h"
#include "MP/ManagerMP.h"
#include "MP/Manager2.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/MapTable.h"
#include "db/Skill.h"


namespace gmk {

FragileObject* FragileObject::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) FragileObject(parent, id, no);
    }
    return 0;
}

FragileObject::FragileObject(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mUnk204(0.0f),
      mUnk208(0.0f),
      mUnk20C(0),
      mUnk210(0),
      mUnk288(0),
      mModelAfter(8, 32),
      mModelBefore(8, 32),
      mUnkA50(0),
      mUnkA54(0.01f),
      mUnkA58(0),
      mCrushParam(0),
      mUnkA60(0),
      mUnkA64(0.0f),
      mFlags(0) {
    mState = 0;
    memset(&mTarget, 0, sizeof(mTarget));
    unsigned int attribute = 0x808F8;
    if (mId == 1110) {
        attribute |= 6;
    }
    if (lbl_8087F610 != 0) {
        attribute |= 4;
    }
    mUnk214.SetAttribute(attribute);
}

FragileObject::~FragileObject() {}

bool FragileObject::Query() {
    if (CheckCommonState() == 0) {
        mUnk214.SetOwner(this);
        mUnk214.SetFlags(8);
        if (mTarget.mIsNoneActive != 0) {
            mUnk214.ClearFlags(1);
        }
        ApplyLightMap(&mModelBefore);
        ApplyLightMap(&mModelAfter);
        if (mBoundCenterNode.size() != 0 && mModelAfter.mBoundNodeNo < 0) {
            mModelAfter.fn_80095D44(mModelAfter.GetNodeNoByName(mBoundCenterNode.c_str(), 0), -1);
            if (mId == 1010) {
                mModelAfter.mBoundScale = 10.0f;
            }
        }
        return true;
    }
    return false;
}

inline void FragileObject::UpdateCollision() {
    atn::Matrix3x4 matrix = mModelBefore.mPose.mMtx;
    mCollisionBefore.SetMatrix(matrix);
    mCollisionAfter.SetMatrix(matrix);
    atn::Sphere sphere;
    atn::Vector3 position = matrix.GetTranslation();
    sphere.mCenter = position + mTarget.mOffset.GetTransformed(atn::RotMatrixY(mRotation.y));
    sphere.mRadius = mTarget.mSize;
    mUnk214.SetShape(sphere);
}

inline void FragileObject::LightMapBlend::Update() {
    if (mModel == 0) {
        return;
    }
    bool isChanged = false;
    if (mIsActive != 0) {
        if (mTimer < mDuration) {
            mTimer++;
            isChanged = true;
        }
    } else if (mTimer > 0) {
        mTimer--;
        isChanged = true;
    }
    if (isChanged) {
        mModel->fn_80092A00(1.0f - static_cast<float>(mTimer) / static_cast<float>(mDuration));
    }
}

inline void FragileObject::UpdateGlow() {
    for (unsigned int i = 0; i < mMatGlow.size(); i++) {
        mMatGlow[i].fn_803F42C8(&mModelBefore);
    }
}

inline void FragileObject::UpdateAnime() {
    for (unsigned int i = 0; i < mMatAlpha.size(); i++) {
        mMatAlpha[i].fn_803EBE74(&mModelAfter);
    }
    for (unsigned int i = 0; i < mNodeVis.size(); i++) {
        mNodeVis[i].fn_803EC0F8(&mModelAfter);
    }
}

void FragileObject::Slot8() {
    Slot9();
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    UpdateCollision();
    ScriptParam param(1);
    if (mLocData == 1) {
        param.mState = 7;
    } else if (mLocData == 2) {
        param.mState = 8;
    } else if (mLocData == 3) {
        param.mState = 6;
    }
    ScriptTrigger(&param);
}

void FragileObject::LoopExecute() {
    if (mState == 7) {
        return;
    }
    if (mState == 0) {
        Slot8();
        mTarget.mHP++;
        mUnkA60 = 0;
        ScriptParam param(1001);
        ScriptTrigger(&param);
    }
    if (mState == 2) {
        ScriptParam param(3);
        ScriptTrigger(&param);
        param.mState = 1000;
        ScriptTrigger(&param);
    }
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    UpdateCollision();
    mUnkA84.Update();
    mUnkA94.Update();
    if (mState == 1 || mState == 8) {
        if (mModelBefore.GetMotion(2) != 0 && GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        UpdateGlow();
    } else if (mState == 3) {
        if (mModelBefore.GetMotion(1) != 0 && GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        UpdateGlow();
        if ((mFlags & FLAG_NO_AUTO_CRUSH) != FLAG_NO_AUTO_CRUSH) {
            mUnkA60++;
            if (mUnkA60 >= mCrushParam) {
                ScriptParam param(4);
                ScriptTrigger(&param);
            }
        }
    } else if (4 <= mState && mState < 6) {
        float frame = mModelAfter.GetMotionFrame(0);
        if ((mCollisionBefore.GetFlags() & 1) == 1 && mUnk204 < frame) {
            mCollisionBefore.ClearFlags(1);
            mState = 5;
            atn::Vector3 position = mModelBefore.mPose.mMtx.GetTranslation();
            position.y += 15.0f;
            if (BattleTask::instance_ != 0 && mUnkA50 > 0) {
                CharaTask* attacker = 0;
                if (mUnkA58 == 1) {
                    attacker = PlayerManager::instance_->GetCharaTop();
                }
                BattleTask::instance_->fn_8013A19C(1);
                BattleTask* battle = BattleTask::instance_;
                battle->Explode(attacker, db::GetSkill(mUnkA50), battle->GetHitId(), position, mRotation, mUnkA54, 0, 30,
                                -1, -1, 1.0f);
                BattleTask::instance_->fn_8013A19C(0);
            }
        }
        if ((mCollisionAfter.GetFlags() & 1) != 1 && mUnk208 < frame) {
            mCollisionAfter.SetFlag(1, mUnk210);
        }
        if (frame >= mModelAfter.GetMotionEndFrame(0)) {
            mState = 6;
            if ((mFlags & FLAG_AUTO_DRAW_OFF) == FLAG_AUTO_DRAW_OFF) {
                mUnkA64 = 150.0f;
            }
        }
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        UpdateAnime();
    } else if (mState == 6) {
        UpdateAnime();
        if ((mFlags & FLAG_AUTO_DRAW_OFF) == FLAG_AUTO_DRAW_OFF) {
            if (mUnkA64 > 0.0f) {
                mUnkA64 -= 1.0f;
            } else if (mModelAfter.mIsVisible == 0 && mVisible != 0) {
                mVisible = 0;
            }
        }
    }
}

void FragileObject::Draw() {
    if (mState != 7 && Config::instance_->mDrawMap != 0) {
        if (GetCurrentModel() != 0) {
            DrawModel(GetCurrentModel());
        }
    }
}

bool FragileObject::Slot5() {
    if (mModelAfter.IsLoading() || mModelBefore.IsLoading()) {
        return true;
    }
    if (mEfpWait.IsLoading() || mEfp.IsLoading() || mEfpBefore.IsLoading()) {
        return true;
    }
    if (mCollisionBefore.IsLoading() || mCollisionAfter.IsLoading()) {
        return true;
    }
    return false;
}

void FragileObject::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    int alphaNum = 0;
    int visibleNum = 0;
    int glowNum = 0;
    do {
        const char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        char name[256];
        if (strcmp(token, "MODEL_BEFORE") == 0) {
            mModelBefore.LoadRequest(csv.GetNextCell(), 0);
            ReadModelAttributes(&mModelBefore, &csv);
        } else if (strcmp(token, "MODEL_LOD_BEFORE") == 0) {
            strcpy(name, csv.GetNextCell());
            mModelBefore.AddLod(name, 0, atn::atof(csv.GetNextCell()));
        } else if (strcmp(token, "MODEL_AFTER") == 0) {
            mModelAfter.LoadRequest(csv.GetNextCell(), 0);
            ReadModelAttributes(&mModelAfter, &csv);
        } else if (strcmp(token, "MODEL_LOD_AFTER") == 0) {
            strcpy(name, csv.GetNextCell());
            mModelAfter.AddLod(name, 0, atn::atof(csv.GetNextCell()));
        } else if (strcmp(token, "MOTION") == 0) {
            strcpy(name, csv.GetNextCell());
            mModelAfter.LoadMotion(db::GetMotionIdFromMotionName(csv.GetNextCell()), name);
        } else if (strcmp(token, "MOTION_BEFORE") == 0) {
            strcpy(name, csv.GetNextCell());
            mModelBefore.LoadMotion(db::GetMotionIdFromMotionName(csv.GetNextCell()), name);
        } else if (strcmp(token, "MOTION_WAIT") == 0) {
            strcpy(name, csv.GetNextCell());
            mModelBefore.LoadMotion(db::GetMotionIdFromMotionName(csv.GetNextCell()), name);
        } else if (strcmp(token, "COLLISION_BEFORE") == 0) {
            mUnk204 = atn::atof(csv.GetNextCell());
            mCollisionBefore.LoadRequest(csv.GetNextCell());
            mUnk20C = 1;
        } else if (strcmp(token, "COLLISION_AFTER") == 0) {
            mUnk208 = atn::atof(csv.GetNextCell());
            mCollisionAfter.LoadRequest(csv.GetNextCell());
            mUnk210 = 1;
        } else if (strcmp(token, "EFP") == 0) {
            mEfp.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "EFP_BEFORE") == 0) {
            mEfpBefore.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "EFP_WAIT") == 0) {
            mEfpWait.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "TARGET_COLLISION") == 0) {
            mTarget.mOffset.x = atn::atof(csv.GetNextCell());
            mTarget.mOffset.y = atn::atof(csv.GetNextCell());
            mTarget.mOffset.z = atn::atof(csv.GetNextCell());
            mTarget.mSize = atn::atof(csv.GetNextCell());
            mTarget.mHP = atoi(csv.GetNextCell());
            mTarget.mValidDamage = atoi(csv.GetNextCell());
            mTarget.mIsNoneActive = strcmp(csv.GetNextCell(), "NONE_ACTIVE") == 0;
            mUnk214.Set(mTarget.mOffset, mTarget.mSize);
            mUnk288 = 1;
        } else if (strcmp(token, "BOUND_CENTER_NODE") == 0) {
            mBoundCenterNode = csv.GetNextCell();
        } else if (strcmp(token, "MATALPHA") == 0) {
            alphaNum++;
        } else if (strcmp(token, "NODEVIS") == 0) {
            visibleNum++;
        } else if (strcmp(token, "MATGLOW") == 0) {
            glowNum++;
        }
    } while (csv.NextLine());
    mMatAlpha.Create(alphaNum, MEMORY_TAG_1, "");
    mNodeVis.Create(visibleNum, MEMORY_TAG_1, "");
    mMatGlow.Create(glowNum, MEMORY_TAG_1, "");
}

inline void MaterialGlowRow::Load(atn::CsvTab* csv, atn::Model* model) {
    mMaterial = model->FindMaterial(csv->GetNextCell());
    if (mMaterial != 0) {
        mUnk04 = atn::atof(csv->GetNextCell());
        mUnk08 = atn::atof(csv->GetNextCell());
        mUnk0C = atn::atof(csv->GetNextCell());
        const char* name = csv->GetNextCell();
        if (name != 0 && strlen(name) >= 5) {
            mUnk10 = fn_80208748(name);
            mUnk14 = atoi(name + 2);
            mUnk18 = mMaterial->mMode;
        }
    }
}

void FragileObject::Slot7() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    unsigned int alphaNo = 0;
    unsigned int visibleNo = 0;
    unsigned int glowNo = 0;
    do {
        const char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        if (strcmp(token, "EXPLODE_PARAM") == 0) {
            mUnkA50 = atoi(csv.GetNextCell());
            mUnkA54 = atn::atof(csv.GetNextCell());
            if (strcmp(csv.GetNextCell(), "ELZA") == 0) {
                mUnkA58 = 1;
            }
        } else if (strcmp(token, "CRUSH_PARAM") == 0) {
            mCrushParam = atoi(csv.GetNextCell());
            csv.GetNextCell();
            csv.GetNextCell();
            while (strlen(csv.GetNextCell()) != 0) {
                const char* cell = csv.GetCell();
                if (strcmp(cell, "NO_AUTO_CRUSH") == 0) {
                    mFlags |= FLAG_NO_AUTO_CRUSH;
                } else if (strcmp(cell, "AUTO_DRAW_OFF") == 0) {
                    mFlags |= FLAG_AUTO_DRAW_OFF;
                } else if (strcmp(cell, "LOOP_CRUSH") == 0) {
                    mFlags |= FLAG_LOOP_CRUSH;
                }
            }
        } else if (strcmp(token, "MATALPHA") == 0) {
            mMatAlpha[alphaNo].fn_803EBC44(&csv, &mModelAfter);
            alphaNo++;
        } else if (strcmp(token, "NODEVIS") == 0) {
            mNodeVis[visibleNo].fn_803EC0A4(&csv, &mModelAfter);
            visibleNo++;
        } else if (strcmp(token, "MATGLOW") == 0) {
            mMatGlow[glowNo].Load(&csv, &mModelBefore);
            glowNo++;
        } else if (strcmp(token, "LIGHTMAP_BLEND") == 0) {
            int duration = atoi(csv.GetNextCell());
            mUnkA84.Set(&mModelAfter, duration);
            mUnkA94.Set(&mModelBefore, duration);
        } else if (strcmp(token, "IF") == 0) {
            int mapType;
            int mapNo;
            int subNo;
            if (db::GetMapIdFromName(csv.GetNextCell(), mapType, mapNo, subNo) && GameTask::instance_ != 0 &&
                GameTask::instance_->GetCurrentMap() != 0) {
                MapTask* map = GameTask::instance_->GetCurrentMap();
                if (mapType != map->mType || mapNo != map->mId || subNo != map->mSubId) {
                    while (csv.NextLine()) {
                        const char* text = csv.GetNextCell();
                        if (text[0] == ';') {
                            continue;
                        }
                        if (strcmp(text, "ENDIF") == 0 || strcmp(text, "ELSE") == 0) {
                            break;
                        }
                    }
                }
            }
        } else if (strcmp(token, "ELSE") == 0) {
            while (csv.NextLine()) {
                const char* text = csv.GetNextCell();
                if (text[0] == ';') {
                    continue;
                }
                if (strcmp(text, "ENDIF") == 0) {
                    break;
                }
            }
        }
    } while (csv.NextLine());
}

int FragileObject::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 0:
    case 1:
    case 8:
        mState = param->mState;
        if (mModelBefore.GetMotion(2) != 0) {
            mModelBefore.SetMotion(0, 2, 1.0f, 1, 1, 0.1f, 1);
            UpdateMotion(&mModelBefore);
            Update(mModelBefore, 1);
        } else if (mModelBefore.GetMotion(1) != 0) {
            mModelBefore.SetMotion(0, 1, 1.0f, 1, 1, 0.1f, 1);
            UpdateMotion(&mModelBefore);
            Update(mModelBefore, 1);
        }
        mModelAfter.SetMotion(0, 0, 1.0f, (mFlags & FLAG_LOOP_CRUSH) != 0, 1, 0.1f, 1);
        UpdateMotion(&mModelAfter);
        Update(mModelAfter, 1);
        mModelAfter.SetMotionFrame(0, 0.0f);
        mCollisionBefore.SetFlag(1, mUnk20C);
        mCollisionAfter.ClearFlags(1);
        mUnk214.SetFlag(1, mUnk288 != 0 && mTarget.mIsNoneActive == 0);
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        if (mEfpWait.mField00 != 0) {
            atn::eff::nbEffGroup(this, 0);
            atn::EffectManager::instance_->PlayEfp(mEfpWait, &mModelBefore, 1.0f);
        }
        if (mVisible == 0) {
            mVisible = 1;
        }
        break;
    case 2:
    case 3:
        mState = param->mState;
        mTarget.mHP = 0;
        mUnk214.ClearFlags(1);
        if (GetCurrentModel() != 0) {
            Update(*GetCurrentModel(), 1);
        }
        mModelBefore.SetMotion(0, 1, 0.0f, 1, 0, 0.1f, 1);
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        if (mEfpBefore.mField00 != 0) {
            atn::eff::nbEffGroup(this, 0);
            atn::EffectManager::instance_->PlayEfp(mEfpBefore, &mModelBefore, 1.0f);
        }
        break;
    case 4:
        mState = param->mState;
        mUnkA60 = 0;
        mTarget.mHP = 0;
        mUnk214.ClearFlags(1);
        if (GetCurrentModel() != 0) {
            Update(*GetCurrentModel(), 1);
        }
        mModelAfter.SetMotion(0, 0, 1.0f, (mFlags & FLAG_LOOP_CRUSH) != 0, 1, 0.1f, 1);
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        if (mEfp.mField00 != 0) {
            atn::eff::nbEffGroup(this, 0);
            atn::EffectManager::instance_->PlayEfp(mEfp, &mModelAfter, 1.0f);
        }
        break;
    case 5:
    case 6:
    case 7:
        mState = param->mState;
        mUnk214.ClearFlags(1);
        mCollisionBefore.ClearFlags(1);
        mCollisionAfter.SetFlag(1, mState != 7 ? mUnk210 : 0);
        mModelAfter.SetMotion(0, 0, 1.0f, (mFlags & FLAG_LOOP_CRUSH) != 0, 0, 0.1f, 1);
        mModelAfter.SetMotionFrame(0, mModelAfter.GetMotionEndFrame(0));
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        if (GetCurrentModel() != 0) {
            Update(*GetCurrentModel(), 1);
        }
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        break;
    case 1000:
        mUnkA84.mIsActive = 1;
        mUnkA94.mIsActive = 1;
        break;
    case 1001:
        mUnkA84.mIsActive = 0;
        mUnkA94.mIsActive = 0;
        break;
    }
    EventHookList::GetInstance()->Call(11, this, param);
    return mState;
}

int FragileObject::Slot15(GimmickDamageParam* param) {
    if (param == 0) {
        return 0;
    }
    if (mUnk288 == 0) {
        return 0;
    }
    if (mId == 1051 && param->mUnk28 != 0 && param->mUnk28->mType == 2) {
        return 0;
    }
    if (mState < 4) {
        if (mTarget.mValidDamage <= param->mUnk00) {
            mTarget.mHP -= param->mUnk00;
        }
        if (mTarget.mHP <= 0) {
            ScriptParam crush(4);
            ScriptTrigger(&crush);
            return 1;
        }
    }
    return 0;
}

void FragileObject::Slot25(atn::MindowsFolder* folder) {
    char name[32];
    MakeNameKey(name);
    atn::MindowsFolder* child = mFolder.CreateFolder(folder, name);
    child->AddInt("state", &mState, 0, 99, 1, 0, 0);
    child->AddVector3("pos", &mPosition, -9999.0f, 9999.0f, 0.25f, 0, 0);
    child->AddVector3Radian("rot", &mRotation, -M_PI, M_PI, M_PI / 60.0f, 0, 0);
    child->AddVector3("scl", &mScale, -9999.0f, 9999.0f, 0.25f, 0, 0);
    child->AddBool("isShow", &mVisible, 0, 0);
    atn::MindowsFolder* target = child->AddFolder("targetCollision");
    target->AddVector3("offset", &mTarget.mOffset, -9999.0f, 9999.0f, 1.0f, 0, 0);
    target->AddFloat("size", &mTarget.mSize, 0.0f, 9999.0f, 1.0f, 0, 0);
    target->AddInt("HP", &mTarget.mHP, 0, 9999, 1, 0, 0);
    target->AddInt("ValidDamage", &mTarget.mValidDamage, 0, 9999, 1, 0, 0);
    mMotionCommand.fn_803F11F8(child);
}

void FragileObject::Slot26(int state) {
    mState = state;
    switch (state) {
    case 0:
    case 1:
    case 8: {
        ScriptParam param(state);
        ScriptTrigger(&param);
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
    case 6: {
        ScriptParam param(6);
        ScriptTrigger(&param);
        break;
    }
    case 7: {
        ScriptParam param(state);
        ScriptTrigger(&param);
        break;
    }
    }
    if (mStateCommand != 0) {
        mStateCommand->mUnk58 = 1;
    }
}

void MaterialGlowRow::fn_803F42C8(atn::Model* model) {
    float minDistance = 1.0e16f;
    CharaTask* nearest = 0;
    if (PlayerManager::instance_ != 0) {
        for (PlayerTask* player = PlayerManager::instance_->GetCharaTop(); player != 0; player = player->GetNext()) {
            if (player->IsFreezeTask() && player->mCtrlMode != 8) {
                continue;
            }
            if (player->fn_80179AB4() == mUnk10 && player->fn_80179A34() / 10000 == mUnk14) {
                float distance = (model->mPose.mMtx.GetTranslation() - player->mPosition).GetSquareLength();
                if (distance < minDistance) {
                    minDistance = distance;
                    nearest = player;
                }
            }
        }
    }
    if (EnemyManager::instance_ != 0) {
        for (EnemyTask* enemy = EnemyManager::instance_->GetCharaTop(); enemy != 0; enemy = enemy->GetNext()) {
            if (enemy->IsFreezeTask() && enemy->mCtrlMode != 8) {
                continue;
            }
            if (enemy->fn_80179AB4() == mUnk10 && enemy->fn_80179A34() / 10000 == mUnk14) {
                float distance = (model->mPose.mMtx.GetTranslation() - enemy->mPosition).GetSquareLength();
                if (distance < minDistance) {
                    minDistance = distance;
                    nearest = enemy;
                }
            }
        }
    }
    float rate = 0.0f;
    if (nearest != 0) {
        float length = sqrt(minDistance);
        float radius = nearest->mCollisionRadius;
        float distance = length - radius;
        if (mUnk0C > 0.0f) {
            rate = MIN(MAX(1.0f - distance / mUnk0C, 0.0f), 1.0f);
        }
    }
    float alpha = atn::Lerp(mUnk04, mUnk08, rate);
    atn::Color color = mMaterial->GetUnk18();
    color.a = alpha;
    mMaterial->SetUnk18(color);
    if (color.a < 0.99f) {
        mMaterial->SetPixelMode(3);
        model->SetAttribute(atn::ModelBase::ATTRIBUTE_10);
    } else {
        mMaterial->SetPixelMode(mUnk18);
        model->ClearAttribute(atn::ModelBase::ATTRIBUTE_10);
    }
}

void FragileObject::Slot13(atn::Scene* scene) {
    mModelAfter.SetAttribute(atn::ModelBase::ATTRIBUTE_10000);
    mModelAfter.mScene = scene;
    mModelBefore.SetAttribute(atn::ModelBase::ATTRIBUTE_10000);
    mModelBefore.mScene = scene;
}

atn::Model* FragileObject::GetCurrentModel() {
    if (mState == 7) {
        return 0;
    }
    if (IsBroken(mState)) {
        return &mModelAfter;
    }
    return &mModelBefore;
}

int FragileObject::Slot21() const {
    return mState < 4;
}

float FragileObject::Slot20() const {
    return mUnk214.GetRadius();
}

atn::Vector3 FragileObject::Slot19() const {
    return mUnk214.GetCenter();
}

const atn::ColliBase* FragileObject::Slot18() const {
    return &mUnk214;
}

}  // namespace gmk
