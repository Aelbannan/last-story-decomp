#include "gmk/Cannonball.h"
#include "ApplySkill.h"
#include "BattleTask.h"
#include "CharaTask.h"
#include "Config.h"
#include "EnemyManager.h"
#include "EventHookList.h"
#include "GameTask.h"
#include "MP/Manager2.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Database.h"
#include "gmk/DropItem.h"

#include <stdlib.h>
#include <string.h>

namespace gmk {

static const char* const sSeNames[3] = {
    "SE_BTCOM_036",
    "SE_BTCOM_037",
    "SE_BTCOM_038",
};

Cannonball* Cannonball::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Cannonball(parent, point);
    }
    return 0;
}

Cannonball::Cannonball(atn::Task* parent, const gs::GimmickPoint* point)
    : GimmickCommon(parent, point->mGimmickId, point->mNo),
      mModel(1, 32),
      mPoint(point),
      mUnk4C8(0),
      mUnk4CC(0),
      mUnk4D0(0),
      mUnk4F0(1),
      mUnk4F4(0),
      mUnk4F8(0),
      mUnk4FC(0),
      mDropItem(0),
      mUnk520(0xFF),
      mUnk524(-1) {
    mState = 0;
    mUnkE8 = 6;
    if (point->mGimmickId % 1000 == 1) {
        mUnkEC = 19;
    } else {
        mUnkEC = 3;
    }
    if (mPoint->mIntParams[1] > 0) {
        mDropItem = DropItem::SetTask(this, 18000, mNo + 7000);
        mDropItem->SetTaskPause(1);
        mDropItem->SetPosition(mPoint->mPosition);
        mDropItem->SetRotation(atn::Vector3(0.0f, mPoint->mRotationY, 0.0f));
        mDropItem->Slot24(mPoint->mIntParams[1], 0);
    }
}

bool Cannonball::Query() {
    if (CheckCommonState() == 0 && !mUnk500.IsLoading() && !mUnk50C.IsLoading() && IsChildTaskAllQueried()) {
        mState = 1;
        if (mDropItem != 0) {
            mDropItem->SetTaskPause(0);
            mDropItem->FreezeTask();
        }
        return true;
    }
    return false;
}

bool Cannonball::Slot5() {
    return mModel.IsLoading() != 0;
}

void Cannonball::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());

    do {
        char* token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "MODEL") == 0) {
                mModel.LoadRequest(csv.GetNextCell(), 0);
            } else if (strcmp(token, "MODEL_LOD") == 0) {
                char name[256];
                strcpy(name, csv.GetNextCell());
                mModel.fn_80092F1C(name, 0, atn::atof(csv.GetNextCell()));
            } else if (strcmp(token, "EFP") == 0) {
                char* efp1 = csv.GetNextCell();
                if (efp1[0] != '\0') {
                    mUnk500.LoadRequest(efp1);
                }
                char* efp2 = csv.GetNextCell();
                if (efp2[0] != '\0') {
                    mUnk50C.LoadRequest(efp2);
                }
            }
        }
    } while (csv.NextLine());
}

void Cannonball::Slot7() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());

    do {
        char* token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "EXPLODE_PARAM") == 0) {
                mUnk4F4 = atoi(csv.GetNextCell());
                mUnk4F8 = atoi(csv.GetNextCell());
                if (MP::Manager2::Instance() != 0 && mUnk4F8 == 2000) {
                    mUnk4F8 = 22000;
                }
            } else if (strcmp(token, "RESET_PARAM") == 0) {
                mUnk4FC = atoi(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
}

void Cannonball::Slot8() {
    ScriptParam param(1);
    ScriptTrigger(&param);
}

void Cannonball::LoopExecute() {
    if (mPoint->mUnk7C == 0) {
        return;
    }
    if (GameTask::GetInstance() != 0) {
        switch (GameTask::GetInstance()->GetUnk54E4()) {
        case 8:
        case 9:
        case 10:
        case 11:
            if (GetVisible() != 0) {
                ScriptParam param(8);
                ScriptTrigger(&param);
                mUnk4D0 = 0;
            }
            return;
        }
    }
    if (mState == 8 && mVisible == 0 && mDropItem == 0) {
        mUnk4D0--;
        if (MP::Manager2::Instance() != 0 && MP::Manager2::Instance()->fn_804EB1B0() == 0) {
            mUnk4D0 = mUnk4D0 > 2 ? mUnk4D0 : 2;
        }
        if (mUnk4D0 <= 0) {
            mVisible = 1;
            Slot8();
        } else {
            return;
        }
    }
    switch (mState) {
    case 5:
    case 6:
    case 2:
        if (mUnk4F4 > 0 || mState == 6) {
            mUnk4D0--;
        } else {
            mUnk4D0 = 999;
        }
        if (mUnk518.fn_803FADF4()) {
            mUnk518.SetPosition(mPosition);
        } else if (mUnk4D0 < 150) {
            mUnk518 = atn::SE::Play(sSeNames[1], mPosition, 1.0f, 0, -1);
        }
        if (GameTask::GetInstance() != 0 && GameTask::GetInstance()->GetCurrentMap() != 0 &&
            GameTask::GetInstance()->GetCurrentMap()->GetMapId() == 11 &&
            GameTask::GetInstance()->GetCurrentMap()->GetMapSubId() == 3 && mState == 2 && mUnk4D0 <= 180) {
            mUnk4D0 = 180;
        }
        if (mUnk4C8 != 0 && mUnk4C8->GetUnk12A7_04() != 0) {
            mUnk4D0 = mUnk4D0 > 2 ? mUnk4D0 : 2;
        }
        if (mUnk4D0 <= 0) {
            if (mState == 2) {
                fn_803FB870(mPosition, PlayerManager::GetInstance()->fn_8000DCF4(), 1);
            } else if (mState == 6) {
                fn_803FB870(mPosition, PlayerManager::GetInstance()->fn_8000DCF4(), 1);
            } else {
                fn_803FB870(mPosition, PlayerManager::GetInstance()->fn_8000DCF4(), 0);
            }
            return;
        }
        break;
    }
    if (mUnk4C8 != 0) {
        const CharaTask* chara = mUnk4C8;
        atn::Matrix3x4 mtx(*chara->GetModel()->GetNodeMatrix("rightwepoint"));
        mtx.fn_80144ED4(-1.5707964f);
        mModel.fn_80316E38(mtx);
        mPosition = mModel.fn_80266154().GetTranslation();
    } else {
        if (mState == 3) {
            mUnk4D4 += Config::GetInstance()->GetGravity();
            mPosition.y += mUnk4D4;
            atn::Vector3 start(mPosition);
            start.y += 10.0f;
            atn::Vector3 hit;
            if (atn::ColliList::GetInstance()->fn_8004ECC0(&hit, start, mPosition, 0x80000020, 0, 0) != 0) {
                mState = 4;
                SetUnk520(0xFF);
                mPosition = hit;
            }
        } else if (mState == 5) {
            atn::Vector3 prevPos(mPosition);
            mUnk4E4.y += Config::GetInstance()->GetGravity();
            prevPos -= mUnk4E4;
            mPosition += mUnk4E4;
            atn::Vector3 unused;
            unsigned int mask = 2;
            if (mPoint->mIntParams[0] == 1) {
                mask |= 0x80000000;
            }
            atn::ColliEntry entry;
            if (atn::ColliList::GetInstance()->fn_8004ED34(&entry, prevPos, mPosition, mask, mUnk4CC, 0) != 0) {
                if (mPoint->mIntParams[0] == 1) {
                    if (entry.mUnk28.fn_801A03E8(atn::Vector3(0.0f, 1.0f, 0.0f)) < 0.70710677f) {
                        atn::Vector3 n = entry.mUnk28.fn_801A03E8(mUnk4E4) * entry.mUnk28;
                        atn::Vector3 t = mUnk4E4 - n;
                        mUnk4E4 = (-n) * 0.5f + t * 0.2f;
                        mPosition = entry.mUnk04 + entry.mUnk28;
                    } else if (mUnk4F0 != 0) {
                        fn_803FBC34(entry.mUnk04);
                        return;
                    }
                } else if (mUnk4F0 != 0) {
                    fn_803FB870(entry.mUnk04, PlayerManager::GetInstance()->fn_8000DCF4(), 0);
                    return;
                }
            }
            if (mPosition.y - mPoint->mPosition.y < -500.0f) {
                fn_803FB870(mPosition, PlayerManager::GetInstance()->fn_8000DCF4(), 0);
                return;
            }
            mUnk4CC = 0;
            mRotation = atn::fn_80011034(mUnk4E4.GetNormalize());
            mRotation.x += 1.5707964f;
        } else if (mState == 6) {
            atn::Vector3 prevPos(mPosition);
            mPosition += mUnk4E4;
            mUnk4E4.y += Config::GetInstance()->GetGravity() * 1.5f;
            mRotation = atn::fn_80011034(mUnk4E4.GetNormalize());
            mRotation.x += 1.5707964f;
        } else if (mState == 7) {
            if (MP::Manager2::Instance() == 0 || MP::Manager2::fn_803FAEB4()) {
                for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0;
                     player = player->GetNext()) {
                    if (player->IsUnkD()) {
                        atn::Vector3 diff = player->GetPosition() - mPosition;
                        float r = player->GetColliCapsule()->GetShape().mRadius;
                        r += 1.0f;
                        if (diff.GetSquareLength() < r * r) {
                            fn_803FB870(mPosition, 0, 0);
                        }
                    }
                }
                for (EnemyTask* enemy = EnemyManager::GetInstance()->GetHead(); enemy != 0;
                     enemy = enemy->GetNext()) {
                    if (enemy->IsUnkD()) {
                        atn::Vector3 diff = enemy->GetPosition() - mPosition;
                        float r = enemy->GetColliCapsule()->GetShape().mRadius;
                        r += 8.0f;
                        if (diff.GetSquareLength() < r * r) {
                            fn_803FB870(mPosition, 0, 0);
                        }
                    }
                }
            }
        }
        atn::Matrix3x4 mtx = atn::TransMatrix(mPosition);
        mtx.Rotate(mRotation);
        mModel.fn_80316E38(mtx);
    }
    mModel.CalcMatrixStack(0);
}

void Cannonball::Draw() {
    if (mPoint->mUnk7C == 0) {
        return;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 >= 8 && GameTask::instance_->mUnk54E4 <= 11) {
        return;
    }
    if (GetCurrentModel() != 0) {
        fn_803ED774(GetCurrentModel());
    }
}

int Cannonball::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    if (param->mUnk0C == 1 && param->mState == 5 && param->mState == mState) {
        return 0;
    }
    if (MP::Manager2::Instance() != 0 && MP::Manager2::Instance()->fn_804EB1B0() == 0 && param->mState == 1) {
        mVisible = 1;
    }
    mState = param->mState;
    mUnk4C8 = param->mUnk10;
    switch (mState) {
    case 1:
        mVisible = 1;
        mUnk4C8 = 0;
        mPosition = mPoint->mPosition;
        mRotation.Set(0.0f, mPoint->mRotationY, 0.0f);
        mUnk4F0 = 1;
        mUnk524 = -1;
        mUnk520 = 0xFF;
        if (mDropItem != 0 && mDropItem->Slot22()) {
            mDropItem->FreezeTask();
            EventHookList::GetInstance()->SetEnabled(0);
            ScriptParam dropParam(6);
            mDropItem->ScriptTrigger(&dropParam);
            EventHookList::GetInstance()->SetEnabled(1);
        }
        break;
    case 2: {
        bool isMap11_3 = false;
        if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0 &&
            GameTask::instance_->GetCurrentMap()->GetMapId() == 11 &&
            GameTask::instance_->GetCurrentMap()->GetMapSubId() == 3) {
            isMap11_3 = true;
        }
        mUnk4D0 = mUnk4F4;
        if (mUnk4D0 > 0 && !isMap11_3) {
            atn::EffectManager::instance_->GroupClear(this, 0, 1);
            atn::eff::nbEffGroup(this, 0);
            atn::EffectManager::instance_->PlayEfp(mUnk50C, &mModel, 1.0f);
        }
        if (mId % 1000 != 1) {
            atn::SE::Play(sSeNames[0], mPosition, 1.0f, 0, -1);
        }
        if (mId % 1000 != 1 && GameTask::instance_ != 0) {
            if (mId % 1000 == 3) {
                GameTask::instance_->fn_803750E4(244);
            } else {
                GameTask::instance_->fn_803750E4(148);
            }
        }
        mUnk4CC = mUnk4C8 != 0 ? &mUnk4C8->mColliCapsule : 0;
        break;
    }
    case 3:
        mUnk4C8 = 0;
        if (param->mUnk0C == 1) {
            if (param->mUnk10 != 0) {
                param->mUnk10->fn_801750FC();
            }
            mPosition = param->mUnk14;
        }
        mUnk4D0 = 0;
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        mUnk518.Stop(10, 0);
        mUnk4CC = 0;
        mRotation.x = 0.0f;
        mRotation.z = 0.0f;
        mUnk520 = 0xFF;
        break;
    case 5: {
        mUnk4C8 = 0;
        mUnk4D8 = param->mUnk14;
        atn::Vector3 dir = mUnk4D8 - mPosition;
        dir.y = 0.0f;
        float dist = dir.fn_8000D3A4();
        float speed = 5.0f;
        float time = dist / speed;
        float dy = mPosition.y - mUnk4D8.y;
        float g = Config::instance_->GetGravity();
        float vy = time * (-0.5f * g) - dy / time;
        dir.fn_800F7FF0();
        dir.x *= speed;
        dir.y = vy;
        dir.z *= speed;
        mUnk4E4 = dir;
        atn::SE::Play(sSeNames[2], mPosition, 1.0f, 0, -1);
        if (param->mUnk0C == 1) {
            mUnk4F0 = 0;
        }
        break;
    }
    case 6: {
        mUnk4C8 = 0;
        mUnk4D0 = param->mUnk04;
        mUnk4D8 = param->mUnk14;
        float time = (float)mUnk4D0;
        mUnk4E4 = (mUnk4D8 - mPosition) / time;
        mUnk4E4.y -= 0.5f * (time * (1.5f * Config::instance_->GetGravity()));
        atn::SE::Play(sSeNames[2], mPosition, 1.0f, 0, -1);
        break;
    }
    case 7:
        mPosition = param->mUnk14;
        mUnk4F0 = 1;
        mUnk520 = 0xFF;
        mUnk518.Stop(10, 0);
        break;
    case 8:
        mVisible = 0;
        mUnk4D0 = mUnk4FC;
        atn::EffectManager::instance_->GroupClear(this, 0, 0);
        mUnk518.Stop(10, 0);
        break;
    }
    mUnk4D4 = 0.0f;
    if (param->mUnk0C != 1 && mState == 3) {
        param->mUnk14 = mPosition;
    }
    EventHookList::GetInstance()->Call(11, this, param);
    return mState;
}

bool Cannonball::Slot22() {
    return mPoint->mUnk7C != 0 && mUnk4C8 == 0 && mVisible != 0;
}

void Cannonball::Slot17(atn::Task* chara) {
    if (chara == 0) {
        return;
    }
    CharaTask* task = (CharaTask*)chara;
    if (task->mUnk1208 != 0) {
        task->fn_801750FC();
    } else {
        task->fn_80174E04(this);
    }
}

float Cannonball::fn_803FB830() const {
    if (mUnk4F8 > 0) {
        const db::Skill* skill = db::GetSkill(mUnk4F8);
        if (skill != 0) {
            return skill->mEffect.mUnk44;
        }
    }
    return 10.0f;
}

void Cannonball::fn_803FB870(const atn::Vector3& pos, CharaTask* attacker, int arg) {
    if (mUnk4F8 > 0) {
        atn::EffectManager::instance_->GroupClear(this, 0, 0);
        atn::eff::nbEffGroup(0, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk500, pos, atn::Vector3(0.0f, 0.0f, 0.0f), 1.0f);
        const db::Skill* skill = db::GetSkill(mUnk4F8);
        if (mUnk4F0 != 0) {
            if (skill->mUnk02 == 3) {
                if (attacker != 0) {
                    DamageResult result;
                    fn_8003F030(&result, skill, attacker, atn::Vector3(pos), lbl_807C7030, 0);
                }
            } else {
                BattleTask::instance_->mUnk3E39C = 1;
                BattleTask* battle = BattleTask::instance_;
                battle->Explode(attacker, skill, battle->GetHitId(), pos, atn::Vector3(0.0f, 0.0f, 0.0f), 0.0f, arg,
                                30, -1, -1, 1.0f);
                BattleTask::instance_->mUnk3E39C = 0;
            }
        }
        ScriptParam param(8);
        ScriptTrigger(&param);
    } else {
        ScriptParam param(3);
        ScriptTrigger(&param);
    }
    mRotation.x = 0.0f;
    mRotation.z = 0.0f;
    mUnk518.Stop(10, 0);
    mUnk520 = 0xFF;
    if (mDropItem != 0 && mDropItem->IsFreezeTask()) {
        mDropItem->MeltTask();
        mDropItem->SetPosition(pos - mUnk4E4);
        mDropItem->SetRotation(mRotation);
        EventHookList::GetInstance()->SetEnabled(0);
        ScriptParam param(3);
        mDropItem->ScriptTrigger(&param);
        EventHookList::GetInstance()->SetEnabled(1);
    }
}

void Cannonball::fn_803FBC34(const atn::Vector3& pos) {
    if (mUnk4F8 > 0) {
        ScriptParam param;
        param.mUnk10 = mUnk4C8;
        param.mState = 7;
        param.mUnk14 = pos - mUnk4E4.GetNormalize() * 1.5f;
        ScriptTrigger(&param);
    }
    mUnk518.Stop(10, 0);
}

bool Cannonball::Slot16(const atn::Vector3& position, const atn::Vector3& direction, int arg) {
    if (Slot22() && arg == 0) {
        if (mState == 1 || mState == 7 || mState == 4) {
            atn::Vector3 diff = mPosition - position;
            if (diff.GetSquareLength() > 625.0f) {
                return false;
            }
            return !(diff.GetNormalize().fn_801A03E8(direction) < 0.25881904f);
        }
    }
    return false;
}

void Cannonball::Slot26(int state) {
    ScriptParam param(state);
    if (state != 1 && state != 8) {
        param.mState = 1;
    }
    ScriptTrigger(&param);
}

atn::Model* Cannonball::GetCurrentModel() {
    return &mModel;
}

Cannonball::~Cannonball() {}

}  // namespace gmk
