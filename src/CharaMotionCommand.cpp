#include "CharaMotionCommand.h"

#include "Arms.h"
#include "CharaTask.h"
#include "ColliAttrManager.h"
#include "GameTask.h"
#include "MapTask.h"
#include "atn/Crc.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"
#include "db/MotionCommandCommon.h"
#include "db/MotionTable.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "std/basic_string.h"
#include "std/vector.h"

// Words of the columns that set mType and mPlace.
static const char* const sTypeNames[] = {"EFF_ATR", "EFF", "EFP", "EFP_LOOP", "SE_ATR", "SE", "SE_LOOP", "SHAKE"};
static const char* const sPlaceNames[] = {"ALL", "TOWN", "DUNGEON"};

static const unsigned int sLeftFootCrc = atn::crc32("leftfoot");
static const unsigned int sRightFootCrc = atn::crc32("rightfoot");
static const unsigned int sWeaponCrcs[] = {atn::crc32("$weapon")};

// The name is descriptive: index of a name, -1 if there is none.
int FindNameIndex(const char* name, const char* const* names, int num) {  // 0x8011FF78
    for (int i = 0; i < num; i++) {
        if (strcmp(name, names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

namespace atn {

void ReadMotionCommands(MotionCommandData* sub, char* buffer, unsigned int size) {
    Csv csv(buffer, size);
    int no;
    const char* name;
    int num = 0;
    while (csv.NextLine()) {
        if (csv.GetNextCell()[0] == ';') {
            continue;
        }
        if (csv.GetNextCell()[0] == '\0') {
            continue;
        }
        num++;
    }
    sub->mUnk00.resize(num);

    std::vector<std::string> effNames;
    std::vector<std::string> efpNames;
    std::vector<std::string> seNames;
    csv.SetData(buffer, size);
    no = 0;
    while (csv.NextLine()) {
        const char* cell = csv.GetNextCell();
        if (cell[0] == ';') {
            continue;
        }
        int byMotion = ::atoi(cell);
        name = csv.GetNextCell();
        if (name[0] == '\0') {
            continue;
        }
        MotionCommandData::Command& command = sub->mUnk00[no++];
        command.mByMotion = byMotion;
        command.mNameCrc = crc32(name);
        command.mFrame = ::atoi(csv.GetNextCell());
        command.mType = FindNameIndex(csv.GetNextCell(), sTypeNames, 8);
        command.mPlace = FindNameIndex(csv.GetNextCell(), sPlaceNames, 3);
        const char* fileName = csv.GetNextCell();
        switch (command.mType) {
        case MotionCommandData::TYPE_EFF:
            command.mIndex = effNames.size();
            effNames.push_back(std::string(fileName));
            break;
        case MotionCommandData::TYPE_EFP:
        case MotionCommandData::TYPE_EFP_LOOP:
            command.mIndex = efpNames.size();
            efpNames.push_back(std::string(fileName));
            break;
        case MotionCommandData::TYPE_EFF_ATR:
        case MotionCommandData::TYPE_SE_ATR:
        case MotionCommandData::TYPE_SE:
        case MotionCommandData::TYPE_SE_LOOP:
            command.mIndex = seNames.size();
            seNames.push_back(std::string(fileName));
            break;
        case MotionCommandData::TYPE_SHAKE:
            command.mIndex = 0;
            break;
        default:
            command.mIndex = -1;
            break;
        }
        command.mOffset.x = atn::atof(csv.GetNextCell());
        command.mOffset.y = atn::atof(csv.GetNextCell());
        command.mOffset.z = atn::atof(csv.GetNextCell());
        command.mScale = atn::atof(csv.GetNextCell());
        command.mUseNode = ::atoi(csv.GetNextCell());
        command.mNodeCrc = crc32(csv.GetNextCell());
        command.mUnk30 = atn::atoi(csv.GetNextCell());
    }

    if (!effNames.empty()) {
        sub->mEffs.resize(effNames.size());
        for (unsigned int i = 0; i < effNames.size(); i++) {
            sub->mEffs[i].LoadRequest(effNames[i].c_str());
        }
    }
    if (!efpNames.empty()) {
        sub->mEfps.resize(efpNames.size());
        for (unsigned int i = 0; i < efpNames.size(); i++) {
            sub->mEfps[i].LoadRequest(efpNames[i].c_str());
        }
    }
    if (!seNames.empty()) {
        sub->mSeNames.resize(seNames.size());
        for (unsigned int i = 0; i < seNames.size(); i++) {
            sub->mSeNames[i] = seNames[i].c_str();
        }
    }
}

}  // namespace atn

CharaMotionCommand::CharaMotionCommand()
    : mUnk00(0), mUnk0C(0), mUnk10(1), mUnk11(1), mUnk12(1), mUnk20(0), mUnk24(0), mUnk2C(0), mUnk30(0) {
}

CharaMotionCommand::~CharaMotionCommand() {
}

void CharaMotionCommand::LoadRequest(const char* name) {
    mUnk14.LoadRequest(name);
}

int CharaMotionCommand::IsLoading() {
    if (!mUnk14.IsLoading()) {
        mUnk20 = mUnk14.fn_80476CE4();
        return 0;
    }
    return 1;
}

void CharaMotionCommand::fn_80121114(CharaTask* owner) {
    mUnk00 = owner;
}

void CharaMotionCommand::fn_8012111C() {
    if (!mUnk10) {
        return;
    }
    const atn::Model* model = mUnk00->GetModel();
    int setNum = model->GetActiveSetNum();
    mUnk08 = 0;
    if (setNum > 1) {
        float weight = 0.0f;
        for (int i = 0; i < setNum; i++) {
            if (model->GetMotionWeight(i) > weight) {
                weight = model->GetMotionWeight(i);
                mUnk08 = i;
            }
        }
    }
    int motionNo = model->GetMotionNo(mUnk08);
    if (motionNo != mUnk04) {
        fn_80121E14(0);
        mUnk04 = motionNo;
    }
    if (mUnk00->mType == 0 && atn::SoundManager::instance_ != 0) {
        atn::SoundManager::instance_->mRefuseSilent = 0;
    }
    const atn::Motion* motion = model->mMotionSets[mUnk08].mMotion;
    if (motion != 0) {
        unsigned int crc = motion->mHandle.GetNameCrc();
        if (mUnk30 != crc || mUnk04 == 88 || mUnk12) {
            int found = 0;
            int played = fn_8012133C(mUnk20, &found);
            if (db::MotionCommandCommon::instance_ != 0 && played == 0) {
                fn_8012133C(db::MotionCommandCommon::instance_->GetData(), &found);
            }
            mUnk30 = crc;
            mUnk12 = found != 0;
        }
    }
    if (mUnk00->mType == 0 && atn::SoundManager::instance_ != 0) {
        atn::SoundManager::instance_->mRefuseSilent = 1;
    }
    if (mUnk28.GetCore() != 0 && mUnk2C != 0) {
        mUnk28.SetPosition(mUnk2C->GetTranslation());
    }
}

// Number of the weapon that a node name stands for, -1 if it is a node of the character. The name is descriptive.
static inline int GetWeaponNo(unsigned int nodeCrc) {
    for (unsigned int i = 0; i < sizeof(sWeaponCrcs) / sizeof(sWeaponCrcs[0]); i++) {
        if (nodeCrc == sWeaponCrcs[i]) {
            return i;
        }
    }
    return -1;
}

int CharaMotionCommand::fn_8012133C(const atn::MotionCommandData* data, int* found) {
    if (data == 0 || data->mUnk00.empty()) {
        return 0;
    }
    atn::Model* model = mUnk00->GetModel();
    if (model->mMotionSets[mUnk08].mMotion == 0) {
        return 0;
    }
    unsigned int fileCrc = model->mMotionSets[mUnk08].mMotion->mHandle.GetNameCrc();
    unsigned int motionCrc = atn::crc32(db::GetMotionNameFromMotionId(mUnk04));
    float frame = model->GetMotionFrame(mUnk08);
    float endFrame = model->GetMotionEndFrame(mUnk08);
    float step = model->GetMotionSpeed(mUnk08) * atn::RenderConfig::instance_->GetFrameStep();
    bool isLoop = model->mMotionSets[mUnk08].mLoop;
    int motionNo = mUnk04;
    if (motionNo == 88) {
        // Only this motion is followed while it runs backwards.
        if (step < 0.0f) {
            step = fabsf(step);
            frame -= step;
        }
        if (step <= 0.0001f) {
            return 0;
        }
    } else if (step <= 0.0f) {
        return 0;
    }

    int place = atn::MotionCommandData::PLACE_ALL;
    int isMap18 = 0;
    if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
        MapTask* map = GameTask::instance_->GetCurrentMap();
        switch (map->GetMapType()) {
        case 1:
            place = atn::MotionCommandData::PLACE_TOWN;
            break;
        case 2:
        case 3:
        case 4:
            place = atn::MotionCommandData::PLACE_DUNGEON;
            if (map->GetMapId() == 18) {
                isMap18 = 1;
            }
            break;
        }
    }

    int played = 0;
    for (unsigned int i = 0; i < data->mUnk00.size(); i++) {
        const atn::MotionCommandData::Command& command = data->mUnk00[i];
        if (command.mByMotion == 0) {
            if (fileCrc != command.mNameCrc) {
                continue;
            }
        } else if (motionCrc != command.mNameCrc) {
            continue;
        }
        *found = 1;
        if (command.mPlace != atn::MotionCommandData::PLACE_ALL && place != atn::MotionCommandData::PLACE_ALL &&
            command.mPlace != place) {
            continue;
        }
        // Is the frame reached now, also after the end of a loop.
        if (fabsf(frame - command.mFrame) < FLT_EPSILON ||
            (frame < command.mFrame && frame + step > command.mFrame && (!isLoop || frame + step < endFrame)) ||
            (frame >= 0.0f && frame - step < 0.0f && (endFrame + (frame - step) < command.mFrame || command.mFrame < frame))) {
            switch (command.mType) {
            case atn::MotionCommandData::TYPE_EFF_ATR:
                ColliAttrManager::instance_->PlayEffByName(data->mSeNames[command.mIndex].c_str(), mUnk00, command.mUseNode,
                                                           command.mNodeCrc, command.mOffset);
                played = 1;
                break;
            case atn::MotionCommandData::TYPE_EFF:
                atn::eff::nbEffGroup(this, mUnk04);
                if (command.mUseNode != 0) {
                    const atn::Matrix3x4* matrix = model->GetNodeMatrixByCrc(command.mNodeCrc);
                    if (matrix != 0) {
                        atn::EffectManager::GetInstance()->PlayEx(&data->mEffs[command.mIndex], -1, 5, matrix, &command.mOffset, 0,
                                                              command.mScale, 0, 0, -1, 1);
                    }
                } else {
                    atn::Vector3 position = mUnk00->mPosition + command.mOffset;
                    atn::Vector3 rotation = mUnk00->mRotation;
                    atn::EffectManager::GetInstance()->PlayEx(&data->mEffs[command.mIndex], -1, 0, 0, &position, &rotation,
                                                          command.mScale, 0, 0, -1, 1);
                }
                played = 1;
                break;
            case atn::MotionCommandData::TYPE_EFP:
            case atn::MotionCommandData::TYPE_EFP_LOOP:
                if (command.mType == atn::MotionCommandData::TYPE_EFP_LOOP && mUnk24 != 0) {
                    break;
                }
                if (command.mType == atn::MotionCommandData::TYPE_EFP_LOOP) {
                    atn::EffectManager::instance_->SetKind(2);
                }
                if ((command.mUnk30 & 1) == 1) {
                    atn::EffectManager::instance_->fn_8031564C(1);
                } else if ((command.mUnk30 & 2) == 2) {
                    atn::EffectManager::instance_->fn_8031564C(1);
                    atn::EffectManager::instance_->mDirector.mUnk7C = 1;
                }
                atn::eff::nbEffGroup(&data->mEfps[command.mIndex], mUnk04);
                if (command.mUseNode != 0) {
                    atn::Vector3 rotation(0.0f, 0.0f, 0.0f);
                    const atn::ModelBase* target;
                    if (GetWeaponNo(command.mNodeCrc) == 0) {
                        target = mUnk00->mMainArms != 0 ? &mUnk00->mMainArms->mModel : 0;
                    } else {
                        target = mUnk00->GetModel();
                    }
                    if (target != 0) {
                        atn::EffectManager::instance_->PlayEfp(data->mEfps[command.mIndex], target, command.mOffset, rotation,
                                                               command.mScale);
                    }
                } else {
                    atn::Vector3 position =
                        mUnk00->mPosition + command.mOffset * atn::RotMatrixY(mUnk00->mRotation.y);
                    atn::Vector3 rotation = mUnk00->mRotation;
                    atn::EffectManager::instance_->PlayEfp(data->mEfps[command.mIndex], position, rotation, command.mScale);
                }
                if ((command.mUnk30 & 1) == 1) {
                    atn::EffectManager::instance_->fn_8031564C(0);
                } else if ((command.mUnk30 & 2) == 2) {
                    atn::EffectManager::instance_->fn_8031564C(0);
                    atn::EffectManager::instance_->mDirector.mUnk7C = 0;
                }
                if (command.mType == atn::MotionCommandData::TYPE_EFP_LOOP) {
                    atn::EffectManager::instance_->SetKind(0);
                    mUnk24 = &data->mEfps[command.mIndex];
                }
                played = 1;
                break;
            case atn::MotionCommandData::TYPE_SE_ATR:
                if (mUnk11) {
                    float volume = 1.0f;
                    if (mUnk00->mCtrlMode != 8) {
                        if (mUnk00->IsUnkF()) {
                            volume = 0.0f;
                        } else if (mUnk00->mType == 3 || (mUnk00->mType == 2 && mUnk00->mBoss != 1)) {
                            volume = 0.7f;
                        }
                    }
                    volume *= command.mScale;
                    if (volume > 0.1f && step <= 5.0f) {
                        int side = 1;
                        if (command.mNodeCrc == sRightFootCrc) {
                            side = 2;
                        }
                        ColliAttrManager::instance_->PlaySe(data->mSeNames[command.mIndex].c_str(), mUnk00, command.mUseNode,
                                                            command.mNodeCrc, command.mOffset, side, volume);
                    }
                }
                played = 1;
                break;
            case atn::MotionCommandData::TYPE_SE:
            case atn::MotionCommandData::TYPE_SE_LOOP:
                if (mUnk11 && (command.mType != atn::MotionCommandData::TYPE_SE_LOOP || mUnk28.GetCore() == 0)) {
                    const atn::Matrix3x4* matrix = 0;
                    atn::SoundHandle handle;
                    if (step <= 5.0f) {
                        const char* name = data->mSeNames[command.mIndex].c_str();
                        if (isMap18 && 85 <= mUnk04 && mUnk04 <= 90) {
                            if (strncmp(name, "SE_ATTR100_L", 12) == 0) {
                                name = "SE_ATTR102_L";
                            } else if (strncmp(name, "SE_ATTR100_R", 12) == 0) {
                                name = "SE_ATTR102_R";
                            }
                        }
                        if (command.mUseNode != 0) {
                            matrix = model->GetNodeMatrixByCrc(command.mNodeCrc);
                            if (matrix != 0) {
                                handle = atn::SE::Play(name, matrix->GetTranslation(), command.mScale, 0, -1);
                            }
                        } else {
                            atn::Vector3 offset = command.mOffset * atn::RotMatrixY(mUnk00->mRotation.y);
                            handle = atn::SE::Play(name, mUnk00->mPosition + offset, command.mScale, 0, -1);
                        }
                    }
                    if (command.mUnk30 != 0) {
                        handle.SetSound3d(command.mUnk30, 1);
                    }
                    if (command.mType == atn::MotionCommandData::TYPE_SE_LOOP) {
                        mUnk28 = handle;
                        mUnk2C = matrix;
                    }
                    played = 1;
                }
                break;
            case atn::MotionCommandData::TYPE_SHAKE:
                if (GameTask::instance_ != 0) {
                    GameTask::instance_->SetShake(command.mOffset.z, command.mOffset.x, command.mOffset.y);
                }
                played = 1;
                break;
            }
        }
    }
    return played;
}

void CharaMotionCommand::fn_80121E14(int atOnce) {
    if (mUnk24 != 0) {
        if (atn::EffectManager::instance_ != 0) {
            atn::EffectManager::instance_->GroupClear(mUnk24, mUnk04, atOnce == 0);
        }
        mUnk24 = 0;
    }
    if (mUnk28.GetCore() != 0) {
        mUnk28.Stop(atOnce ? 0 : 15, 0);
        mUnk2C = 0;
    }
}
