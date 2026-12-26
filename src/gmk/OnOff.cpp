#include "gmk/OnOff.h"
#include "Config.h"
#include "GimmickManager.h"
#include "MapPartsBase.h"
#include "MapPartsGimmickLoc.h"
#include "MapPartsLocatorSet.h"
#include "MapPartsModel.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "db/MapTable.h"

#include <string.h>

extern const atn::Matrix3x4 lbl_807C7060;  // identity

namespace gmk {

OnOff* OnOff::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) OnOff(parent, id, no);
    }
    return 0;
}

OnOff* OnOff::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        OnOff* gimmick =
            new (MEMORY_TAG_12, "", "", 0) OnOff(parent, point->mGimmickId + point->mIntParams[0], point->mNo);
        if (gimmick != 0) {
            gimmick->mPosition = point->mPosition;
            gimmick->mRotation = atn::Vector3(0.0f, point->mRotationY, 0.0f);
            gimmick->mScale = atn::Vector3(1.0f, 1.0f, 1.0f);
            gimmick->mPoint = point;
        }
        return gimmick;
    }
    return 0;
}

OnOff::OnOff(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mModel(8, 32),
      mUnk4C4(0),
      mUnk4C8(),
      mUnk550(0),
      mUnk554(),
      mUnk8CC(0),
      mUnk8D0(),
      mUnk91C(0),
      mUnk920(),
      mUnk92C(),
      mUnk968(0),
      mUnk96C(0),
      mUnk970(0),
      mUnk974(0.0f, 0.0f, 0.0f),
      mUnk980(0.0f, 0.0f, 0.0f),
      mUnk98C(0.0f, 0.0f, 0.0f),
      mUnk998(0.0f, 0.0f, 0.0f),
      mUnk9A4(0.0f),
      mUnk9A8(1),
      mUnk9AC(0),
      mPoint(0) {
    mState = 0;
}

OnOff::~OnOff() {}

bool OnOff::Query() {
    if (CheckCommonState() == 0) {
        if (mUnk4C4 != 0) {
            fn_803EDB18(&mModel);
        }
        if (mUnk968 != 0) {
            for (MapPartsBase* part = mUnk968->mParts; part != 0; part = part->GetNext()) {
                switch (part->GetType()) {
                case 0: {
                    MapPartsModel* modelPart = static_cast<MapPartsModel*>(part);
                    atn::Model& model = modelPart->GetModel();
                    atn::Matrix3x4 mtx = model.fn_80266154();
                    mtx.fn_801495E8(atn::EulerMatrix(mRotation));
                    mtx.SetTranslation(mtx.GetTranslation() + mPosition);
                    model.fn_80316E38(mtx);
                    model.fn_8000D430(0);
                    break;
                }
                case 4: {
                    MapPartsLocatorSet* locSet = static_cast<MapPartsLocatorSet*>(part);
                    for (int i = 0; i < locSet->GetBuildingNum(); i++) {
                        MapPartsLocatorSet::Building* building = locSet->GetBuildings()[i];
                        atn::Matrix3x4 mtx = building->mInstance.mMtx;
                        mtx.fn_801495E8(atn::EulerMatrix(mRotation));
                        mtx.SetTranslation(mtx.GetTranslation() + mPosition);
                        building->mInstance.fn_8009EE30(mtx);
                    }
                    break;
                }
                case 5: {
                    MapPartsGimmickLoc* gimmickLoc = static_cast<MapPartsGimmickLoc*>(part);
                    gimmickLoc->fn_8049994C(mPosition, mRotation);
                    for (GimmickCommon* gmk = GimmickManager::instance_->GetHead(); gmk != 0; gmk = gmk->GetNext()) {
                        if (gmk->GetParent() == gimmickLoc) {
                            gmk->SetPosition(gmk->GetPosition() + mPosition);
                            gmk->SetRotation(gmk->GetRotation() + mRotation);
                        }
                    }
                    break;
                }
                }
            }
        }
        return true;
    }
    return false;
}

void OnOff::Slot8() {
    Slot9();
    if (mUnk4C4 != 0) {
        Update(mModel, 1);
    }
    fn_803F8324();

    ScriptParam param(mUnk9A8);
    if (mUnk58 != 0) {
        param.mState = 2;
    }
    ScriptTrigger(&param);
}

void OnOff::LoopExecute() {
    if (mPoint != 0 && mPoint->mUnk7C == 0) {
        if ((mUnk554.GetFlags() & 1) == 1) {
            mUnk554.ClearFlags(1);
        }
        if ((mUnk8D0.GetFlags() & 1) == 1) {
            mUnk8D0.ClearFlags(1);
        }
        if ((mUnk4C8.GetFlags() & 1) == 1) {
            mUnk4C8.ClearFlags(1);
        }
        return;
    }

    if (mState == 0) {
        ScriptParam param(mUnk9A8);
        ScriptTrigger(&param);
    }
    if (mUnk96C != 0 || (mUnk9AC & 0x80) == 0x80) {
        if (GetCurrentModel() != 0) {
            fn_803ED5D0(GetCurrentModel());
        }
    }
    if (mUnk4C4 != 0) {
        if (GetCurrentModel() != 0) {
            Update(*GetCurrentModel(), 1);
        }
    }
    fn_803F8324();

    if ((mState == 1 && mUnk96C != 0) || (mState == 2 && mUnk96C == 0)) {
        ScriptParam param(mState);
        ScriptTrigger(&param);
    }

    if (mUnk96C != 0) {
        mUnk938 = lbl_807C7060;
        atn::Matrix3x4 rot = atn::EulerMatrix(mRotation);
        mUnk938.fn_801495E8(atn::ScaleMatrix(mScale));
        mUnk938.fn_801495E8(rot);
        mUnk938.SetTranslation(mPosition.x, mPosition.y, mPosition.z);
    }
}

void OnOff::fn_803F8324() {
    if (mUnk8CC != 0) {
        atn::Matrix3x4 mtx = mUnk938;
        atn::Vector3 pos = mtx.GetTranslation();
        mtx.fn_8010F668();
        pos += mUnk974 * mtx;
        mtx.fn_801495E8(atn::EulerMatrix(mUnk980));
        mtx.SetTranslation(pos.x, pos.y, pos.z);
        atn::ColliBoxBound bound;
        bound.mMatrix = mtx;
        bound.mHalfSize = mUnk98C;
        mUnk554.SetBound(bound);
    }
    if (mUnk91C != 0) {
        mUnk8D0.Set(mUnk938.GetTranslation(), mUnk9A4);
    }
    if (mUnk550 != 0) {
        if (mUnk4C4 != 0) {
            mUnk4C8.SetMatrix(mModel.fn_80266154());
        } else {
            mUnk4C8.SetMatrix(mUnk938);
        }
    }
}

void OnOff::Draw() {
    if (mPoint != 0 && mPoint->mUnk7C == 0) {
        return;
    }
    if (Config::instance_->mUnk018 != 0) {
        if (mUnk4C4 != 0) {
            if (mUnk96C != 0 || (mUnk9AC & 1) == 1) {
                if (GetCurrentModel() != 0) {
                    fn_803ED774(GetCurrentModel());
                }
            }
        }
    }
    if (Config::instance_->mDrawCollision != 0) {
        if (mUnk8CC == 0 && mUnk91C == 0 && mUnk550 == 0) {
            atn::DrawHelper::instance_->DrawLineSphere(mPosition, 3.0f, 0.0f, 0xFFFFFF00);
        }
    }
}

bool OnOff::Slot5() {
    if (mModel.IsLoading()) {
        return true;
    }
    if (mUnk4C8.IsLoading()) {
        return true;
    }
    if (mUnk920.IsLoading()) {
        return true;
    }
    if (mUnk92C.IsLoading()) {
        return true;
    }
    if (mUnk968 != 0 && !mUnk968->IsQueriedTask()) {
        return true;
    }
    return false;
}

void OnOff::Slot6() {
    char name[256];
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());

    do {
        char* token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "MODEL") == 0) {
                mModel.LoadRequest(csv.GetNextCell(), 0);
                fn_803EC7A0(&mModel, &csv);
                mUnk4C4 = 1;
            } else if (strcmp(token, "MODEL_LOD") == 0) {
                strcpy(name, csv.GetNextCell());
                float distance = atn::atof(csv.GetNextCell());
                mModel.fn_80092F1C(name, 0, distance);
            } else if (strcmp(token, "MOTION") == 0) {
                strcpy(name, csv.GetNextCell());
                mUnk970 = db::GetMotionIdFromMotionName(csv.GetNextCell());
                mModel.LoadMotion(mUnk970, name);
            }
            if (strcmp(token, "COLLI_OBJECT") == 0) {
                mUnk4C8.LoadRequest(csv.GetNextCell());
                mUnk550 = 1;
            } else if (strcmp(token, "COLLI_BOX") == 0) {
                mUnk974.x = atn::atof(csv.GetNextCell());
                mUnk974.y = atn::atof(csv.GetNextCell());
                mUnk974.z = atn::atof(csv.GetNextCell());
                mUnk980.x = atn::atof(csv.GetNextCell());
                mUnk980.y = atn::atof(csv.GetNextCell());
                mUnk980.z = atn::atof(csv.GetNextCell());
                mUnk98C.x = atn::atof(csv.GetNextCell());
                mUnk98C.y = atn::atof(csv.GetNextCell());
                mUnk98C.z = atn::atof(csv.GetNextCell());
                mUnk8CC = 1;
            } else if (strcmp(token, "COLLI_SPHERE") == 0) {
                mUnk998.x = atn::atof(csv.GetNextCell());
                mUnk998.y = atn::atof(csv.GetNextCell());
                mUnk998.z = atn::atof(csv.GetNextCell());
                mUnk9A4 = atn::atof(csv.GetNextCell());
                mUnk91C = 1;
            } else if (strcmp(token, "EFF") == 0) {
                mUnk920.LoadRequest(csv.GetNextCell());
            } else if (strcmp(token, "EFP") == 0) {
                mUnk92C.LoadRequest(csv.GetNextCell());
            } else if (strcmp(token, "MAP") == 0) {
                mUnk968 = MapTask::SetTask(this, csv.GetNextCell());
                if (mUnk968 != 0) {
                    mUnk968->mUnk0F4 = 1;
                }
            } else if (strcmp(token, "INIT") == 0) {
                strcpy(name, csv.GetNextCell());
                mUnk9A8 = strcmp(name, "ON") == 0 ? STATE_ON : STATE_OFF;
            } else if (strcmp(token, "FLAG") == 0) {
                fn_803F8C98(&csv);
            }
        }
    } while (csv.NextLine());
}

void OnOff::fn_803F8C98(atn::CsvTab* csv) {
    char* token = csv->GetNextCell();
    while (token != 0 && strcmp("", token) != 0) {
        if (strcmp(token, "FORCE_MODEL_ENABLE") == 0) {
            mUnk9AC |= 0x1;
        } else if (strcmp(token, "NO_MOTION_LOOP") == 0) {
            mUnk9AC |= 0x2;
        } else if (strcmp(token, "EFF_CLEAR_IMMEDIATE") == 0) {
            mUnk9AC |= 0x4;
        } else if (strcmp(token, "EFF_NO_OFFSET") == 0) {
            mUnk9AC |= 0x8;
        } else if (strcmp(token, "EFF_PARENT_PLAYER") == 0) {
            mUnk9AC |= 0x10;
        } else if (strcmp(token, "ONOFF_REVERSE_COLLI") == 0) {
            mUnk9AC |= 0x20;
        } else if (strcmp(token, "EFF_REFLECT") == 0) {
            mUnk9AC |= 0x40;
        } else if (strcmp(token, "FORCE_MOTION_ENABLE") == 0) {
            mUnk9AC |= 0x80;
        } else if (strcmp(token, "FORCE_EFF_ENABLE") == 0) {
            mUnk9AC |= 0x100;
        } else if (strcmp(token, "MOTION_RESET") == 0) {
            mUnk9AC |= 0x200;
        }
        token = csv->GetNextCell();
    }
}

int OnOff::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 2:
        fn_803F8F30(1);
        break;
    case 1:
        fn_803F8F30(0);
        break;
    case 3:
        fn_803F8F30(0);
        atn::eff::nbEffGroup(0, 0);
        atn::EffectManager::instance_->PlayEx(&mUnk920, &mPosition, &mRotation, 1.0f);
        break;
    }
    return mState;
}

void OnOff::fn_803F8F30(int on) {
    mUnk96C = on;
    mState = on != 0 ? STATE_ON : STATE_OFF;
    if (mUnk4C4 != 0) {
        if (mUnk96C != 0 || (mUnk9AC & 0x80) == 0x80) {
            if (mModel.GetMotionNum() > 0) {
                int loop = (mUnk9AC & 2) != 2 ? 1 : 0;
                int force = (loop == 0 || (mUnk9AC & 0x200) == 0x200) ? 1 : 0;
                float frame = force != 0 ? 1.0f : 0.0f;
                mModel.SetMotion(0, mUnk970, frame, loop, force, 0.1f, 1);
            }
        }
    }
    int colliOn = mUnk96C;
    if ((mUnk9AC & 0x20) == 0x20) {
        colliOn = colliOn == 0;
    } else if ((mUnk9AC & 1) == 1) {
        colliOn = 1;
    }
    if (mUnk550 != 0) {
        if (colliOn != 0) {
            mUnk4C8.SetFlags(1);
        } else {
            mUnk4C8.ClearFlags(1);
        }
    }
    if (mUnk8CC != 0) {
        if (colliOn != 0) {
            mUnk554.SetFlags(1);
        } else {
            mUnk554.ClearFlags(1);
        }
    }
    if (mUnk91C != 0) {
        if (colliOn != 0) {
            mUnk8D0.SetFlags(1);
        } else {
            mUnk8D0.ClearFlags(1);
        }
    }
    if (mUnk968 != 0) {
        if (mUnk96C != 0) {
            mUnk968->MeltTask();
        } else {
            mUnk968->FreezeTask();
        }
        for (MapPartsBase* part = mUnk968->mParts; part != 0; part = part->GetNext()) {
            if (part->GetType() == 5) {
                if (mUnk96C != 0) {
                    static_cast<MapPartsGimmickLoc*>(part)->Start();
                } else {
                    static_cast<MapPartsGimmickLoc*>(part)->Stop();
                }
            }
        }
    }
    atn::EffectManager::instance_->GroupClear(this, 0, (mUnk9AC & 4) == 0);
    if (mUnk96C != 0 || (mUnk9AC & 0x100) == 0x100) {
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::instance_->SetUnkB8(1);
        if (mId == 5049) {
            atn::EffectManager::instance_->SetUnkB8(7);
        }
        atn::EffectManager::GetInstance()->PlayEx(&mUnk920, -1, 5, &mUnk938, 0, 0, 1.0f, 0, 0, -1, 1);

        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        if ((mUnk9AC & 0x10) == 0x10 && player != 0) {
            atn::EffectManager::instance_->PlayEfp(mUnk92C, player->GetModel(), 1.0f);
        } else if (GetCurrentModel() != 0) {
            atn::EffectManager::instance_->PlayEfp(mUnk92C, GetCurrentModel(), 1.0f);
        } else {
            atn::Vector3 pos(0.0f, 0.0f, 0.0f);
            atn::Vector3 rot(0.0f, 0.0f, 0.0f);
            if ((mUnk9AC & 8) != 8) {
                pos = mPosition;
                rot = mRotation;
            }
            atn::EffectManager::instance_->PlayEfp(mUnk92C, pos, rot, mScale.x);
        }
        if ((mUnk9AC & 0x40) == 0x40) {
            atn::EffectManager::instance_->GroupSetFlag(this, 0, 8);
        }
        atn::EffectManager::instance_->SetUnkB8(0);
    }
}

atn::Model* OnOff::GetCurrentModel() {
    if (mUnk4C4 != 0) {
        return &mModel;
    }
    return 0;
}

bool OnOff::Slot16(const atn::Vector3& position, const atn::Vector3& direction, int arg) {
    return false;
}

void OnOff::Slot17(atn::Task* chara) {}

void OnOff::Slot13(atn::Scene* scene) {
    mModel.SetScene(scene);
}

}  // namespace gmk
