#include "gmk/TreasureBox.h"

#include <stdlib.h>
#include <string.h>

#include "GameTask.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/SE.h"
#include "db/Item.h"
#include "db/MapTable.h"
#include "db/TreasureBoxParam.h"
#include "db/TreasureTable.h"


namespace gmk {

static const char* const sUnk80886388 = "SE_DGCOM_006";

TreasureBox* TreasureBox::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) TreasureBox(parent, id, no);
    }
    return 0;
}

TreasureBox::~TreasureBox() {}

bool TreasureBox::Query() {
    if (CheckCommonState() == 0 && IsChildTaskAllQueried() && !mUnk560.fn_8044E1BC()) {
        mState = 1;
        return true;
    }
    return false;
}

void TreasureBox::LoopExecute() {
    if (mState == 0) {
        Slot8();
    } else if (mState == 2) {
        ScriptParam param(3);
        if (mLocData != 0) {
            param.mState = 5;
        }
        ScriptTrigger(&param);
        if (GetCurrentModel() != 0) {
            Update(*GetCurrentModel(), 1);
        }
    }
    switch (mState) {
    case 1:
    case 4:
        mUnk560.fn_8044F434();
        break;
    case 3:
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            if (mUnk560.fn_8044E610()) {
                if (mUnk654 != 0) {
                    mUnk560.fn_8044E644();
                } else {
                    mUnk560.fn_8044F2D4();
                }
            } else if (!mUnk560.IsUnkB()) {
                ScriptParam param(4);
                ScriptTrigger(&param);
            }
        }
        break;
    case 5:
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        if (mModel.GetMotion(1) != 0) {
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ScriptParam param(1);
                ScriptTrigger(&param);
            }
        } else {
            if (mModel.GetMotionFrame(0) <= 0.0f) {
                ScriptParam param(1);
                ScriptTrigger(&param);
            }
        }
        break;
    }
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    mColli.SetMatrix(mModel.mUnk008.mMtx);
    if (mState != 6) {
        mColli.SetFlags(1);
    } else {
        mColli.ClearFlags(1);
    }
    if (mState == 3 || mState == 4) {
        mUnk560.fn_8044F434();
    }
}

void TreasureBox::Draw() {
    if (mState != 6) {
        if (GetCurrentModel() != 0) {
            DrawModel(GetCurrentModel());
        }
    }
}

bool TreasureBox::Slot5() {
    bool isLoading = false;
    if (mModel.IsLoading() || mColli.IsLoading() || mEfp.IsLoading()) {
        isLoading = true;
    }
    return isLoading;
}

void TreasureBox::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        const char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        char name[256];
        if (strcmp(token, "MODEL") == 0) {
            mModel.LoadRequest(csv.GetNextCell(), 0);
            ReadModelAttributes(&mModel, &csv);
        } else if (strcmp(token, "MOTION") == 0) {
            strcpy(name, csv.GetNextCell());
            mModel.LoadMotion(db::GetMotionIdFromMotionName(csv.GetNextCell()), name);
        } else if (strcmp(token, "COLLI_OBJECT") == 0) {
            mColli.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "EFP") == 0) {
            mEfp.LoadRequest(csv.GetNextCell());
        }
    } while (csv.NextLine());
}

void TreasureBox::Slot8() {
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    mColli.SetMatrix(mModel.mUnk008.mMtx);
    if (mState != 6) {
        mColli.SetFlags(1);
    } else {
        mColli.ClearFlags(1);
    }
    ScriptParam param(1);
    if (GameTask::instance_ != 0 && mTreasure != 0 && GameTask::instance_->GetGlobalFlag(mTreasure->mFlagNo) > 0) {
        param.mState = 4;
    }
    ScriptTrigger(&param);
}

int TreasureBox::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 0:
        Slot8();
        break;
    case 1:
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        atn::EffectManager::instance_->SetUnkB8(1);
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::instance_->PlayEfp(mEfp, &mModel, 1.0f);
        atn::EffectManager::instance_->SetUnkB8(0);
        if (mModel.GetMotion(2) != 0) {
            mModel.SetMotion(0, 2, 1.0f, 1, 1, 0.1f, 1);
        } else {
            mModel.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
        }
        mModel.SetMotionSpeed(0, 1.0f);
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        break;
    case 3: {
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        mModel.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
        mModel.SetMotionSpeed(0, 1.0f);
        atn::SE::Play(sUnk80886388, mPosition, 1.0f, 0, -1);
        const db::TreasureBoxParam* boxParam = 0;
        const db::Item* item = 0;
        int itemId = 0;
        int num = 0;
        if (mTreasure != 0) {
            boxParam = db::GetTreasureBoxParam(mTreasure->mTreasureBoxId);
        }
        if (boxParam != 0) {
            mUnk55C = boxParam->CalcPatternIndex(
                (Inventory::instance_ != 0 ? Inventory::instance_->GetTreasureBoxItemPatternFlag() : 0) | 1);
            if (mUnk55C >= 0) {
                const TreasureItem& entry = boxParam->mItems[mUnk55C];
                itemId = entry.mItemId;
                num = entry.mNum;
                mUnk654 = ItemSlot::fn_80450B84(mTreasure->mTreasureBoxId, 0, 1);
                if (Inventory::instance_ != 0) {
                    Inventory::instance_->CheckRandomDropItem(itemId, num, 1);
                }
                item = db::GetItem(itemId);
            }
        }
        if (item != 0 && num > 0) {
            int showName = 1;
            if (db::IsWeaponItemId(itemId)) {
                showName = 0;
                int rate = Inventory::instance_->fn_80448F9C(itemId);
                if (rate > rand() % 100) {
                    showName = 1;
                }
            }
            mUnk560.fn_8044E418(mPosition + atn::Vector3(0.0f, 12.0f, 0.0f), 30, 15, item, num, showName,
                                mTreasure != 0 ? mTreasure->mTreasureBoxId : 0);
        }
        break;
    }
    case 4:
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        mModel.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
        mModel.SetMotionFrame(0, mModel.GetMotionEndFrame(0));
        mModel.SetMotionSpeed(0, 1.0f);
        if (GetCurrentModel() != 0) {
            UpdateMotion(GetCurrentModel());
        }
        break;
    case 5:
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        if (mModel.GetMotion(1) != 0) {
            mModel.SetMotion(0, 1, 1.0f, 0, 1, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
        } else {
            mModel.SetMotion(0, 0, 1.0f, 0, 1, 0.1f, 1);
            mModel.SetMotionFrame(0, mModel.GetMotionEndFrame(0));
            mModel.SetMotionSpeed(0, -1.0f);
        }
        break;
    default:
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        break;
    }
    mState = param->mState;
    return mState;
}

void TreasureBox::Slot26(int state) {
    ScriptParam param(1);
    switch (state) {
    case 2:
    case 3:
    case 4:
        param.mState = 4;
        break;
    case 6:
        param.mState = 6;
        break;
    }
    ScriptTrigger(&param);
    if (mStateCommand != 0) {
        mStateCommand->mUnk58 = 1;
    }
}

int TreasureBox::Slot23(int arg) {
    return mUnk55C;
}

void TreasureBox::Slot24(int arg0, int arg1) {
    if (arg0 == 0) {
        mTreasure = db::GetTreasureTable(arg1);
    } else {
        mUnk560.fn_80450778();
    }
}

atn::Model* TreasureBox::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
