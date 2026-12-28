#include "CrowdManager.h"

#include "AIManager.h"
#include "ChaseManager.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "MemoryTag.h"
#include "NpcManager.h"
#include "NpcTask.h"
#include "atn/ColliBase.h"
#include "atn/Color.h"
#include "atn/DrawHelper.h"
#include "atn/Font.h"
#include "atn/RenderManager.h"
#include "std/vector.h"

#include <stdio.h>
#include <stdlib.h>

CrowdManager* CrowdManager::sInstance;

CrowdManager* CrowdManager::SetTask(atn::Task* parent, atn::SimpleArray<CrowdType>* types, int arg2) {
    if (parent != 0) {
        sInstance = new (MEMORY_TAG_3, "", "", 0) CrowdManager(parent, types, arg2);
    }
    return sInstance;
}

CrowdManager::CrowdManager(atn::Task* parent, atn::SimpleArray<CrowdType>* types, int arg2)
    : atn::Task(parent),
      mUnk48(0.0f, 0.0f, 0.0f),
      mInner(220.0f),
      mOuter(300.0f),
      mKill(330.0f),
      mUnk64(0),
      mTpcSize(0),
      mUnk78(1),
      mTypes(types),
      mUnk80(arg2),
      mDebug(0) {
    mNpcSizeMax = 100;
    mSizeMax = types->size() != 0 ? 14 : 0;
    mSizeMin = types->size() != 0 ? 5 : 0;
    mLimit = 0;
    if (mSizeMax > 0) {
        if (GameTask::instance_->mOption.mMapSubId == 1) {
            int mapId = GameTask::instance_->mOption.mMapId;
            if (mapId == 14 || mapId == 60 || mapId == 21 || mapId == 31 || mapId == 33 || mapId == 41) {
                mSizeMax = 5;
            }
        }
    }

    mUnk84.Create(mTypes->size(), MEMORY_TAG_3);
    for (unsigned int i = 0; i < mUnk84.size(); i++) {
        mUnk84[i] = 0;
    }

    atn::MindowsFolder* folder = mFolder.CreateFolder("Crowd");
    folder->AddBool("Debug", &mDebug, 0, 0);
    folder->AddInt("NpcSizeMax", &mNpcSizeMax, 0, 500, 1, 0, 0);
    folder->AddInt("SizeMax", &mSizeMax, 0, 200, 1, 0, 0);
    folder->AddInt("SizeMin", &mSizeMin, 0, 200, 1, 0, 0);
    folder->AddInt("Limit", &mLimit, 0, 200, 1, 0, 0);
    folder->AddInt("TpcSize", &mTpcSize, 0, 200, 1, 0, 0);
    folder->AddFloat("Inner", &mInner, 1.0f, 10000.0f, 1.0f, 0, 0);
    folder->AddFloat("Outer", &mOuter, 1.0f, 10000.0f, 1.0f, 0, 0);
    folder->AddFloat("Kill", &mKill, 1.0f, 10000.0f, 1.0f, 0, 0);

    CrowdSimulation::SetTask(this, types);
}

CrowdManager::~CrowdManager() {
    sInstance = 0;
}

bool CrowdManager::Query() {
    return IsChildTaskAllQueried();
}

void CrowdManager::LoopExecute() {
    mUnk48 = atn::RenderManager::instance_->mCamera.GetTarget();

    mTpcSize = 0;
    for (NpcTask* npc = NpcManager::instance_->GetCharaTop(); npc != 0; npc = npc->GetNext()) {
        if (npc->GetParent() != this && !npc->IsFreezeTask()) {
            mTpcSize++;
        }
    }
    mLimit = MAX(mSizeMin, MIN(mSizeMax, mNpcSizeMax - mTpcSize));
    if (ChaseManager::sInstance != 0 && ChaseManager::sInstance->GetState() != ChaseManager::STATE_0) {
        mLimit = MIN(8, mLimit);
    }

    if (GameTask::instance_->mUnk54E4 == 8) {
        return;
    }

    if (mUnk64 < mLimit) {
        int count = mLimit - mUnk64;
        while (count-- > 0) {
            fn_801EB188();
        }
    }

    float killSq = mKill * mKill;
    for (NpcTask* npc = NpcManager::instance_->GetCharaTop(); npc != 0; npc = npc->GetNext()) {
        if (mUnk64 != 0 && !npc->mAIData.mUnkE0_8000) {
            if ((npc->mPosition - mUnk48).GetSquareLength() > killSq) {
                CrowdSimulation* sim = CrowdSimulation::sInstance;
                for (int i = 0; i < (int)sim->GetPersons().size(); i++) {
                    if (npc == sim->GetPersons()[i].mUnk30) {
                        fn_801EB7C4(&sim->GetPersons()[i]);
                    }
                }
            }
        }
    }
}

void CrowdManager::Draw() {
    if (mDebug != 0) {
        atn::DrawHelper::instance_->DrawCylinder(mUnk48.x, mUnk48.y, mUnk48.z, 0.0f, mInner, 100.0f, 16, 0x6600FF00);
        atn::DrawHelper::instance_->DrawCylinder(mUnk48.x, mUnk48.y, mUnk48.z, 0.0f, mOuter, 100.0f, 16, 0x66FFFF00);
        atn::DrawHelper::instance_->DrawCylinder(mUnk48.x, mUnk48.y, mUnk48.z, 0.0f, mKill, 100.0f, 16, 0x66FF0000);

        for (int i = 0; i < CrowdSimulation::sInstance->GetPersonNum(); i++) {
            CrowdSimulation::Person& person = CrowdSimulation::sInstance->GetPersons()[i];
            if (person.mUnk30 == 0) {
                atn::DrawHelper::instance_->DrawCylinder(
                    person.mUnk0C.x, person.mUnk0C.y, person.mUnk0C.z, 0.0f, 5.0f, 10.0f, 16,
                    person.mUnk04 == person.mUnk08 ? 0x66FFFF00 : 0x6600FF00);
                atn::DrawHelper::instance_->DrawLine(person.mUnk0C, person.mUnk18, 0.0f, 0xFFFFFFFF);
                atn::DrawHelper::instance_->DrawLine(person.mUnk0C, person.mUnk0C + person.mUnk24 * 10.0f, 0.0f,
                                                     0xFF0000FF);
            } else {
                atn::DrawHelper::instance_->DrawCylinder(
                    person.mUnk0C.x, person.mUnk0C.y, person.mUnk0C.z, 0.0f, 5.0f, 10.0f, 16,
                    atn::Color(1.0f, 0.0f, 0.0f, 1.0f).ToArgb());
            }

            if ((atn::RenderManager::instance_->mCamera.GetPosition() - person.mUnk0C).GetSquareLength() < 1600.0f) {
                atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(person.mUnk0C);
                float y = screen.y;
                if (screen.z > 0.0f && screen.z < 1.0f) {
                    char buf[256];
                    wchar_t wbuf[256];

                    sprintf(buf, "Point: %3d to %3d", person.mUnk04, person.mUnk08);
                    atn::Font::instance_->ConvertUnicode(wbuf, buf, 256);
                    atn::DrawHelper::instance_->DrawFontU(screen.x, y, 0.0f, 12.0f, 12.0f, wbuf, 0xAFFFFFFF, true, 1,
                                                          0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);

                    y += 12.0f;
                    sprintf(buf, "Unit %d, Chara %d", person.mTypeNo, (*mTypes)[person.mTypeNo].mId);
                    atn::Font::instance_->ConvertUnicode(wbuf, buf, 256);
                    atn::DrawHelper::instance_->DrawFontU(screen.x, y, 0.0f, 12.0f, 12.0f, wbuf, 0xAFFFFFFF, true, 1,
                                                          0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);

                    y += 12.0f;
                    sprintf(buf, "DPos: %3.3f, %3.3f, %3.3f", person.mUnk18.x, person.mUnk18.y, person.mUnk18.z);
                    atn::Font::instance_->ConvertUnicode(wbuf, buf, 256);
                    atn::DrawHelper::instance_->DrawFontU(screen.x, y, 0.0f, 12.0f, 12.0f, wbuf, 0xAFFFFFFF, true, 1,
                                                          0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
                }
            }
        }
    }
}

void CrowdManager::fn_801EB078() {
    mTpcSize = 0;
    for (NpcTask* npc = NpcManager::instance_->GetCharaTop(); npc != 0; npc = npc->GetNext()) {
        if (npc->GetParent() != this && !npc->IsFreezeTask()) {
            mTpcSize++;
        }
    }
    mLimit = MAX(mSizeMin, MIN(mSizeMax, mNpcSizeMax - mTpcSize));
    if (ChaseManager::sInstance != 0 && ChaseManager::sInstance->GetState() != ChaseManager::STATE_0) {
        mLimit = MIN(8, mLimit);
    }

    for (int i = 0; i < mLimit; i++) {
        fn_801EB188();
    }
    mUnk78 = 0;
}

void CrowdManager::fn_801EB188() {
    std::vector<CrowdSimulation::Person*> candidates;
    CrowdSimulation* sim = CrowdSimulation::sInstance;
    for (int i = 0; i < (int)sim->GetPersons().size(); i++) {
        CrowdSimulation::Person* person = &sim->GetPersons()[i];
        if (person->mUnk30 == 0) {
            float distSq = person->mUnk0C.GetSquareDistance(mUnk48);
            float killSq = mKill * mKill;
            bool ok = distSq <= killSq;
            if (mUnk78 == 0 && ok) {
                float innerSq = mInner * mInner;
                ok = distSq <= killSq && distSq >= innerSq;
            }
            if (ok) {
                candidates.push_back(person);
            }
        }
    }

    if (candidates.size() != 0) {
        CrowdSimulation::Person* person = candidates[rand() % candidates.size()];
        int typeNo = person->mTypeNo;
        NpcTask* npc = NpcTask::SetTask(this, (*mTypes)[typeNo].mId);
        npc->SetTaskPause(1);
        npc->fn_80154654(npc->mUnkC50, (*mTypes)[typeNo].mUnk04);
        npc->mMoveSpeed = (*mTypes)[typeNo].mUnk10;
        npc->mAIData.mUnkB4 = (*mTypes)[typeNo].mCharaId;
        npc->mUnk142C = typeNo;
        mUnk84[typeNo]++;
        mUnk64++;

        float angle = (float)(rand() % 1001) / 1000.0f * (2.0f * (float)M_PI) - (float)M_PI;
        npc->mRotation = atn::Vector3(0.0f, angle, 0.0f);

        atn::Vector3 pos = person->mUnk0C;
        atn::Vector3 end = pos;
        atn::Vector3 start = pos;
        start.y += 18.0f;
        atn::Vector3 hit;
        if (atn::ColliList::GetInstance()->FindSegmentHitPosition(&hit, start, end, npc->GetColliMask() | 0x80000000, 0,
                                                                  0) != 0) {
            pos.y = hit.y;
        } else {
            start.y += 18.0f;
            if (atn::ColliList::GetInstance()->FindSegmentHitPosition(&hit, start, end, npc->GetColliMask() | 0x80000000, 0, 0) != 0) {
                pos.y = hit.y;
            }
        }
        npc->mPosition = pos;

        lbl_8087EE68->ExecuteScript(npc);
        npc->mAIData.mUnk08 = npc->mAIData.mPointMove.mUnk00;
        npc->SetControlMode(2);
        npc->mUnk54C |= 0x20;
        npc->mUnk56C = 0.06f;
        npc->SetTaskPause(0);
        person->mUnk30 = npc;
    }
}

void CrowdManager::fn_801EB7C4(CrowdSimulation::Person* person) {
    CrowdSimulation* sim = CrowdSimulation::sInstance;
    NpcTask* npc = person->mUnk30;
    mUnk64--;
    mUnk84[npc->mUnk142C]--;

    int point = GameTask::Order()->GetScene()->FindMovePoint(npc->mPosition, npc->GetColliMask(), 0, 0, -1.0f, 1);
    person->mUnk04 = point;
    person->mUnk08 = point;
    person->mUnk30 = 0;

    int size = sim->GetPersons().size();
    for (int i = 0; i < size; i++) {
        if (person == &sim->GetPersons()[i]) {
            break;
        }
    }

    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EAC3C(npc);
    }
    npc->mColliCapsule.ClearFlags(1);
    npc->DeleteTask();
}

void CrowdManager::fn_801EB8C0(int enable) {
    for (NpcTask* npc = NpcManager::instance_->GetCharaTop(); npc != 0; npc = npc->GetNext()) {
        if (npc->GetParent() == this) {
            if (enable != 0) {
                npc->Activate();
            } else {
                npc->Deactivate();
            }
        }
    }
}
