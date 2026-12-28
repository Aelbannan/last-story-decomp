#include "gmk/ArenaFloor.h"
#include "GimmickManager.h"
#include "MapPartsBase.h"
#include "MapPartsGimmickLoc.h"
#include "MapPartsLocatorSet.h"
#include "MapPartsModel.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/Matrix3x4.h"
#include "atn/Model.h"
#include "atn/ModelInstance.h"
#include "atn/RenderConfig.h"
#include "atn/StringUtil.h"

#include <string.h>

namespace gmk {

ArenaFloor* ArenaFloor::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) ArenaFloor(parent, id, no);
    }
    return 0;
}

ArenaFloor::~ArenaFloor() {}

bool ArenaFloor::Query() {
    if (CheckCommonState() == 0) {
        mState = 5;
        if (mMapTask != 0) {
            int count = 0;
            for (MapPartsBase* part = mMapTask->mParts; part != 0; part = part->GetNext()) {
                switch (part->GetType()) {
                case 0:
                    count++;
                    break;
                case 4:
                    count += ((MapPartsLocatorSet*)part)->GetBuildingNum();
                    break;
                case 5:
                    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0;
                         gimmick = gimmick->GetNext()) {
                        if (gimmick->GetParent() == part) {
                            count++;
                        }
                    }
                    break;
                }
            }
            mPieces.Create(count);
            int index = 0;
            for (MapPartsBase* part = mMapTask->mParts; part != 0; part = part->GetNext()) {
                switch (part->GetType()) {
                case 0: {
                    atn::Model* model = &((MapPartsModel*)part)->GetModel();
                    Piece& piece = mPieces[index];
                    piece.mType = part->GetType();
                    piece.mModel = model;
                    piece.mPosition = model->GetMatrix().GetTranslation() + mPosition;
                    index++;
                    break;
                }
                case 4: {
                    MapPartsLocatorSet* locPart = (MapPartsLocatorSet*)part;
                    for (int i = 0; i < locPart->GetBuildingNum(); i++) {
                        MapLocatorInstance* building = locPart->GetBuilding(i);
                        Piece& piece = mPieces[index];
                        piece.mType = part->GetType();
                        piece.mInstance = &building->mInstance;
                        piece.mPosition = building->mInstance.mMtx.GetTranslation() + mPosition;
                        index++;
                    }
                    break;
                }
                case 5: {
                    MapPartsGimmickLoc* gmkPart = (MapPartsGimmickLoc*)part;
                    gmkPart->fn_8049994C(mPosition, mRotation);
                    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0;
                         gimmick = gimmick->GetNext()) {
                        if (gimmick->GetParent() == part) {
                            Piece& piece = mPieces[index];
                            piece.mType = part->GetType();
                            piece.mGimmick = gimmick;
                            piece.mPosition = gimmick->GetPosition() + mPosition;
                            index++;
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

void ArenaFloor::Start() {
    ScriptParam param(1);
    if (mLocData == 1) {
        param.mState = 4;
    }
    ScriptTrigger(&param);
}

void ArenaFloor::LoopExecute() {
    if (mState == 0) {
        Start();
    }
    if (mState == 2) {
        ScriptParam param(3);
        ScriptTrigger(&param);
    }
    if (mState == 3 || mState == 5) {
        float step = atn::RenderConfig::instance_->mFrameSpeed;
        MovePieces(1.0f - mMoveFrame / mMoveTime);
        if (mState == 3) {
            mMoveFrame += step;
            if (mMoveFrame >= mMoveTime) {
                mMoveFrame = mMoveTime;
                ScriptParam param(4);
                ScriptTrigger(&param);
                StartMapGimmicks(1);
            }
        } else {
            mMoveFrame -= step;
            if (mMoveFrame < 0.0f) {
                mMoveFrame = 0.0f;
                ScriptParam param(1);
                ScriptTrigger(&param);
            }
        }
    }
}

void ArenaFloor::MovePieces(float rate) {
    for (unsigned int i = 0; i < mPieces.size(); i++) {
        Piece& piece = mPieces[i];
        switch (piece.mType) {
        case 0: {
            atn::Matrix3x4 mtx = piece.GetModel()->GetMatrix();
            mtx.SetTranslation(piece.mPosition + mOffset * rate);
            piece.GetModel()->SetMatrix(mtx);
            piece.GetModel()->CalcMatrixStack(0);
            break;
        }
        case 4: {
            atn::Matrix3x4 mtx = piece.mInstance->mMtx;
            mtx.SetTranslation(piece.mPosition + mOffset * rate);
            piece.mInstance->SetMatrix(mtx);
            break;
        }
        case 5:
            piece.mGimmick->SetPosition(piece.mPosition + mOffset * rate);
            break;
        }
    }
}

void ArenaFloor::StartMapGimmicks(int start) {
    if (start != 0) {
        MapPartsBase* part = mMapTask->mParts;
        while (part != 0) {
            if (part->GetType() == 5) {
                MapPartsGimmickLoc* loc = (MapPartsGimmickLoc*)part;
                loc->Start();
            }
            part = part->GetNext();
        }
    } else {
        MapPartsBase* part = mMapTask->mParts;
        while (part != 0) {
            if (part->GetType() == 5) {
                MapPartsGimmickLoc* loc = (MapPartsGimmickLoc*)part;
                loc->Stop();
            }
            part = part->GetNext();
        }
    }
}

void ArenaFloor::Draw() {}

bool ArenaFloor::IsLoadingResource() {
    if (mMapTask != 0) {
        if (!mMapTask->IsQueriedTask()) {
            return true;
        }
    }
    return false;
}

void ArenaFloor::ParseFile() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());

    do {
        char* token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "MAP") == 0 && GetParent() != 0) {
                mMapTask = MapTask::SetTask(GetParent(), csv.GetNextCell());
                if (mMapTask != 0) {
                    mMapTask->mIsRenderLocked = 1;
                }
            } else if (strcmp(token, "OFFSET") == 0) {
                mOffset.x = atn::atof(csv.GetNextCell());
                mOffset.y = atn::atof(csv.GetNextCell());
                mOffset.z = atn::atof(csv.GetNextCell());
                mMoveTime = atn::atof(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
}

int ArenaFloor::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    switch (mState) {
    case 1:
    case 2:
    case 3:
        mMoveFrame = 0.0f;
        MovePieces(1.0f);
        StartMapGimmicks(0);
        break;
    case 4:
        mMoveFrame = mMoveTime;
        MovePieces(0.0f);
        StartMapGimmicks(1);
        break;
    case 5:
        mMoveFrame = mMoveTime;
        MovePieces(0.0f);
        StartMapGimmicks(0);
        break;
    }
    return mState;
}

void ArenaFloor::SetGimmickState(int state) {
    switch (state) {
    case 1:
    case 5:
        state = 1;
        break;
    case 2:
    case 3:
    case 4:
        state = 4;
        break;
    }

    ScriptParam param(state);
    ScriptTrigger(&param);
    if (mStateCommand != 0) {
        mStateCommand->mForceFrame = 1;
    }
}

}  // namespace gmk
