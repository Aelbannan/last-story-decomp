#include "GimmickCommon.h"

#include "Config.h"
#include "GimmickManager.h"
#include "TownTask.h"
#include "atn/MathConstant.h"
#include "atn/Crc.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/LocatorFile.h"
#include "atn/Material.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderManager.h"
#include "atn/StringUtil.h"
#include "atn/Texture.h"
#include "gmk/ArenaFloor.h"
#include "gmk/AttractHatePoint.h"
#include "gmk/Augur.h"
#include "gmk/AutomaticDoor.h"
#include "gmk/Banana.h"
#include "gmk/Bat.h"
#include "gmk/Brazier.h"
#include "gmk/BulletPoint.h"
#include "gmk/Cannon.h"
#include "gmk/Cannonball.h"
#include "gmk/Chain.h"
#include "gmk/CharaLight.h"
#include "gmk/CharaObj.h"
#include "gmk/CharaPathMove.h"
#include "gmk/ChickenManager.h"
#include "gmk/Coffin.h"
#include "gmk/Courtyard.h"
#include "gmk/DoorSeal.h"
#include "gmk/DropItem.h"
#include "gmk/FallingTower.h"
#include "gmk/Fireworks.h"
#include "gmk/FlamingArrow.h"
#include "gmk/FloatingBox.h"
#include "gmk/FlyObjManager.h"
#include "gmk/FragileObject.h"
#include "gmk/HealPoint.h"
#include "gmk/InteractionSpot.h"
#include "gmk/Item.h"
#include "gmk/LandMine.h"
#include "gmk/Leaf.h"
#include "gmk/Lemon.h"
#include "gmk/LemonBucket.h"
#include "gmk/LottaSummon.h"
#include "gmk/MapLift.h"
#include "gmk/MeetingSpot.h"
#include "gmk/ModelAnimeRow.h"
#include "gmk/MotionObject.h"
#include "gmk/Ocean.h"
#include "gmk/OnOff.h"
#include "gmk/OpenBoard.h"
#include "gmk/PassBoard.h"
#include "gmk/PigeonManager.h"
#include "gmk/PlayEffect.h"
#include "gmk/RainDrops.h"
#include "gmk/RandomItem.h"
#include "gmk/RandomMerchant.h"
#include "gmk/ReinforcePoint.h"
#include "gmk/RoomLight.h"
#include "gmk/RotaryRoom.h"
#include "gmk/SavePoint.h"
#include "gmk/ShakeCamera.h"
#include "gmk/SkeltonsMirror.h"
#include "gmk/SparkCube.h"
#include "gmk/SwingObject.h"
#include "gmk/TodomeCountUp.h"
#include "gmk/Trap.h"
#include "gmk/TreasureBox.h"
#include "gmk/WaitObject.h"
#include "gmk/WaterLevel.h"
#include "gmk/WindyItem.h"
#include "gs/GimmickPoint.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace gmk {

void MaterialAlphaRow::ReadRow(atn::CsvTab* csv, atn::Model* model) {
    mMaterial = model->FindMaterial(csv->GetNextCell());
    if (mMaterial != 0) {
        mStart = atoi(csv->GetNextCell());
        mDuration = atoi(csv->GetNextCell());
        mStartAlpha = atn::fn_8000DD14(mMaterial->GetMatColor()).a;
        mEndAlpha = atn::atof(csv->GetNextCell());
        mPixelMode = mMaterial->mMode;
    }
}

void MaterialAlphaRow::SetMaterial(atn::Model* model, const char* name, int start, int duration, float alpha) {
    mMaterial = model->FindMaterial(name);
    if (mMaterial != 0) {
        mStart = start;
        mDuration = duration;
        mStartAlpha = atn::fn_8000DD14(mMaterial->GetMatColor()).a;
        mEndAlpha = alpha;
        mPixelMode = mMaterial->mMode;
    }
}

void MaterialAlphaRow::Update(atn::Model* model) {
    if (mMaterial != 0) {
        float frame = model->GetMotionFrame(0);
        float rate;
        if (mDuration > 0) {
            rate = (frame - mStart) / mDuration;
        } else {
            rate = frame < mStart ? 0.0f : 1.0f;
        }
        rate = MIN(MAX(rate, 0.0f), 1.0f);
        if (mIsInverse != 0) {
            rate = 1.0f - rate;
        }
        float alpha = mStartAlpha + (mEndAlpha - mStartAlpha) * rate;
        atn::Color color = atn::fn_8000DD14(mMaterial->GetMatColor());
        color.a = alpha;
        mMaterial->SetMatColor(atn::ToGXColor(color));
        if (rate > 0.0f) {
            mMaterial->SetPixelMode(3);
            model->SetAttribute(atn::ModelBase::ATTRIBUTE_10);
        } else {
            mMaterial->SetPixelMode(mPixelMode);
            model->ClearAttribute(atn::ModelBase::ATTRIBUTE_10);
        }
    }
}

// The caller passes the model as well (0x803F35CC), it is not used.
void NodeVisibleRow::ReadRow(atn::CsvTab* csv, atn::Model* model) {
    mNodeCrc = atn::crc32(csv->GetNextCell());
    mStart = atoi(csv->GetNextCell());
}

void NodeVisibleRow::Update(atn::Model* model) {
    if (mNodeCrc != 0) {
        model->SetNodeTreeVisibleCrc(mNodeCrc, model->GetMotionFrame(0) <= mStart, 1, 0);
    }
}

}  // namespace gmk

GimmickCommon* GimmickCommon::SetTask(atn::Task* parent, int id, int no) {
    GimmickCommon* gimmick = 0;
    int kind = id / 1000;
    if (kind == 0) {
        kind = id;
        id *= 1000;
    }
    switch (kind) {
    case 1:
        gimmick = gmk::FragileObject::SetTask(parent, id, no);
        break;
    case 2:
        gimmick = gmk::AutomaticDoor::SetTask(parent, id, no);
        break;
    case 4:
        gimmick = gmk::PlayEffect::SetTask(parent, id, no);
        break;
    case 5:
        gimmick = gmk::OnOff::SetTask(parent, id, no);
        break;
    case 10:
        gimmick = gmk::SwingObject::SetTask(parent, id, no);
        break;
    case 11:
        gimmick = gmk::Leaf::SetTask(parent, id, no);
        break;
    case 16:
        gimmick = gmk::Brazier::SetTask(parent, id, no);
        break;
    case 17:
        gimmick = gmk::Cannon::SetTask(parent, id, no);
        break;
    case 18:
        gimmick = gmk::DropItem::SetTask(parent, id, no);
        break;
    case 19:
        gimmick = gmk::SwingObject::SetTask(parent, id, no);
        break;
    case 21:
        gimmick = gmk::TreasureBox::SetTask(parent, id, no);
        break;
    case 22:
        gimmick = gmk::HealPoint::SetTask(parent, id, no);
        break;
    case 24:
        gimmick = gmk::FallingTower::SetTask(parent, id, no);
        break;
    case 28:
        gimmick = gmk::MotionObject::SetTask(parent, id, no);
        break;
    case 33:
        gimmick = gmk::Ocean::SetTask(parent, id, no);
        break;
    case 34:
        gimmick = gmk::WaitObject::SetTask(parent, id, no);
        break;
    case 36:
        gimmick = gmk::Courtyard::SetTask(parent, id, no);
        break;
    case 37:
        gimmick = gmk::Fireworks::SetTask(parent, id, no);
        break;
    case 38:
        gimmick = gmk::ArenaFloor::SetTask(parent, id, no);
        break;
    case 40:
        gimmick = gmk::RoomLight::SetTask(parent, id, no);
        break;
    case 45:
        gimmick = gmk::DoorSeal::SetTask(parent, id, no);
        break;
    case 46:
        gimmick = gmk::RotaryRoom::SetTask(parent, id, no);
        break;
    case 48:
        gimmick = gmk::SparkCube::SetTask(parent, id, no);
        break;
    case 52:
        gimmick = gmk::RainDrops::SetTask(parent, id, no);
        break;
    case 53:
        gimmick = gmk::OpenBoard::SetTask(parent, id, no);
        break;
    case 54:
        gimmick = gmk::FloatingBox::SetTask(parent, id, no);
        break;
    case 55:
        gimmick = gmk::CharaObj::SetTask(parent, id, no);
        break;
    case 56:
        gimmick = gmk::PassBoard::SetTask(parent, id, no);
        break;
    case 57:
        gimmick = gmk::WaterLevel::SetTask(parent, id, no);
        break;
    case 60:
        gimmick = gmk::RandomMerchant::SetTask(parent, id, no);
        break;
    case 61:
        gimmick = gmk::RandomItem::SetTask(parent, id, no);
        break;
    case 63:
        gimmick = gmk::SavePoint::SetTask(parent, id, no);
        break;
    case 64:
        gimmick = gmk::WindyItem::SetTask(parent, id, no);
        break;
    case 65:
        gimmick = gmk::LottaSummon::SetTask(parent, id, no);
        break;
    case 67:
        gimmick = gmk::CharaPathMove::SetTask(parent, id, no);
        break;
    }
    return gimmick;
}

GimmickCommon* GimmickCommon::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    GimmickCommon* gimmick = 0;
    int kind = point->mGimmickId / 1000;
    if (kind == 0) {
        kind = point->mGimmickId;
    }
    switch (kind) {
    case 5:
        gimmick = gmk::OnOff::SetTask(parent, point);
        break;
    case 6:
        gimmick = gmk::ReinforcePoint::SetTask(parent, point);
        break;
    case 7:
        gimmick = gmk::Cannonball::SetTask(parent, point);
        break;
    case 8:
        gimmick = gmk::Item::SetTask(parent, point);
        break;
    case 9:
        gimmick = gmk::MeetingSpot::SetTask(parent, point);
        break;
    case 10:
        gimmick = gmk::SwingObject::SetTask(parent, point);
        break;
    case 13:
        gimmick = gmk::Bat::SetTask(parent, point);
        break;
    case 14:
        gimmick = gmk::PigeonManager::SetTask(parent, point);
        break;
    case 15:
        gimmick = gmk::PigeonManager::SetTask(parent, point);
        break;
    case 16:
        gimmick = gmk::Brazier::SetTask(parent, point);
        break;
    case 20:
        gimmick = gmk::ChickenManager::SetTask(parent, point);
        break;
    case 22:
        gimmick = gmk::HealPoint::SetTask(parent, point);
        break;
    case 26:
        gimmick = gmk::Trap::SetTask(parent, point);
        break;
    case 27:
        gimmick = gmk::Coffin::SetTask(parent, point);
        break;
    case 29:
        gimmick = gmk::SkeltonsMirror::SetTask(parent, point);
        break;
    case 30:
        gimmick = gmk::Lemon::SetTask(parent, point);
        break;
    case 31:
        gimmick = gmk::Banana::SetTask(parent, point);
        break;
    case 32:
        gimmick = gmk::FlamingArrow::SetTask(parent, point);
        break;
    case 34:
        gimmick = gmk::WaitObject::SetTask(parent, point);
        break;
    case 35:
        gimmick = gmk::BulletPoint::SetTask(parent, point);
        break;
    case 39:
        gimmick = gmk::Augur::SetTask(parent, point);
        break;
    case 41:
        gimmick = gmk::LandMine::SetTask(parent, point);
        break;
    case 42:
        gimmick = gmk::ShakeCamera::SetTask(parent, point);
        break;
    case 43:
        gimmick = gmk::AttractHatePoint::SetTask(parent, point);
        break;
    case 44:
        gimmick = gmk::CharaLight::SetTask(parent, point);
        break;
    case 49:
        gimmick = gmk::FlyObjManager::SetTask(parent, point);
        break;
    case 50:
        gimmick = gmk::InteractionSpot::SetTask(parent, point);
        break;
    case 51:
        gimmick = gmk::MapLift::SetTask(parent, point);
        break;
    case 58:
        gimmick = gmk::TodomeCountUp::SetTask(parent, point);
        break;
    case 59:
        gimmick = gmk::LemonBucket::SetTask(parent, point);
        break;
    case 63:
        gimmick = gmk::SavePoint::SetTask(parent, point);
        break;
    case 65:
        gimmick = gmk::LottaSummon::SetTask(parent, point);
        break;
    case 66:
        gimmick = gmk::Chain::SetTask(parent, point);
        break;
    }
    return gimmick;
}

GimmickCommon::GimmickCommon(atn::Task* parent, int id, int no)
    : atn::Task(parent),
      mId(id),
      mNo(no),
      mKind(id / 1000),
      mState(0),
      mLocData(0),
      mNext(0),
      mLoadState(0),
      mPosition(0.0f, 0.0f, 0.0f),
      mRotation(0.0f, 0.0f, 0.0f),
      mRotOffset(0.0f, 0.0f, 0.0f),
      mScale(1.0f, 1.0f, 1.0f),
      mVisible(1),
      mWasFrozen(0),
      mReflect(0),
      mLightMap(0),
      mLocator(0),
      mStateCommand(0),
      mHelpAction(-1),
      mHelpGimmickAction(-1) {
    if (mId < 1000) {
        mKind = mId;
        mId *= 1000;
    }
    if (GimmickManager::instance_ != 0) {
        GimmickManager::instance_->AddGimmick(this);
    }
}

GimmickCommon::~GimmickCommon() {
    if (GimmickManager::instance_ != 0) {
        GimmickManager::instance_->RemoveGimmick(this);
    }
}

void GimmickCommon::MakeNameKey(char* buf) {
    sprintf(buf, "gm%03d_%03d_%04d\0", mId / 1000, mId % 1000, mNo);
}

void GimmickCommon::ReadModelAttributes(atn::ModelBase* model, atn::CsvTab* csv) {
    const char* cell = csv->GetNextCell();
    while (cell != 0 && strcmp("", cell) != 0) {
        if (strcmp(cell, "REFLECT") == 0) {
            mReflect = 1;
        } else if (strcmp(cell, "REFRACT") == 0) {
            model->SetAttribute(atn::ModelBase::ATTRIBUTE_REFRACT | atn::ModelBase::ATTRIBUTE_FORCE_REFLECT);
        } else if (strcmp(cell, "SHADOW_CASTER") == 0) {
            model->SetAttribute(atn::ModelBase::ATTRIBUTE_SHADOW_CASTER);
        } else if (strcmp(cell, "SHADOW_CASTER_OFF") == 0) {
            model->ClearAttribute(atn::ModelBase::ATTRIBUTE_SHADOW_CASTER);
        } else if (strcmp(cell, "SHADOW_RECEIVER") == 0) {
            model->SetAttribute(8);
        } else if (strcmp(cell, "SHADOW_RECEIVER_OFF") == 0) {
            model->ClearAttribute(atn::ModelBase::ATTRIBUTE_SHADOW_RECEIVER);
        } else if (strcmp(cell, "CLOUDMAP") == 0) {
            model->SetAttribute(0x100000);
        }
        cell = csv->GetNextCell();
    }
    if (mReflect != 0) {
        model->SetAttribute(atn::ModelBase::ATTRIBUTE_REFLECT | atn::ModelBase::ATTRIBUTE_FORCE_REFLECT);
    }
}

int GimmickCommon::CheckCommonState() {
    int isLoading = 0;
    switch (mLoadState) {
    case 0: {
        char name[256];
        sprintf(name, "/database/gimmick/gm%03d_%03d.gmk\0", mId / 1000, mId % 1000);
        mLoadState = 1;
        mFile.LoadRequest(name);
        isLoading = 1;
        break;
    }
    case 1:
        if (mFile.IsLoading()) {
            isLoading = 1;
        }
        if (!isLoading) {
            if (mFile.GetState() == 3) {
                ParseFile();
                mMotionCommand.ParseFile(mFile.GetBuffer(), mFile.GetSize());
                switch (mKind) {
                case 1:
                case 2:
                case 4:
                case 5:
                case 16:
                case 17:
                case 21:
                case 24:
                case 27:
                case 28:
                case 34:
                case 36:
                case 38:
                case 45:
                case 46:
                case 48:
                case 51:
                case 63:
                    mStateCommand = GimmickStateCommand::SetTask(this);
                    break;
                }
                if (mStateCommand != 0) {
                    mStateCommand->SetTaskPause(1);
                }
                mLoadState = 2;
            } else {
                mLoadState = 3;
            }
        }
        // no break
    case 2:
        if (IsLoadingResource()) {
            isLoading = 1;
        }
        if (mMotionCommand.IsLoading()) {
            isLoading = 1;
        }
        if (mStateCommand != 0 && !mStateCommand->IsQueriedTask()) {
            isLoading = 1;
        }
        if (!isLoading) {
            ParseFileAfterLoad();
            mLoadState = 3;
            if (GimmickManager::instance_ != 0 && Config::instance_->mEnableMindows != 0 && TownTask::instance_ == 0) {
                SetMindows(GimmickManager::instance_->GetMindowsFolder(mKind));
            }
            if (mStateCommand != 0) {
                mStateCommand->SetTaskPause(0);
            }
        }
        break;
    }
    return isLoading;
}

bool GimmickCommon::IsLoadingResource() {
    return false;
}

void GimmickCommon::ClearCommands() {
    mMotionCommand.Stop(1);
    if (mStateCommand != 0) {
        mStateCommand->StopSounds(1);
    }
}

void GimmickCommon::ParseFile() {
}

void GimmickCommon::ParseFileAfterLoad() {
}

void GimmickCommon::UpdateModelBase(atn::ModelBase& model, int calcMatrix) {
    model.UpdateLod();
    atn::Matrix3x4 matrix;
    matrix = MTX34_IDENTITY;
    atn::Matrix3x4 rotation = atn::EulerMatrix(mRotation);
    matrix.PreMultiply(atn::ScaleMatrix(mScale));
    matrix.PreMultiply(rotation);
    matrix.PreMultiply(atn::EulerMatrix(mRotOffset));
    matrix.SetTranslation(mPosition.x, mPosition.y, mPosition.z);
    model.SetMatrix(matrix);
    if (calcMatrix) {
        model.CalcMatrixStack(0, 0);
    }
}

void GimmickCommon::Update(atn::Model& model, int calcMatrix) {
    model.UpdateLod();
    atn::Matrix3x4 matrix;
    matrix = MTX34_IDENTITY;
    atn::Matrix3x4 rotation = atn::EulerMatrix(mRotation);
    matrix.PreMultiply(atn::ScaleMatrix(mScale));
    matrix.PreMultiply(rotation);
    matrix.PreMultiply(atn::EulerMatrix(mRotOffset));
    matrix.SetTranslation(mPosition.x, mPosition.y, mPosition.z);
    model.SetMatrix(matrix);
    if (calcMatrix) {
        model.CalcMatrixStack(0);
    }
}

void GimmickCommon::UpdateMotion(atn::Model* model) {
    mMotionCommand.Update(this);
    model->UpdateMotion(1);
}

void GimmickCommon::DrawModelBase(atn::ModelBase* model) {
    if (mVisible != 0) {
        model->DrawRegister();
        if (Config::instance_->mDrawGimmickName != 0) {
            DrawName();
        }
    }
}

void GimmickCommon::DrawModel(atn::Model* model) {
    DrawModelBase(model);
}

void GimmickCommon::AppendToList(GimmickCommon* gimmick) {
    GimmickCommon* last = this;
    while (last->mNext != 0) {
        last = last->mNext;
    }
    last->mNext = gimmick;
}

void GimmickCommon::RemoveFromList(GimmickCommon* gimmick) {
    GimmickCommon* prev = this;
    while (prev->mNext != 0 && prev->mNext != gimmick) {
        prev = prev->mNext;
    }
    if (prev->mNext != 0) {
        prev->mNext = gimmick->mNext;
        gimmick->mNext = 0;
    }
}

void GimmickCommon::SetMindows(atn::MindowsFolder* parent) {
    char name[32];
    MakeNameKey(name);
    atn::MindowsFolder* folder = mFolder.CreateFolder(parent, name);
    folder->AddInt("state", &mState, 0, 99, 1, 0, 0);
    folder->AddVector3("pos", &mPosition, -9999.0f, 9999.0f, 0.25f, 0, 0);
    folder->AddVector3Radian("rot", &mRotation, -(float)M_PI, (float)M_PI, (float)M_PI / 60.0f, 0, 0);
    folder->AddVector3Radian("rotOffset", &mRotOffset, -(float)M_PI, (float)M_PI, (float)M_PI / 60.0f, 0, 0);
    folder->AddVector3("scl", &mScale, -9999.0f, 9999.0f, 0.25f, 0, 0);
    folder->AddBool("isShow", &mVisible, 0, 0);
    folder->AddInt("locData", &mLocData, 0, 99, 1, 0, 0);
    mMotionCommand.SetMindows(folder);
}

void GimmickCommon::SetGimmickState(int state) {
    mState = state;
    if (mStateCommand != 0) {
        mStateCommand->mForceFrame = 1;
    }
}

void GimmickCommon::SetLightMap(atn::Texture* lightMap, const atn::LocatorNode* locator) {
    mLightMap = lightMap;
    mLocator = locator;
}

void GimmickCommon::ApplyLightMap(atn::ModelBase* model) {
    if (mLightMap != 0 && mLightMap->IsValid()) {
        if (mLocator == 0 || model->GetName() == 0) {
            return;
        }
        for (int i = 0; i < mLocator->mParamNum; i++) {
            const atn::LocatorParam& param = mLocator->mParam[i];
            if (param.mText != 0 && strlen(param.mText) != 0) {
                // The first value is the part of the model that has the light map.
                atn::Csv csv(param.mText, strlen(param.mText));
                if (strstr(model->GetName(), csv.GetNextCell()) != 0) {
                    atn::Vector2 offset(-1.0f * param.mLightMapOffset.x / param.mLightMapScale,
                                        1.0f - (param.mLightMapOffset.y + param.mLightMapScale) / param.mLightMapScale);
                    model->SetProjectedTexture(mLightMap, offset, param.mLightMapScale);
                    return;
                }
            }
        }
    }
}

void GimmickCommon::DrawName() {
    if ((atn::RenderManager::instance_->GetCamera().GetPosition() - mPosition).GetSquareLength() < 300.0f * 300.0f) {
        atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(mPosition);
        if (0.0f < screen.z && screen.z < 1.0f) {
            char text[32];
            char name[32];
            MakeNameKey(name);
            sprintf(text, "%s state:%d\0", name, mState);
            atn::DrawHelper::instance_->DrawFont(screen.x, screen.y - 12.0f, 0.0f, 12.0f, 12.0f, text, 0xFFFFFFFF, true, 1,
                                                 0.0f, false);
        }
    }
}

bool GimmickCommon::CanOperate(const atn::Vector3& position, const atn::Vector3& direction, int isDisabled) {
    if (IsActive() && isDisabled == 0) {
        atn::Vector3 difference = mPosition - position;
        if (difference.GetSquareLength() > 20.0f * 20.0f) {
            return false;
        }
        difference.Normalize();
        return difference.Dot(direction) > 0.5f;
    }
    return false;
}

void GimmickCommon::Operate(CharaTask* chara) {}
