#include "CrowdSimulation.h"

#include "AIManager.h"
#include "GameScene.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "NpcTask.h"
#include "atn/File.h"

#include <revolution/OS.h>
#include <stdlib.h>
#include <string.h>

CrowdSimulation* CrowdSimulation::sInstance;

CrowdSimulation* CrowdSimulation::SetTask(atn::Task* parent, atn::SimpleArray<CrowdType>* types) {
    if (parent != 0) {
        sInstance = new (MEMORY_TAG_3, "", "", 0) CrowdSimulation(parent, types);
    }
    return sInstance;
}

CrowdSimulation::CrowdSimulation(atn::Task* parent, atn::SimpleArray<CrowdType>* types)
    : atn::Task(parent), mUnk48(0), mTypes(types) {
    unsigned int count = 0;
    int sceneNo = -1;
    if (GameTask::instance_ != 0) {
        sceneNo = GameTask::instance_->mSceneNo;
    }

    for (unsigned int i = 0; i < mTypes->size(); i++) {
        if (sceneNo >= 0 && (*mTypes)[i].mUnk18 >= 0 && (*mTypes)[i].mUnk1C > 0 &&
            (*mTypes)[i].mUnk18 <= (*mTypes)[i].mUnk1C) {
            if (sceneNo < (*mTypes)[i].mUnk18 || (*mTypes)[i].mUnk1C < sceneNo) {
                continue;
            }
        }
        count += (*mTypes)[i].mNum;
    }

    mPersons.Create(count, MEMORY_TAG_3);

    int index = 0;
    for (unsigned int i = 0; i < mTypes->size(); i++) {
        if (sceneNo >= 0 && (*mTypes)[i].mUnk18 >= 0 && (*mTypes)[i].mUnk1C > 0 &&
            (*mTypes)[i].mUnk18 <= (*mTypes)[i].mUnk1C) {
            if (sceneNo < (*mTypes)[i].mUnk18 || (*mTypes)[i].mUnk1C < sceneNo) {
                continue;
            }
        }
        for (unsigned int j = 0; j < (*mTypes)[i].mNum; j++) {
            int point = lbl_8087EE68->GetRandomMovePoint((*mTypes)[i].mCharaId, 0);
            mPersons[index].mTypeNo = i;
            mPersons[index].mUnk04 = point;
            mPersons[index].mUnk08 = point;
            mPersons[index].mUnk30 = 0;
            mPersons[index].mUnk24 = atn::Vector3(0.0f, (float)(rand() % 1001) / 1000.0f * 2.0f - 1.0f, 0.0f);
            mPersons[index].mUnk0C = GameTask::instance_->GetScene()->GetRandomMovePosition(point);
            mPersons[index].mDPos = atn::Vector3(0.0f, 0.0f, 0.0f);
            index++;
        }
    }
}

CrowdSimulation::~CrowdSimulation() {
    sInstance = 0;
}

bool CrowdSimulation::Query() {
    return IsChildTaskAllQueried();
}

void CrowdSimulation::LoopExecute() {
    GameScene* scene = GameTask::instance_->GetScene();
    if (!scene->IsQueriedTask()) {
        return;
    }

    for (unsigned int i = 0; i < mPersons.size(); i++) {
        Person& person = mPersons[i];
        if (person.mUnk04 <= 0) {
            continue;
        }

        if (person.mUnk30 == 0) {
            if (person.mUnk04 == person.mUnk08 || person.mUnk04 <= 0 || person.mUnk08 <= 0) {
                person.mUnk08 = lbl_8087EE68->FindMovePointInDirection(
                    person.mUnk04, person.mUnk0C, person.mUnk24.y, (*mTypes)[person.mTypeNo].mCharaId, 360.0f,
                    100.0f, 10000.0f, 0, 1);
                if (person.mUnk08 != 0 && person.mUnk04 != person.mUnk08) {
                    int next = scene->GetNextPoint(person.mUnk04, person.mUnk08);
                    person.mDPos = scene->GetRandomMovePosition(next);
                    person.mUnk24 = (person.mDPos - person.mUnk0C).GetNormalize();
                }
            } else {
                float radius = scene->GetMovePointByNo(person.mUnk08)->mRadius;
                float radiusSq = radius * radius;
                if ((person.mDPos - person.mUnk0C).GetSquareLength() < radiusSq) {
                    person.mUnk04 = scene->GetNextPoint(person.mUnk04, person.mUnk08);
                    person.mDPos = scene->GetRandomMovePosition(person.mUnk04);
                    person.mUnk24 = (person.mDPos - person.mUnk0C).GetNormalize();
                } else {
                    person.mUnk0C += person.mUnk24 * (*mTypes)[person.mTypeNo].mUnk10;
                }
            }
        } else {
            person.mUnk0C = person.mUnk30->mPosition;
        }
    }
}

void CrowdSimulation::Draw() {}

// Removed by the linker. Reconstructed from the text at 0x8073CD39 and the unused members at +0x48 and +0x4C; the name and body are not proven.
bool CrowdSimulation::LoadFile(const char* name) {
    unsigned int size = 0;
    char* data = atn::FileReadBuffer(name, size, false);
    if (data == 0 || size > sizeof(mUnk4C)) {
        OSReport("Error reading crowd file '%s'", name);
        atn::FileFreeBuffer(data, false);
        return false;
    }
    memcpy(mUnk4C, data, size);
    mUnk48 = size;
    atn::FileFreeBuffer(data, false);
    return true;
}
