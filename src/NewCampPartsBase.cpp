#include "NewCampPartsBase.h"

#include <string.h>

#include <macros.h>

#include "CampCommon.h"
#include "CharaStatus.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "NewCampTask.h"
#include "atn/D2A_Manager.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/D3Anime.h"
#include "atn/D3AnimeInstance.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/Pad.h"
#include "atn/RenderManager.h"
#include "db/Growth.h"

// Removed by the linker. Reconstructed from the empty text at 0x8075B2B8, the first one of the string pool, in front of
// those of the functions below, and from NewCampPartsGmk::SetTask; the name and body are not proven.
NewCampPartsBase* NewCampPartsBase::SetTask(NewCampTask* parent) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) NewCampPartsBase(parent);
    }
    return 0;
}

NewCampPartsBase::NewCampPartsBase(NewCampTask* parent)
    : atn::Task(parent),
      mUnk48(parent),
      mUnk4C(0),
      mUnk58(-1.0f),
      mUnk64(0.0f, 0.0f, 0.0f),
      mUnk70(0.0f, 0.0f, 0.0f),
      mUnk7C(0),
      mUnk80(0),
      mUnk84(0),
      mUnk88(0),
      mUnk8C(0),
      mUnk90(0),
      mUnk94(true),
      mUnk95(false),
      mUnk96(false),
      mOffsetPos(0.0f, 0.0f, 0.0f),
      mOffsetScl(1.0f, 1.0f, 1.0f),
      mLocatorScl(1.0f, 1.0f, 1.0f),
      mBasePos(0.0f, 0.0f, 0.0f) {
    mUnk50.reset(0);
    mUnk54.reset(0);
}

NewCampPartsBase::~NewCampPartsBase() {}

void NewCampPartsBase::fn_8050FB3C(int num, LayoutPart* parts, const PartName* names, int noWait, int isInstance) {
    for (int i = 0; i < num; i++) {
        if (strcmp(names[i].mUnk04, "\0") == 0) {
            parts[i].mAnime = 0;
        } else {
            parts[i].mUnk04 = isInstance;
            if (parts[i].mUnk04 == 1) {
                parts[i].mAnimeInstance = atn::D3AnimeInstance::SetTask(this, names[i].mUnk04, noWait);
                parts[i].mAnimeInstance->SetTaskPause(1);
            } else {
                parts[i].mAnime = atn::D3Anime::SetTask(this, names[i].mUnk04, noWait);
                parts[i].mAnime->SetTaskPause(1);
            }
        }
    }
}

void NewCampPartsBase::fn_8050FC08(int num, Unk54* motions, const MotionName* names) {
    for (int i = 0; i < num; i++) {
        if (strcmp(names[i].mUnk04, "\0") != 0) {
            motions[i].mUnk00.LoadRequest(names[i].mUnk04);
            motions[i].mUnk0C = atn::crc32(names[i].mUnk00);
        }
    }
}

void NewCampPartsBase::fn_8050FC8C(int num, LayoutPart* parts, int arg3) {
    for (int i = 0; i < num; i++) {
        if (parts[i].mUnk04 == 1) {
            if (parts[i].mAnimeInstance != 0) {
                parts[i].mAnimeInstance->Start(arg3);
            }
        } else {
            if (parts[i].mAnime != 0) {
                parts[i].mAnime->Start(arg3);
            }
        }
    }
}

bool NewCampPartsBase::IsActivePage() {
    return mUnk48->mUnk11F0 == this;
}

void NewCampPartsBase::fn_8050FD3C(MapTask* map, LayoutPart* parts, const PartName* names, int num,
                                   const char* locatorSet) {
    if (num <= 0) {
        return;
    }
    for (MapPartsBase* mapParts = map->mParts; mapParts != 0; mapParts = mapParts->GetNext()) {
        if (mapParts->GetType() == 4) {
            MapPartsLocatorSet* set = static_cast<MapPartsLocatorSet*>(mapParts);
            const char* name = set->GetName();
            for (int i = 0; i < num; i++) {
                if (strstr(name, locatorSet) != 0) {
                    fn_8050FE48(set, &parts[i], &names[i]);
                }
            }
        }
    }
    for (int i = 0; i < num; i++) {
        if (parts[i].mUnk04 == 1) {
            if (parts[i].mAnimeInstance != 0) {
                parts[i].mAnimeInstance->SetTaskPause(0);
            }
        } else {
            if (parts[i].mAnime != 0) {
                parts[i].mAnime->SetTaskPause(0);
            }
        }
        parts[i].mUnk3C = names[i].mUnk08;
    }
}

void NewCampPartsBase::fn_8050FE48(MapPartsLocatorSet* set, LayoutPart* part, const PartName* name) {
    for (int i = 0; i < (int)set->GetBuildings().size(); i++) {
        MapLocatorInstance* building = set->GetBuilding(i);
        if (building->GetNameCrc() == atn::crc32(name->mUnk00)) {
            part->mUnk08 = building;
            if (part->GetModel() != 0 && part->GetModel()->GetNodeMatrix("reference") != 0) {
                atn::Matrix3x4 matrix(*part->GetModel()->GetNodeMatrix("reference"));
                PSMTXConcat(part->mUnk08->mInstance.mMtx.m, matrix.m, matrix.m);
                if (part->mUnk04 == 1) {
                    if (part->mAnimeInstance != 0) {
                        part->mAnimeInstance->SetPosition(matrix.GetTranslation());
                    }
                } else {
                    if (part->mAnime != 0) {
                        part->mAnime->SetPosition(matrix.GetTranslation());
                    }
                }
            }
            part->mUnk0C = part->GetInstance()->mMtx;
        }
    }
}

bool NewCampPartsBase::Query() {
    bool isQueried = true;
    if (!IsChildTaskAllQueried()) {
        isQueried = false;
    }
    if (mUnk5C.IsLoading()) {
        isQueried = false;
    }
    if (VFunc17()) {
        isQueried = false;
    }
    return isQueried;
}

void NewCampPartsBase::LoopExecute() {}

void NewCampPartsBase::VFunc19(LayoutPart* part, const char* locator) {
    VFunc18(part, part->GetModel(), locator);
}

void NewCampPartsBase::VFunc18(LayoutPart* part, atn::ModelBase* model, const char* locator) {
    if (part == 0) {
        return;
    }
    if (part->FindInstance() != 0) {
        atn::Matrix3x4 matrix(part->FindInstance()->mMtx);
        atn::Vector3 position = matrix.GetTranslation();
        position += mOffsetPos;
        const atn::Vector3& base = mBasePos;
        const atn::Vector3& scale = mLocatorScl;
        atn::Vector3 offset = position - base;
        offset *= scale;
        matrix.ClearTranslation();
        position = offset + base;
        matrix.Scale(atn::Vector3(mOffsetScl.x * scale.x, mOffsetScl.y * scale.y, mOffsetScl.z * scale.z));
        matrix.SetTranslation(position);
        part->FindInstance()->SetMatrix(matrix);
    }
    if (part->mUnk08 != 0 && part->FindInstance() != 0 && model != 0) {
        const atn::Matrix3x4& view = atn::RenderManager::instance_->GetCamera().mViewMtx;
        atn::Vector3 position = part->FindInstance()->mMtx.GetTranslation();
        position.Transform(part->mUnk08->mInstance.mMtx);
        position.Transform(view);
        model->mPriority = -position.z;
        if (part->mAnime != 0) {
            atn::Matrix3x4 matrix;
            matrix.SetIdentity();
            if (model->GetNodeMatrix(locator) != 0) {
                matrix = *model->GetNodeMatrix(locator);
                PSMTXConcat(part->mUnk08->mInstance.mMtx.m, matrix.m, matrix.m);
            }
            if (part->mUnk04 == 1) {
                part->mAnimeInstance->SetPosition(matrix.GetTranslation());
            } else {
                part->mAnime->SetPosition(matrix.GetTranslation());
            }
        }
    }
}

void NewCampPartsBase::VFunc21(LayoutPart* part) {
    if (part->mAnime != 0 && part->FindInstance() != 0) {
        if (part->mUnk04 == 1) {
            part->mAnimeInstance->SetScale(atn::GetScale(part->FindInstance()->mMtx));
        } else {
            part->mAnime->SetScale(atn::GetScale(part->FindInstance()->mMtx));
        }
    }
}

void NewCampPartsBase::VFunc20(LayoutPart* part, const char* name) {
    if (part->mUnk08 != 0 && part->mAnime != 0 && part->FindModel() != 0 &&
        part->FindModel()->GetNodeMatrix(name) != 0) {
        atn::Matrix3x4 matrix(*part->FindModel()->GetNodeMatrix(name));
        PSMTXConcat(part->mUnk08->mInstance.mMtx.m, matrix.m, matrix.m);
        matrix.ClearTranslation();
        atn::Vector3 scale = atn::GetScale(matrix);
        matrix.Scale(1.0f / scale.x, 1.0f / scale.y, 1.0f / scale.z);
        if (part->mUnk04 == 1) {
            part->mAnimeInstance->SetRotation(matrix);
        } else {
            part->mAnime->SetRotation(matrix);
        }
    }
}

void NewCampPartsBase::VFunc22(LayoutPart* part, Unk54* motion, unsigned int flags, float step) {
    if (part == 0 || part->FindInstance() == 0) {
        return;
    }
    bool hasMotion = true;
    if (motion == 0 || !motion->mUnk00.IsLoaded()) {
        hasMotion = false;
    }
    if (hasMotion) {
        atn::Vector3 scale(1.0f, 1.0f, 1.0f);
        if (motion->mUnk00.IsLoaded()) {
            motion->mUnk50 += step;
            if (motion->mUnk50 >= motion->mUnk00.GetLastFrame()) {
                motion->mUnk50 = motion->mUnk00.GetLastFrame();
            }
            if (motion->mUnk50 <= 0.0f) {
                motion->mUnk50 = 0.0f;
            }
            motion->mUnk00.fn_800A0548(&motion->mUnk10, motion->mUnk0C, motion->mUnk3C, motion->mUnk50);
            atn::Matrix3x4 matrix;
            matrix.SetIdentity();
            if ((flags & 2) == 2 && 0.0f != motion->mUnk10.mRotation.w) {
                matrix = atn::QuatMatrix(motion->mUnk10.mRotation);
            }
            if ((flags & 4) == 4) {
                matrix.Scale(motion->mUnk10.mScale);
            }
            if ((flags & 1) == 1) {
                matrix.SetTranslation(motion->mUnk10.mTranslation);
            }
            matrix = part->mUnk0C * matrix;
            part->FindInstance()->SetMatrix(matrix);
            if (part->mAnime != 0) {
                if (part->mUnk04 == 1) {
                    part->mAnimeInstance->SetScale(motion->mUnk10.mScale);
                } else {
                    part->mAnime->SetScale(motion->mUnk10.mScale);
                }
            }
        }
    } else {
        part->GetInstance()->SetMatrix(part->mUnk0C);
    }
}

void NewCampPartsBase::Draw() {
    if (mUnk4C > 0) {
        for (int i = 0; i < mUnk4C; i++) {
            VFunc20(&mUnk50[i], "reference");
            VFunc19(&mUnk50[i], "reference");
        }
    }
}

void NewCampPartsBase::fn_80510D68(int loop, int sound) {
    if (mUnk84 <= 0) {
        return;
    }
    atn::Pad* pad = atn::Pad::instance_;
    int cursor = mUnk80;
    if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0)) {
        mUnk80--;
        if (mUnk80 < 0) {
            if (loop) {
                mUnk80 = mUnk84 - 1;
            } else {
                mUnk80 = 0;
            }
        }
    } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1)) {
        mUnk80++;
        if (mUnk80 >= mUnk84) {
            if (loop) {
                mUnk80 = 0;
            } else {
                mUnk80 = mUnk84 - 1;
            }
        }
    }
    if (mUnk80 != cursor) {
        PlaySystemSe(sound);
    }
}

void NewCampPartsBase::fn_80510E98(int loop, int sound) {
    atn::Pad* pad = atn::Pad::instance_;
    int cursor = mUnk80;
    if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_23) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_2)) {
        mUnk80--;
        if (mUnk80 < 0) {
            if (loop) {
                mUnk80 = mUnk84 - 1;
            } else {
                mUnk80 = 0;
            }
        }
    } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_24) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_3)) {
        mUnk80++;
        if (mUnk80 >= mUnk84) {
            if (loop) {
                mUnk80 = 0;
            } else {
                mUnk80 = mUnk84 - 1;
            }
        }
    }
    if (mUnk80 != cursor) {
        PlaySystemSe(sound);
    }
}

void NewCampPartsBase::fn_80510FBC(int loop, int sound) {
    atn::Pad* pad = atn::Pad::instance_;
    int cursor = mUnk80;
    if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26)) {
        mUnk80--;
        if (mUnk80 < 0) {
            if (loop) {
                mUnk80 = mUnk84 - 1;
            } else {
                mUnk80 = 0;
            }
        }
    } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25)) {
        mUnk80++;
        if (mUnk80 >= mUnk84) {
            if (loop) {
                mUnk80 = 0;
            } else {
                mUnk80 = mUnk84 - 1;
            }
        }
    } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_2) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_23)) {
        mUnk80 -= mUnk8C;
        if (mUnk80 < 0) {
            if (loop) {
                mUnk80 = cursor % mUnk8C + (mUnk84 - 1) / mUnk8C * mUnk8C;
            } else {
                mUnk80 = cursor;
            }
            if (mUnk80 >= mUnk84) {
                mUnk80 = mUnk84 - 1;
            }
        }
    } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_3) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_24)) {
        mUnk80 += mUnk8C;
        if (mUnk80 >= mUnk84) {
            if (loop) {
                mUnk80 = cursor % mUnk8C;
            } else {
                mUnk80 = cursor;
            }
            if (mUnk80 >= mUnk84) {
                mUnk80 = mUnk84 - 1;
            }
        }
    }
    mUnk88 = mUnk80 / mUnk8C * mUnk8C;
    if (mUnk80 != cursor) {
        PlaySystemSe(sound);
    }
}

void NewCampPartsBase::VFunc13(int visible) {
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mAnime != 0 && mUnk50[i].mUnk3C) {
            mUnk50[i].mAnime->SetVisible(visible);
        }
    }
}

void NewCampPartsBase::PlaceAnime(LayoutPart* part, atn::D3Anime* anime, atn::Vector3 offset,
                                  atn::Vector3 scale, const char* locator) {
    SetAnimePlace(part, anime, offset, scale, locator);
}

void NewCampPartsBase::PlaceAnime(LayoutPart* part, atn::D3AnimeInstance* anime, atn::Vector3 offset,
                                  atn::Vector3 scale, const char* locator) {
    SetAnimePlace(part, anime, offset, scale, locator);
}

void NewCampPartsBase::VFunc14(atn::MindowsFolder* folder) {
    atn::MindowsFolder* pageFolder = folder->AddFolder(mUnk98.c_str());
    pageFolder->AddVector3("OffsetPos", &mOffsetPos, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    pageFolder->AddVector3("OffsetScl", &mOffsetScl, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    pageFolder->AddVector3("LocatorScl", &mLocatorScl, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    pageFolder->AddVector3("BasePos", &mBasePos, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
}

void fn_80511668(int type);

// Called before the parts of a layout are drawn; they color the texts that the cursor marks.
void fn_8051166C(atn::D2A_Common* part, atn::Color* color, atn::Color* optColor);
void fn_80511708(atn::D2A_Common* part, atn::Color* color, atn::Color* optColor);
void fn_80511710(atn::D2A_Common* part, atn::Color* color, atn::Color* optColor);

void StartLayoutAnime(atn::D3Anime* anime, int visible, float timer, int loop, float step) {
    if (anime != 0) {
        anime->SetTaskPause(0);
        anime->SetVisible(visible);
        if (anime->GetModel() != 0) {
            anime->GetModel()->SetLoop(loop);
            anime->GetModel()->SetTimerStep(step);
            anime->GetModel()->SetTimer(timer);
            anime->GetModel()->mData.SetTextCallback(fn_8051166C);
            anime->GetModel()->mData.SetWindowCallback(fn_80511708);
            anime->GetModel()->mData.SetTextureCallback(fn_80511710);
        }
    }
}

void StartLayoutAnime(atn::D3AnimeInstance* anime, int visible, float timer, int loop, float step) {
    if (anime != 0) {
        anime->SetTaskPause(0);
        anime->SetVisible(visible);
        if (anime->GetModel() != 0) {
            anime->GetModel()->SetLoop(loop);
            anime->GetModel()->SetStep(step);
            anime->GetModel()->SetTimer(timer);
            anime->GetModel()->GetData()->SetTextCallback(fn_8051166C);
            anime->GetModel()->GetData()->SetWindowCallback(fn_80511708);
            anime->GetModel()->GetData()->SetTextureCallback(fn_80511710);
        }
    }
}

void StartLayoutAnime(atn::D2A_Task* task, int visible, float timer, int loop, float step) {
    if (task != 0) {
        task->SetTaskPause(0);
        task->SetLoop(loop);
        task->SetTimerStep(step);
        task->SetTimer(timer);
        task->mData.SetTextCallback(fn_8051166C);
        task->mData.SetWindowCallback(fn_80511708);
        task->mData.SetTextureCallback(fn_80511710);
    }
}

void fn_80511668(int type) {}

void fn_8051166C(atn::D2A_Common* part, atn::Color* color, atn::Color* optColor) {
    fn_80511668(1);
    atn::D2A_Manager* manager = atn::D2A_Manager::instance_;
    if (manager != 0 && lbl_8087F580 != 0) {
        if (manager->mUnk1AC != 0) {
            lbl_8087F580->fn_804A71F0(manager->mUnk1AC, part, color, optColor);
        } else if (manager->mUnk1A8 != 0) {
            lbl_8087F580->fn_804A660C(manager->mUnk1A8, part, color, optColor);
        }
    }
}

void fn_80511708(atn::D2A_Common* part, atn::Color* color, atn::Color* optColor) {
    fn_80511668(4);
}

void fn_80511710(atn::D2A_Common* part, atn::Color* color, atn::Color* optColor) {
    fn_80511668(2);
}

void NewCampPartsBase::VFunc15() {
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].GetModel() != 0) {
            mUnk48->fn_80530D8C(0, mUnk50[i].GetModel());
        }
    }
}

void NewCampPartsBase::VFunc16() {
    float frameOn = 0.0f;
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mUnk04 == 1) {
            if (mUnk50[i].mAnimeInstance != 0 && mUnk50[i].mAnimeInstance->GetModel() != 0) {
                mUnk50[i].mAnimeInstance->GetModel()->SetVariableFloat("frameOn", frameOn);
            }
        } else {
            if (mUnk50[i].mAnime != 0 && mUnk50[i].mAnime->GetModel() != 0) {
                mUnk50[i].mAnime->GetModel()->SetVariableFloat("frameOn", frameOn);
            }
        }
    }
}

void NewCampPartsBase::fn_805118B8(atn::D2A_Task* task, const char* name, LayoutPart* part, const atn::D2ARect* rect,
                                   int isDecided) {
    atn::Matrix3x4 matrix(*part->FindModel()->GetNodeMatrix("reference"));
    PSMTXConcat(part->GetInstance()->mMtx.m, matrix.m, matrix.m);
    lbl_8087F580->fn_804A4EEC(task, name, matrix, rect->mField00, rect->mField04, rect->mField08, rect->mField0C,
                              rect->mField10, isDecided);
}

void NewCampPartsBase::SetPartCursor(atn::D2A_TaskInstanceBase<32, 8>* task, const char* name, LayoutPart* part,
                                     const atn::D2ARect* rect, int isDecided) {
    atn::Matrix3x4 matrix(*part->FindModel()->GetNodeMatrix("reference"));
    PSMTXConcat(part->GetInstance()->mMtx.m, matrix.m, matrix.m);
    lbl_8087F580->fn_804A5160(task, name, matrix, rect->mField00, rect->mField04, rect->mField08, rect->mField0C,
                              rect->mField10, isDecided);
}

void fn_80511AE0(atn::D2A_Task* task, CharaStatus* status, int playerType, int isFull) {
    if (task != 0) {
        CharaParamBase param = status->fn_80134800(playerType, 0, 0, 0, 0, 0, 0);
        float expRate = status->mGrowth.mUnk04 / MAX(1.0f, (float)(status->mGrowth.mUnk04 + status->fn_8012B028()));
        if (param.mUnk78 >= 99) {
            expRate = 0.0f;
        }
        if (isFull) {
            task->SetVInt("nowHP", param.mUnk84, 0);
            task->SetVariableFloat("hpRate", 1.0f);
        } else {
            task->SetVInt("nowHP", (int)status->mHP, 0);
            task->SetVariableFloat("hpRate", status->mHP / MAX(1.0f, (float)param.mUnk84));
        }
        task->SetVInt("nowLv", param.mUnk78, 0);
        task->SetVariableFloat("expRate", expRate);
        task->SetVariableFloat("tpRate", MIN(1.0f, MAX(0.0f, status->mTension)));
        const db::Skill* skill = db::GetPlayerSkill(playerType, status->mUnk28.mUnk78, 5);
        task->SetVariableFloat("tpOn", skill != 0);
    }
}

void fn_80511DA0(atn::D2A_TaskInstanceBase<32, 8>* task, CharaStatus* status, int playerType, int isFull) {
    if (task != 0) {
        CharaParamBase param = status->fn_80134800(playerType, 0, 0, 0, 0, 0, 0);
        float expRate = status->mGrowth.mUnk04 / MAX(1.0f, (float)(status->mGrowth.mUnk04 + status->fn_8012B028()));
        if (param.mUnk78 >= 99) {
            expRate = 0.0f;
        }
        if (isFull) {
            task->SetVariableNumber("nowHP", param.mUnk84, 0);
            task->SetVariableFloat("hpRate", 1.0f);
        } else {
            task->SetVariableNumber("nowHP", (int)status->mHP, 0);
            task->SetVariableFloat("hpRate", status->mHP / MAX(1.0f, (float)param.mUnk84));
        }
        task->SetVariableNumber("nowLv", param.mUnk78, 0);
        task->SetVariableFloat("expRate", expRate);
        task->SetVariableFloat("tpRate", MIN(1.0f, MAX(0.0f, status->mTension)));
        const db::Skill* skill = db::GetPlayerSkill(playerType, status->mUnk28.mUnk78, 5);
        task->SetVariableFloat("tpOn", skill != 0);
    }
}

void NewCampPartsBase::VFunc11(int value) {
    mUnk7C = value;
}

void NewCampPartsBase::VFunc09() {}

void NewCampPartsBase::VFunc06() {}

template <class T>
void NewCampPartsBase::SetAnimePlace(LayoutPart* part, T* anime, atn::Vector3 offset, atn::Vector3 scale,
                                     const char* locator) {
    if (anime == 0 || part->FindInstance() == 0 || part->FindModel() == 0 ||
        part->FindModel()->GetNodeMatrix(locator) == 0 || part->mUnk08 == 0) {
        return;
    }
    anime->SetTaskPause(0);
    anime->MeltTask();
    atn::Matrix3x4 matrix(*part->FindModel()->GetNodeMatrix(locator));
    PSMTXConcat(part->mUnk08->mInstance.mMtx.m, matrix.m, matrix.m);
    matrix.ClearTranslation();
    atn::Vector3 nodeScale = atn::GetScale(matrix);
    matrix.Scale(1.0f / nodeScale.x, 1.0f / nodeScale.y, 1.0f / nodeScale.z);
    anime->SetRotation(matrix);
    matrix = *part->FindModel()->GetNodeMatrix(locator);
    PSMTXConcat(part->mUnk08->mInstance.mMtx.m, matrix.m, matrix.m);
    atn::Vector3 position = matrix.GetTranslation();
    anime->SetPosition(position + offset);
    atn::Vector3 partScale = atn::GetScale(part->FindInstance()->mMtx);
    partScale *= scale;
    anime->SetScale(partScale);
}
