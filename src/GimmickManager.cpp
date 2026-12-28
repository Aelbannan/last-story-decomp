#include "GimmickManager.h"
#include "CharaTask.h"
#include "GimmickCommon.h"
#include "LoadSeTableTask.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "atn/File.h"
#include "gmk/DropItem.h"
#include "gmk/SavePoint.h"

#include <boost/bind.hpp>
#include <stdio.h>
#include <string.h>

GimmickManager* GimmickManager::instance_;

GimmickManager* GimmickManager::SetTask(atn::Task* parent) {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_12, "", "", 0) GimmickManager(parent);
    }
    return instance_;
}

GimmickManager::GimmickManager(atn::Task* parent)
    : atn::Task(parent),
      mHead(0),
      mCount(0),
      mSeTableArg0(2),
      mSeTableArg1(0),
      mSeTableArg2(0),
      mLoadSeTableTask(0),
      mSeTableLoading(0),
      mState(0) {
    mUnk74 = mFolder.CreateFolder("GimmickManager");
    mUnk78.Create(68, MEMORY_TAG_1);
    memset(&mUnk78[0], 0, mUnk78.size() * sizeof(atn::MindowsFolder*));
}

GimmickManager::~GimmickManager() {
    GimmickManager::instance_ = 0;
}

bool GimmickManager::Query() {
    if (mState == 0) {
        mState = 1;
        mUnk80 = gmk::SavePoint::SetTask(this, 63000, -1);
        mUnk80->SetTaskPause(1);
        GimmickCommon* task80 = mUnk80;
        if (mHead != 0) {
            if (mHead == task80) {
                GimmickCommon* next = mHead->mNext;
                if (next != 0) {
                    mHead = next;
                } else {
                    mHead = 0;
                }
            } else {
                mHead->RemoveFromList(task80);
            }
        }
        mUnk84 = gmk::DropItem::SetTask(this, 18000, -1);
        mUnk84->SetTaskPause(1);
        GimmickCommon* task84 = mUnk84;
        if (mHead != 0) {
            if (mHead == task84) {
                GimmickCommon* next = mHead->mNext;
                if (next != 0) {
                    mHead = next;
                } else {
                    mHead = 0;
                }
            } else {
                mHead->RemoveFromList(task84);
            }
        }
    } else if (IsChildTaskAllQueried() != 0) {
        mUnk80->FreezeTask();
        mUnk84->FreezeTask();
        return true;
    }
    return false;
}

void GimmickManager::LoopExecute() {
    if (mSeTableLoading != 0) {
        if (mLoadSeTableTask->IsQueriedTask()) {
            mLoadSeTableTask->DeleteTask();
            mLoadSeTableTask = 0;
            mSeTableLoading = 0;
        }
    }
}

void GimmickManager::Draw() {
}

void GimmickManager::Start(const atn::Task* parent) {
    for (GimmickCommon* p = mHead; p != 0; p = p->mNext) {
        if (p->IsQueriedTask()) {
            if (parent == 0 || p->GetParent() == parent) {
                p->Slot8();
            }
        }
    }
}

void GimmickManager::AddGimmick(GimmickCommon* gimmick) {
    mCount++;
    if (mHead == 0) {
        mHead = gimmick;
    } else {
        mHead->AppendToList(gimmick);
    }
}

void GimmickManager::RemoveGimmick(GimmickCommon* gimmick) {
    if (mHead != 0) {
        if (mHead == gimmick) {
            GimmickCommon* next = mHead->mNext;
            if (next != 0) {
                mHead = next;
            } else {
                mHead = 0;
            }
        } else {
            mHead->RemoveFromList(gimmick);
        }
    }
}

bool GimmickManager::fn_803EE45C(const CharaTask* chara) {
    if (chara == 0 || !chara->fn_8017CB2C()) {
        return false;
    }
    for (GimmickCommon* p = mHead; p != 0; p = p->mNext) {
        if (p->mKind == 6 && p->mState != 1) {
            if (chara->GetScriptID() == p->Slot23(9)) {
                return true;
            }
        }
    }
    return false;
}

void GimmickManager::fn_803EE514() {
    for (GimmickCommon* p = mHead; p != 0; p = p->mNext) {
        p->Slot10();
    }
}

void GimmickManager::fn_803EE560() {
    for (GimmickCommon* p = mHead; p != 0; p = p->mNext) {
        p->Slot11();
    }
}

static inline bool MakeSeTableFileName(char* fileName, int mapType, int mapId, int mapSubId) {
    char groupName[32];
    if (MapTask::GetMapGroupName(groupName, mapType, mapId, mapSubId) != 0) {
        sprintf(fileName, "/database/gimmick/%s_se.csv\0", groupName);
        return true;
    }
    return false;
}

void GimmickManager::LoadSeTable(int mapType, int mapId, int mapSubId) {
    if (mSeTableArg0 == mapType && mSeTableArg1 == mapId && mSeTableArg2 == mapSubId) {
        return;
    }
    char fileName[256];
    if (MakeSeTableFileName(fileName, mapType, mapId, mapSubId)) {
        if (atn::FileExist(fileName)) {
            mSeTable.clear();
            mSeTableLoading = 0;
            mLoadSeTableTask = LoadSeTableTask::SetTask(
                this, fileName, boost::bind(&GimmickManager::AddSeTable, this, _1));
            mSeTableArg0 = mapType;
            mSeTableArg1 = mapId;
            mSeTableArg2 = mapSubId;
            mSeTableLoading = 1;
        }
    }
}

GimmickCommon* GimmickManager::FindGimmick(int id, int no) {
    for (GimmickCommon* p = mHead; p != 0; p = p->mNext) {
        if (id == p->mId && no == p->mNo) {
            return p;
        }
    }
    return 0;
}

atn::MindowsFolder* GimmickManager::GetMindowsFolder(int kind) {
    if (mUnk74 == 0) {
        return 0;
    }
    if (mUnk78[kind] == 0) {
        char name[32];
        sprintf(name, "gm%03d\0", kind);
        mUnk78[kind] = mUnk74->AddFolder(name);
    }
    return mUnk78[kind];
}
