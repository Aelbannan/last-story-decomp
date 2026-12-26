#include "gmk/CharaPathMove.h"
#include "Config.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/File.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace gmk {

CharaPathMove* CharaPathMove::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) CharaPathMove(parent, id, no);
    }
    return 0;
}

CharaPathMove::CharaPathMove(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no), mUnkF4(0), mUnkFC(0), mUnk100(0), mUnk104(0.2f), mUnk120(0), mShowPath(0) {
    mState = 0;
    mUnk124.clear();
    mUnk134.clear();
}

CharaPathMove::~CharaPathMove() {
    for (unsigned int i = 0; i < mUnk124.size(); i++) {
        delete mUnk124[i];
    }
    mUnk124.clear();
    mUnk134.clear();
}

bool CharaPathMove::Query() {
    if (CheckCommonState() == 0) {
        for (unsigned int i = 0; i < mUnk124.size(); i++) {
            if (mUnk124[i]->IsLoading()) {
                return false;
            }
        }
        return true;
    }
    return false;
}

void CharaPathMove::Slot8() {
    Slot9();
    ScriptParam param(1);
    ScriptTrigger(&param);
    mUnk100 = rand() % 60;
    mUnk120 = 0;
    if (mUnkF8 == 0) {
        for (int i = 0; i < 1500; i++) {
            if (mUnk120 < (int)mUnk124.size() && mUnk124[mUnk120]->mUnk04 == 0) {
                mUnk100--;
                if (mUnk100 < 0) {
                    mUnk124[mUnk120]->fn_8043E770();
                    mUnk100 = mUnkFC + rand() % 15;
                    mUnk120++;
                    if ((int)mUnk124.size() <= mUnk120) {
                        mUnk120 = 0;
                    }
                }
            }
            for (unsigned int j = 0; j < mUnk124.size(); j++) {
                mUnk124[j]->fn_8043EA64(1);
            }
        }
    }
}

void CharaPathMove::LoopExecute() {
    if (mState == 0) {
        Slot8();
    }
    if (mUnk120 < (int)mUnk124.size() && mUnk124[mUnk120]->mUnk04 == 0) {
        mUnk100--;
        if (mUnk100 < 0) {
            mUnk124[mUnk120]->fn_8043E770();
            mUnk100 = mUnkFC + rand() % 15;
            mUnk120++;
            if ((int)mUnk124.size() <= mUnk120) {
                mUnk120 = 0;
            }
        }
    }
    for (unsigned int i = 0; i < mUnk124.size(); i++) {
        mUnk124[i]->fn_8043EA64(0);
    }
}

void CharaPathMove::Draw() {
    if (mVisible != 0) {
        if (Config::instance_->mUnk074 != 0) {
            fn_803EDCF4();
        }
        if (mShowPath != 0) {
            for (unsigned int i = 0; i < mUnk134.size(); i++) {
                atn::DrawHelper::instance_->fn_80063200(
                    mUnk134[i].x, mUnk134[i].y + 0.2f, mUnk134[i].z,
                    0.0f, 10.0f, 12, 0xFF0000FF);
            }
        }
    }
}

bool CharaPathMove::Slot5() {
    return false;
}

void CharaPathMove::Slot6() {
    mPath.Clear();
    mUnk134.clear();
    mUnk114.clear();
    atn::Vector3 point;
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        if (strcmp(token, "CHARA") == 0) {
            char name[256];
            strcpy(name, csv.GetNextCell());
            if (atn::FileExist(name)) {
                Unk124* entry = new (MEMORY_TAG_12, "", "", 0) Unk124(this);
                entry->mChara = GmkChara::SetTask(this, name);
                entry->mChara->SetTaskPause(1);
                mUnk124.push_back(entry);
            }
        } else if (strcmp(token, "MOTION") == 0) {
            mUnk108 = csv.GetNextCell();
        } else if (strcmp(token, "UPPER_MOTION") == 0) {
            mUnk114.push_back(csv.GetNextCell());
        } else if (strcmp(token, "UPPER_MOTION_INTERVAL") == 0) {
            mUnk194 = atn::atoi(csv.GetNextCell());
        } else if (strcmp(token, "PATH_POINT") == 0) {
            point.x = atn::atof(csv.GetNextCell());
            point.y = atn::atof(csv.GetNextCell());
            point.z = atn::atof(csv.GetNextCell());
            mUnk134.push_back(point);
        } else if (strcmp(token, "MOVE_SPEED") == 0) {
            mUnk104 = atn::atof(csv.GetNextCell());
        } else if (strcmp(token, "PARAM") == 0) {
            mUnkF4 = atn::atoi(csv.GetNextCell());
            mUnkFC = atn::atoi(csv.GetNextCell());
            mUnkF8 = atn::atoi(csv.GetNextCell());
        }
    } while (csv.NextLine());

    mPath.fn_8032AF90(mUnk134);
    for (unsigned int i = 0; i < mUnk124.size(); i++) {
        mUnk124[i]->fn_8043E6B0(mUnk108.c_str(), mUnk114, mUnk104);
    }
}

int CharaPathMove::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    if (mState < 0 || mState > 1) {
        mState = 0;
    }
    return mState;
}

void CharaPathMove::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

bool CharaPathMove::Slot22() {
    return mState == 1;
}

void CharaPathMove::Slot25(atn::MindowsFolder* parent) {
    char name[32];
    MakeNameKey(name);
    atn::MindowsFolder* folder = mFolder.CreateFolder(parent, name);
    folder->AddInt("state", &mState, 0, 99, 1, 0, 0);
    folder->AddVector3("pos", &mPosition, -9999.0f, 9999.0f, 0.25f, 0, 0);
    folder->AddVector3Radian("rot", &mRotation, -(float)M_PI, (float)M_PI, (float)M_PI / 60.0f, 0, 0);
    folder->AddVector3("scl", &mScale, -9999.0f, 9999.0f, 0.25f, 0, 0);
    folder->AddBool("ShowPath", &mShowPath, 0, 0);
}

void CharaPathMove::Unk124::fn_8043E6B0(const char* motionName, const std::vector<Event::String>& upperMotions,
                                        float speed) {
    if (mChara != 0) {
        mChara->mModel.LoadMotion(0x13F, motionName);
        for (unsigned int i = 0; i < upperMotions.size(); i++) {
            mChara->mModel.LoadMotion(0xEF + i, upperMotions[i].c_str());
        }
    }
    mSpeed = speed;
}

void CharaPathMove::Unk124::fn_8043E770() {
    CharaPathMove* owner = mOwner;
    if (owner == 0) {
        return;
    }
    GmkChara* chara = mChara;
    if (chara == 0) {
        return;
    }
    if (owner->mUnk134.size() >= 2) {
        chara->mPosition = owner->mUnk134[0];
        mUnk28++;
        atn::Vector3 dir = owner->mUnk134[1] - owner->mUnk134[0];
        mChara->mRotation = atn::fn_80011034(dir);
    }
    int interval = mOwner->mUnk194;
    mUnk2C = rand() % interval;
    mChara->mModel.SetUnk34C(1);
    mChara->mModel.SetUnk20(0, 1.0f);
    mChara->mModel.SetMotionSpeed(0, 1.0f);
    mChara->mModel.SetMotion(0, 0x13F, 0.0f, 1, 0, 0.1f, 1);
    mUnk04 = 1;
}

void CharaPathMove::Unk124::fn_8043EA64(int arg) {
    CharaPathMove* owner = mOwner;
    if (owner == 0) {
        return;
    }
    if (mUnk04 == 1) {
        if (mChara != 0) {
            if (owner->mUnk134.size() >= 2) {
                atn::Vector3 target = owner->mUnk134[mUnk28];
                atn::Vector3 diff = target - mChara->mPosition;
                atn::Vector3 rot = mChara->mRotation;
                float dist = diff.fn_8000D3A4();
                float targetY = atn::fn_80011034(diff).y;
                float angleDiff = atn::NormalizeAngle(targetY - rot.y);
                if (atn::fn_80011220(angleDiff) > atn::math::DegreeToRadian(2.0f)) {
                    angleDiff = angleDiff > 0.0f ? atn::math::DegreeToRadian(2.0f) : -atn::math::DegreeToRadian(2.0f);
                }
                rot.y += angleDiff;
                mChara->SetRotation(rot);
                atn::Vector3 pos = mChara->mPosition;
                float speed = mSpeed;
                pos += mChara->fn_8014052C() * speed;
                mChara->mPosition = pos;
                if (dist < 10.0f) {
                    mUnk28++;
                    if (mUnk28 >= (int)owner->mUnk134.size()) {
                        mUnk28 = 0;
                        if (mOwner->mUnkF4 == 0) {
                            mUnk04 = 0;
                        }
                    }
                }
            } else {
                mChara->SetPosition(atn::Vector3(0.0f, -1000.0f, 0.0f));
                mChara->SetRotation(lbl_807C7030);
            }
        }
        if (arg == 0 && mOwner->mUnk114.size() != 0) {
            atn::Model& model = mChara->mModel;
            mUnk2C++;
            int interval = mOwner->mUnk194;
            if (mUnk2C >= interval + rand() % 100) {
                mUnk2C = 0;
                model.SetMotion(3, 0xEF + (rand() % mOwner->mUnk114.size()), 0.0f, 0, 0, 0.1f, 1);
            }
            if (model.GetMotionFrame(3) >= model.GetMotionEndFrame(3)) {
                model.ClearMotion(3, 0.0f);
            }
        }
    } else {
        mChara->SetPosition(atn::Vector3(0.0f, -1000.0f, 0.0f));
        mChara->SetRotation(lbl_807C7030);
        mChara->mModel.ClearMotion(3, 0.0f);
        mUnk2C = 0;
    }
}

}  // namespace gmk
