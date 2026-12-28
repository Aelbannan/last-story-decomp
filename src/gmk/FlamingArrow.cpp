#include "gmk/FlamingArrow.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "Config.h"
#include "EnemyManager.h"
#include "GameScene.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "Random.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/SoundHandle.h"
#include "atn/SoundManager.h"
#include "atn/static_vector.h"
#include "db/Database.h"

namespace gmk {

template <typename T>
void fn_80417F40(atn::static_vector<CharaTask*, 16>& charas, T* manager) {
    for (typename T::Chara* chara = manager->GetHead(); chara != 0; chara = chara->GetNext()) {
        if (chara->IsAlive()) {
            charas.push_back(chara);
            if (charas.size() >= 16) {
                break;
            }
        }
    }
}

FlamingArrow* FlamingArrow::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) FlamingArrow(parent, point);
    }
    return 0;
}

FlamingArrow::Arrow::Arrow() : mModel(0, 1), mUnk3D0(0) {}

FlamingArrow::Arrow::~Arrow() {}

FlamingArrow::~FlamingArrow() {}

bool FlamingArrow::Query() {
    if (CheckCommonState() == 0) {
        mState = 2;
        return true;
    }
    return false;
}

void FlamingArrow::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        char* token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "MODEL_BASE") == 0) {
                mModel.LoadRequest(csv.GetNextCell(), 0);
            } else if (strcmp(token, "MODEL_ARROW") == 0) {
                char* name = csv.GetNextCell();
                for (unsigned int i = 0; i < 8; i++) {
                    mArrows[i].mModel.LoadRequest(name, 0);
                }
            } else if (strcmp(token, "MOTION_BASE") == 0) {
                mModel.LoadMotion(0, csv.GetNextCell());
            } else if (strcmp(token, "MOTION_ARROW") == 0) {
                char* name = csv.GetNextCell();
                for (unsigned int i = 0; i < 8; i++) {
                    mArrows[i].mModel.LoadMotion(0, name);
                }
            } else if (strcmp(token, "EFP_SHOOT") == 0) {
                mUnk242C.LoadRequest(csv.GetNextCell());
            } else if (strcmp(token, "EFP_ARROW") == 0) {
                mUnk2438.LoadRequest(csv.GetNextCell());
            } else if (strcmp(token, "EFP_BURNOUT") == 0) {
                for (unsigned int i = 0; i < 3; i++) {
                    mUnk2444[i].LoadRequest(csv.GetNextCell());
                }
            } else if (strcmp(token, "EFF_HIT") == 0) {
                for (unsigned int i = 0; i < 3; i++) {
                    mUnk2468[i].LoadRequest(csv.GetNextCell());
                }
            } else if (strcmp(token, "PARAM") == 0) {
            }
        }
    } while (csv.NextLine());
}

bool FlamingArrow::Slot5() {
    bool loading = false;
    if (mModel.IsLoading()) {
        loading = true;
    }
    for (unsigned int i = 0; i < 8; i++) {
        if (mArrows[i].mModel.IsLoading()) {
            loading = true;
        }
    }
    if (mUnk242C.IsLoading()) {
        loading = true;
    }
    if (mUnk2438.IsLoading()) {
        loading = true;
    }
    for (unsigned int i = 0; i < 3; i++) {
        if (mUnk2444[i].IsLoading()) {
            loading = true;
        }
        if (mUnk2468[i].IsLoading()) {
            loading = true;
        }
    }
    return loading;
}

void FlamingArrow::Slot8() {}

FlamingArrow::Arrow* FlamingArrow::fn_8041762C() {
    for (unsigned int i = 0; i < 8; i++) {
        if (mArrows[i].mUnk3D0 == 0) {
            return &mArrows[i];
        }
    }
    return 0;
}

void FlamingArrow::LoopExecute() {
    if (!Slot22()) {
        return;
    }
    for (unsigned int i = 0; i < 8; i++) {
        if (mArrows[i].mUnk3D0 == 1) {
            mArrows[i].mUnk3E0.y += Config::GetInstance()->GetGravity();
            atn::Vector3 start(mArrows[i].mUnk3D4);
            atn::Vector3 end(mArrows[i].mUnk3D4 + mArrows[i].mUnk3E0);
            atn::ColliEntry entry;
            if (atn::ColliList::GetInstance()->fn_8004ED34(&entry, start, end, 0x80000004, 0, 0) != 0) {
                mArrows[i].mUnk3D4 = entry.mUnk04;
                mArrows[i].mUnk3D0 = 2;
                mArrows[i].mModel.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
                mArrows[i].mModel.SetMotionSpeed(0, 1.0f);
                atn::Vector3 hitPos(entry.mUnk04);
                atn::Vector3 hitRot(0.0f, atn::fn_80011034(entry.mUnk28).y, 0.0f);
                int type = 1;
                if (entry.mOwner != 0 && entry.mOwner->fn_801A03F4() != 0) {
                    type = 2;
                } else if (entry.mUnk28.fn_801A03E8(atn::Vector3(0.0f, 1.0f, 0.0f)) > 0.8660254f) {
                    type = 0;
                }
                atn::EffectManager::GetInstance()->GroupClear(&mArrows[i].mModel, 0, 1);
                atn::EffectManager::GetInstance()->fn_800F7FA8(&mArrows[i].mModel, 1);
                atn::EffectManager::GetInstance()->PlayEfp(mUnk2444[type], &mArrows[i].mModel, 1);
                atn::EffectManager::GetInstance()->fn_800F7FA8(&mArrows[i].mModel, 2);
                atn::EffectManager::GetInstance()->PlayEfp(mUnk2468[type], 0, hitPos, hitRot, 1.0f, -1, -1, 1);
                static const char* const sUnk80752F18[3] = {
                    "SE_DG013_001_1",
                    "SE_DG013_001_2",
                    "SE_DG013_001_3",
                };
                atn::SoundHandle se = atn::SE::Play(sUnk80752F18[rand() % 3], mArrows[i].mUnk3D4, 1.0f, 0, -1);
                if (atn::SoundManager::GetInstance() != 0) {
                    se.SetPitch(atn::SoundManager::GetInstance()->GetRandomPitch(), 0);
                }
            } else {
                mArrows[i].mUnk3D4 = end;
            }
            atn::Vector3 rot = atn::fn_80011034(mArrows[i].mUnk3E0);
            atn::Matrix3x4 mtx = atn::TransMatrix(mArrows[i].mUnk3D4);
            mtx.Rotate(rot);
            mArrows[i].mModel.fn_80316E38(mtx);
            mArrows[i].mModel.CalcMatrixStack(0);
        } else if (mArrows[i].mUnk3D0 == 2) {
            mArrows[i].mModel.UpdateMotion(1);
            mArrows[i].mModel.CalcMatrixStack(0);
            if (mArrows[i].mModel.GetMotionFrame(0) >= mArrows[i].mModel.GetMotionEndFrame(0)) {
                atn::EffectManager::GetInstance()->GroupClear(&mArrows[i].mModel, 1, 1);
                mArrows[i].mUnk3D0 = 3;
            }
        } else if (mArrows[i].mUnk3D0 == 3) {
            atn::Color color = mArrows[i].mModel.fn_80417F14();
            color.r = MAX(0.0f, color.r - 0.02f);
            color.g = MAX(0.0f, color.g - 0.02f);
            color.b = MAX(0.0f, color.b - 0.02f);
            mArrows[i].mModel.fn_80417F1C(color);
            if (color.r <= 0.001f) {
                mArrows[i].mUnk3D0 = 0;
            }
        }
    }
    mUnkF8++;
    if (mUnkF8 <= mPoint->mIntParams[2]) {
        return;
    }
    mUnkF8 = 0;
    Arrow* arrow = fn_8041762C();
    if (arrow == 0) {
        return;
    }
    const db::Skill* skill = db::GetSkill(mPoint->mIntParams[0]);
    const gs::WarpPoint* point = GameTask::GetInstance()->GetScene()->FindPoint(mPoint->mIntParams[1]);
    atn::Vector3 target;
    if (point != 0) {
        target = point->mPosition;
    } else {
        atn::static_vector<CharaTask*, 16> charas;
        if (mPoint->mIntParams[3] == 2) {
            fn_80417F40(charas, EnemyManager::GetInstance());
        } else {
            fn_80417F40(charas, PlayerManager::GetInstance());
        }
        if (charas.empty()) {
            return;
        }
        target = charas[rand() % charas.size()]->GetPosition();
    }
    atn::Vector3 offset(0.0f, 0.0f, mPoint->mFloatParams[0] * RANDOM_RATE());
    offset.fn_80011410(atn::RotMatrixY(2.0f * (float)M_PI * RANDOM_RATE()));
    target += offset;
    atn::Vector3 direction;
    float speed = skill->mEffect.mUnk38;
    if (skill->mUnk02 == 1) {
        direction = target - mPoint->mPosition;
        direction.y = 0.0f;
        float time = direction.fn_8000D3A4() / speed;
        float height = mPoint->mPosition.y - target.y;
        float y = time * (-0.5f * Config::GetInstance()->GetGravity()) - height / time;
        direction.fn_800F7FF0();
        direction *= speed;
        direction.y = y;
        speed = direction.fn_8000D3A4();
        direction.fn_800F7FF0();
    } else {
        direction = target - mPoint->mPosition;
        direction.fn_800F7FF0();
    }
    arrow->mUnk3D0 = 1;
    arrow->mUnk3D4 = mPoint->mPosition;
    arrow->mUnk3E0 = direction * speed;
    arrow->mModel.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
    arrow->mModel.SetMotionSpeed(0, 0.0f);
    arrow->mModel.UpdateMotion(1);
    atn::Vector3 rot = atn::fn_80011034(arrow->mUnk3E0);
    atn::Matrix3x4 mtx = atn::TransMatrix(arrow->mUnk3D4);
    mtx.Rotate(rot);
    arrow->mModel.fn_80316E38(mtx);
    arrow->mModel.CalcMatrixStack(0);
    arrow->mModel.fn_80417F1C(atn::Color(1.0f, 1.0f, 1.0f, 1.0f));
    atn::EffectManager::GetInstance()->fn_800F7FA8(&arrow->mModel, 0);
    atn::EffectManager::GetInstance()->PlayEfp(mUnk2438, &arrow->mModel, 1);
}

void FlamingArrow::Draw() {
    if (Slot22()) {
        for (unsigned int i = 0; i < 8; i++) {
            if (mArrows[i].mUnk3D0 != 0) {
                mArrows[i].mModel.DrawRegister();
            }
        }
    }
}

int FlamingArrow::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    return mState;
}

bool FlamingArrow::Slot22() {
    return mState == 2 && mPoint->mUnk7C != 0;
}

}  // namespace gmk
