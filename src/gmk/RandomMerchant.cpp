#include "gmk/RandomMerchant.h"
#include "BattleTask.h"
#include "GameTask.h"
#include "GameUI.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "RandomMerchantChara.h"
#include "atn/Csv.h"
#include "atn/ErrorMessage.h"
#include "atn/File.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Database.h"
#include "db/RandomItemTable.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

class MarketTask;

extern "C" {
int fn_804A24C4(const MarketTask* market, int id);
int fn_804A251C(const MarketTask* market, int id);
wchar_t* fn_8068B2A0(int value, wchar_t* text, int radix);
extern MarketTask* lbl_8087F578;
}

namespace gmk {

RandomMerchant* RandomMerchant::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        char buf[256];
        sprintf(buf, "gm060_%03d.gmk", id % 1000);
        if (!atn::FileExist(buf)) {
            id = (id / 1000) * 1000;
        }
        return new (MEMORY_TAG_12, "", "", 0) RandomMerchant(parent, id, no);
    }
    return 0;
}

RandomMerchant::RandomMerchant(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no), mModel(8, 32), mEfp(), mUnk4DC(0), mUnk4EC(0), mUnk4F0(0), mUnk4F4(0),
      mUnk2EB8(0), mUnk2EBC(0), mUnk2EC0(0), mUnk3044(0), mUnk3048(0), mUnk304C(0), mUnk3050(0), mUnk3054(0),
      mUnk3058(0), mUnk305C(0.0f), mUnk3060(0.0f), mUnk3064(0), mMessage(), mSound() {
    mUnkE8 = 6;
    mUnkEC = 2;
}

RandomMerchant::~RandomMerchant() {
    mSound.Stop(0, 0);
}

bool RandomMerchant::Query() {
    if (CheckCommonState() == 0 && IsChildTaskAllQueried()) {
        if (mUnk4EC == 0) {
            Unk4F8* data = mUnk4F8;
            for (int i = 0; i < mUnk4F4; data++, i++) {
                data->mUnk288 = RandomMerchantChara::SetTask(this, data->mUnk00.c_str());
                data->mUnk280 = 239;
                for (int j = 0; j < 3; j++) {
                    data->mUnk288->mModel.LoadMotion(data->mUnk280 + j, data->mUnk100[j].c_str());
                }
                if (data->mUnk284 / 1000 == 10) {
                    data->mUnk28C = GimmickCommon::SetTask(this, data->mUnk284, i);
                    data->mUnk28C->SetTaskPause(1);
                }
            }
            mUnk4EC = 1;
        } else {
            bool ready = true;
            for (int i = 0; i < mUnk4F4; i++) {
                Unk4F8& data = mUnk4F8[i];
                if (data.mUnk288->mModel.IsLoading()) {
                    ready = false;
                    break;
                }
                if (data.mUnk28C != 0 && !data.mUnk28C->IsQueriedTask()) {
                    ready = false;
                    break;
                }
            }
            if (ready) {
                mUnk4DC = 1;
                for (int i = 0; i < mUnk4F4; i++) {
                    mUnk4F8[i].mUnk288->mScale = atn::Vector3(1.0f, 1.0f, 1.0f);
                    mUnk4F8[i].mUnk288->SetTaskPause(0);
                    mUnk4F8[i].mUnk288->fn_801765D8();
                    if (mUnk4F8[i].mUnk28C != 0) {
                        mUnk4F8[i].mUnk28C->SetTaskPause(0);
                        mUnk4F8[i].mUnk28C->FreezeTask();
                    }
                }
                return true;
            }
        }
    }
    return false;
}

void RandomMerchant::Slot8() {
    mState = 1;
    mUnk3048 = mUnk3050;
}

void RandomMerchant::LoopExecute() {
    if (mUnk4DC >= 2) {
        if (mUnk4F8[mUnk4F0].mUnk28C != 0) {
            atn::Vector3 offset(0.0f, 0.0f, -3.0f);
            offset.fn_80011410(atn::EulerMatrix(mRotation));
            mUnk4F8[mUnk4F0].mUnk28C->mPosition = mUnk4F8[mUnk4F0].mUnk288->GetPosition() + offset;
            mUnk4F8[mUnk4F0].mUnk28C->mRotation = mUnk4F8[mUnk4F0].mUnk288->mRotation;
        }
    }

    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 != 0) {
        return;
    }
    if (player == 0 || player->fn_8017C974()) {
        return;
    }
    if (mState == 0) {
        return;
    }

    if (mUnk4DC == 1) {
        for (int i = 0; i < mUnk4F4; i++) {
            if (mUnk4F8[i].mUnk288 != 0 && !mUnk4F8[i].mUnk288->IsFreezeTask()) {
                mUnk4F8[i].mUnk288->fn_801765D8();
            }
            if (mUnk4F8[i].mUnk28C != 0 && !mUnk4F8[i].mUnk28C->IsFreezeTask()) {
                mUnk4F8[i].mUnk28C->FreezeTask();
            }
        }
        if (mUnk3048 <= 0) {
            const MerchantItemTable* table = fn_8021DE88(GameTask::instance_->mSceneNo);
            if (table != 0) {
                int itemId;
                int num;
                int price;
                if (fn_8021DECC(table, &itemId, &num, &price) && itemId > 0) {
                    mUnk2EB8 = itemId;
                    mUnk2EBC = num;
                    mUnk2EC0 = price;
                    if (lbl_8087F578 != 0 && fn_804A24C4(lbl_8087F578, itemId)) {
                        mUnk2EC0 = 0.2f * (mUnk2EBC * fn_804A251C(lbl_8087F578, mUnk2EB8));
                    } else {
                        const db::Item* item = db::GetItem(itemId);
                        if (item != 0) {
                            mUnk2EC0 = 0.2f * (item->mUnkC8 * mUnk2EBC);
                        }
                    }
                }
            } else {
                mUnk3048 = 300;
                return;
            }

            mUnk4F0 = rand() % mUnk4F4;
            atn::static_vector<int, 16> candidates;
            atn::Vector3 playerPos = player->mPosition;
            for (int i = 0; i < mUnk3044; i++) {
                float distSq = (mUnk2EC4[i].mPos - playerPos).GetSquareLength();
                if (mUnk3060 * mUnk3060 < distSq && distSq < mUnk305C * mUnk305C) {
                    candidates.push_back(i);
                }
            }
            if (candidates.size() == 0) {
                mUnk3048 = rand() % (mUnk304C + 1);
                mUnk3054 = mUnk3058;
                return;
            }

            int posIdx = candidates[rand() % candidates.size()];
            mPosition = mUnk2EC4[posIdx].mPos;
            mRotation = mUnk2EC4[posIdx].mRot;
            mUnk4E0.Set(0.0f, 0.0f, 1.0f);
            mUnk4E0.fn_80011410(atn::RotMatrixY(mRotation.y));

            Unk4F8& data = mUnk4F8[mUnk4F0];
            RandomMerchantChara* chara = data.mUnk288;
            chara->mPosition = mPosition;
            chara->mRotation = mRotation;
            chara->mModel.SetUnk34C(1);
            chara->mModel.SetMotion(0, data.mUnk280, 0.0f, 1, 0, 0.1f, 1);
            chara->mModel.SetMotionSpeed(0, 1.0f);
            chara->fn_80176ACC();

            if (data.mUnk28C != 0) {
                data.mUnk28C->MeltTask();
                atn::Vector3 offset(0.0f, 0.0f, -3.0f);
                offset.fn_80011410(atn::EulerMatrix(mRotation));
                data.mUnk28C->SetPosition(chara->GetPosition() + offset);
                data.mUnk28C->mRotation = chara->mRotation;
            }

            mUnk3054 = mUnk3058;
            wchar_t textBuf[256];
            wchar_t itemName[256] = {};
            const db::Item* item = db::GetItem(mUnk2EB8);
            if (item != 0) {
                wcscpy(itemName, item->mName);
            } else {
                char err[256];
                sprintf(err, "cannot found item %d!", mUnk2EB8);
                atn::ErrorMessage::instance_->AddError(err);
            }

            GameMessage* msg = GameTask::instance_->mUnk10D8->fn_803CC6B4(mUnk4F8[mUnk4F0].mUnk290);
            wchar_t numBuf[64] = {};
            wchar_t priceBuf[64] = {};
            fn_8068B2A0(mUnk2EBC, numBuf, 10);
            fn_8068B2A0(mUnk2EC0, priceBuf, 10);
            atn::fn_800DD8A8(textBuf, msg->mText, 3, itemName, numBuf, priceBuf);
            mMessage.mText = textBuf;
            mMessage.mUnk34 = msg->mUnk34;
            mMessage.mUnk30 = msg->mUnk30;
            mMessage.mId = msg->mId;
            mMessage.mUnk0C = msg->mUnk0C;
            GameUI::instance_->fn_803E3BE8(&mMessage, mMessage.mUnk34, 7.5f);

            if (GameTask::instance_ != 0) {
                GameTask::instance_->fn_803750E4(220);
            }
            mState = 1;
            mUnk4DC = 2;
        } else {
            mUnk3048--;
        }
    } else if (mUnk4DC == 2) {
        RandomMerchantChara* chara = mUnk4F8[mUnk4F0].mUnk288;
        chara->mModel.SetUnk34C(1);
        chara->mModel.SetMotion(0, mUnk4F8[mUnk4F0].mUnk280, 0.0f, 1, 0, 0.1f, 1);
        chara->mModel.SetMotionSpeed(0, 1.0f);
        atn::Model* model = &chara->mModel;
        if (mUnk3054 >= 0) {
            mUnk3054--;
            if (mUnk3058 - mUnk3054 > (mUnk3058 * 2) / 3) {
                if (mSound.GetCore() != 0) {
                    mSound.Stop(150, 0);
                }
            }
        } else {
            model->SetUnk34C(1);
            model->SetMotion(0, mUnk4F8[mUnk4F0].mUnk280 + 2, 0.0f, 1, 0, 0.1f, 1);
            chara->mModel.SetMotionSpeed(0, 1.0f);
        }
    } else if (mUnk4DC == 3) {
        RandomMerchantChara* chara = mUnk4F8[mUnk4F0].mUnk288;
        chara->mModel.SetUnk34C(1);
        chara->mModel.SetMotion(0, mUnk4F8[mUnk4F0].mUnk280 + 1, 0.0f, 1, 0, 0.1f, 1);
        chara->mModel.SetMotionSpeed(0, 1.0f);
        if (mState == 1) {
            mUnk4DC = 2;
        }
    } else if (mUnk4DC == 4) {
        RandomMerchantChara* chara = mUnk4F8[mUnk4F0].mUnk288;
        chara->mModel.SetUnk34C(1);
        chara->mModel.SetMotion(0, mUnk4F8[mUnk4F0].mUnk280 + 2, 0.0f, 1, 0, 0.1f, 1);
        chara->mModel.SetMotionSpeed(0, 1.0f);
    }

    if ((mUnk4DC == 2 && mUnk3054 < 0) || mUnk4DC >= 3) {
        atn::Vector3 playerPos = player->mPosition;
        if ((mPosition - playerPos).GetSquareLength() >= mUnk305C * mUnk305C) {
            mUnk4DC = 1;
        }
    }
}

void RandomMerchant::Draw() {
}

bool RandomMerchant::Slot5() {
    return false;
}

void RandomMerchant::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    int charaCount = 0;
    int posCount = 0;
    do {
        char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        if (strcmp(token, "CHARA_SET") == 0) {
            if (charaCount >= 16) {
                continue;
            }
            Unk4F8& data = mUnk4F8[charaCount];
            data.mUnk00 = csv.GetNextCell();
            data.mUnk284 = atoi(csv.GetNextCell());
            for (int i = 0; i < 3; i++) {
                token = csv.GetNextCell();
                if (token[0] != 0) {
                    data.mUnk100[i] = token;
                }
            }
            data.mUnk290 = atoi(csv.GetNextCell());
            data.mUnk294 = atoi(csv.GetNextCell());
            data.mUnk298 = atoi(csv.GetNextCell());
            charaCount++;
        } else if (strcmp(token, "APPEAR_POS") == 0) {
            if (charaCount >= 16) {
                continue;
            }
            float x = atn::atof(csv.GetNextCell());
            float y = atn::atof(csv.GetNextCell());
            float z = atn::atof(csv.GetNextCell());
            mUnk2EC4[posCount].mPos.Set(x, y, z);
            float rx = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
            float ry = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
            float rz = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
            mUnk2EC4[posCount].mRot.Set(rx, ry, rz);
            posCount++;
        } else if (strcmp(token, "APPEAR_BRANK") == 0) {
            mUnk304C = atn::atoi(csv.GetNextCell()) * 30;
        } else if (strcmp(token, "TIME_LIMIT") == 0) {
            mUnk3058 = atn::atoi(csv.GetNextCell()) * 30;
        } else if (strcmp(token, "APPEAR_LENGTH") == 0) {
            mUnk3060 = atn::atof(csv.GetNextCell());
            mUnk305C = atn::atof(csv.GetNextCell());
        } else if (strcmp(token, "FIRST_APPEAR_TIME") == 0) {
            mUnk3050 = atn::atoi(csv.GetNextCell()) * 30;
        }
    } while (csv.NextLine());

    mUnk4F4 = charaCount;
    mUnk3044 = posCount;
    mUnk3048 = mUnk3050;
    if (mUnk304C > 300) {
        mUnk3048 = mUnk3050;
    }
    mUnk3054 = mUnk3058;
}

int RandomMerchant::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 0:
    case 1:
        mUnk4DC = 1;
        break;
    case 2:
        if (mState == 1 && mUnk4DC == 3) {
            Inventory::instance_->fn_8044D6AC(mUnk2EC0);
            Inventory::instance_->fn_804439FC(mUnk2EB8, mUnk2EBC, 0, 0, 0, 1, 1);
            if (BattleTask::instance_ != 0) {
                BattleTask::instance_->fn_801092C8(1, 0, mUnk2EB8, mUnk2EBC);
            }
            GameUI::instance_->fn_803E5E64(mUnk2EB8, mUnk2EBC, 1);
            atn::SE::Play("SE_UICOM_008", 1.0f, 0, -1);
        }
        break;
    }
    mState = param->mState;
    return mState;
}

void RandomMerchant::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

bool RandomMerchant::Slot22() {
    bool result = false;
    if (2 <= mUnk4DC && mUnk4DC <= 4) {
        result = true;
    }
    return result;
}

bool RandomMerchant::Slot16(const atn::Vector3& position, const atn::Vector3& direction, int arg) {
    if (Slot22() && arg == 0) {
        atn::Vector3 diff = mPosition - position;
        float distSq = diff.GetSquareLength();
        if (distSq > 0.0f) {
            diff.fn_800F7FF0();
        }
        if (distSq < 324.0f) {
            return direction.fn_801A03E8(diff) >= 0.5f;
        }
    }
    return false;
}

void RandomMerchant::Slot17(atn::Task* chara) {
    if (mState == 1) {
        if (mUnk4DC == 2) {
            if (mUnk3054 >= 0) {
                RandomMerchantChara* merchant = mUnk4F8[mUnk4F0].mUnk288;
                merchant->mModel.SetUnk34C(1);
                merchant->mModel.SetMotion(0, mUnk4F8[mUnk4F0].mUnk280 + 1, 0.0f, 0, 0, 0.1f, 1);
                merchant->mModel.SetMotionSpeed(0, 1.0f);
                if (GameTask::instance_ != 0) {
                    GameTask::instance_->SetGlobalFlag(mUnk4F8[mUnk4F0].mUnk294, 1, 0);
                }
                if (mSound.GetCore() != 0) {
                    mSound.Stop(15, 0);
                }
                mUnk3064 = 1;
                mUnk4DC = 3;
            } else {
                RandomMerchantChara* merchant = mUnk4F8[mUnk4F0].mUnk288;
                merchant->mModel.SetUnk34C(1);
                merchant->mModel.SetMotion(0, mUnk4F8[mUnk4F0].mUnk280 + 2, 0.0f, 0, 0, 0.1f, 1);
                merchant->mModel.SetMotionSpeed(0, 1.0f);
                if (GameTask::instance_ != 0) {
                    GameTask::instance_->SetGlobalFlag(mUnk4F8[mUnk4F0].mUnk298, 1, 0);
                }
                if (mSound.GetCore() != 0) {
                    mSound.Stop(15, 0);
                }
                mUnk3064 = 0;
                mUnk4DC = 4;
            }
        } else if (mUnk4DC == 3) {
            if (GameTask::instance_ != 0) {
                GameTask::instance_->SetGlobalFlag(mUnk4F8[mUnk4F0].mUnk294, 1, 0);
            }
        } else if (mUnk4DC == 4) {
            if (GameTask::instance_ != 0) {
                GameTask::instance_->SetGlobalFlag(mUnk4F8[mUnk4F0].mUnk298, 1, 0);
            }
        }
    } else {
        if (mUnk4DC == 3) {
            if (GameTask::instance_ != 0) {
                GameTask::instance_->SetGlobalFlag(mUnk4F8[mUnk4F0].mUnk294, 1, 0);
            }
        } else if (mUnk4DC == 4) {
            if (GameTask::instance_ != 0) {
                GameTask::instance_->SetGlobalFlag(mUnk4F8[mUnk4F0].mUnk298, 1, 0);
            }
        }
    }
}

int RandomMerchant::Slot23(int arg) {
    if (arg == 0) {
        return mUnk2EB8;
    }
    if (arg == 1) {
        return mUnk2EC0;
    }
    return 0;
}

}  // namespace gmk
