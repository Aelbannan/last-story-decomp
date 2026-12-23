#include "AIManager.h"

#include <string.h>

#include "MemoryTag.h"

extern "C" {
void fn_8001C1B4();
void fn_8001C1B8();
void fn_805B3518(atn::Task* parent);
void fn_80018834(AIManager* manager);
}

AIManager* AIManager::SetTask(atn::Task* parent) {
    if (lbl_8087EE68 == 0) {
        lbl_8087EE68 = new (MEMORY_TAG_3, "", "", 0) AIManager(parent);
    }
    return lbl_8087EE68;
}

AIManager::AIManager(atn::Task* parent)
    : atn::Task(parent),
      mUnk48(0),
      mUnk4C(0),
      mUnk50(0),
      mUnk54(0),
      mUnk58(0),
      mUnk78(0),
      mUnk7C(0),
      mUnk80(0),
      mUnk84(0),
      mUnk88(0),
      mUnk8C(0),
      mUnk90(0),
      mUnk94(0.0f),
      mUnk98(1),
      mUnkDC(0),
      mUnk7D0(-1),
      mUnk7D4(450),
      mUnk7D8(1) {
    fn_8001C1B4();
    atn::MindowsFolder* folder = mFolder.CreateFolder("AIManager");
    folder->AddBool("DebugMode", &mUnk50, 0, 0);
    folder->AddBool("DrawHate", &mUnk54, 0, 0);
    atn::MindowsFolder* target = folder->AddFolder("Target");
    target->AddInt("AttackTargetFrame", &mUnk7D0, -1, 9999, 1, 0, 0);
    target->AddInt("SupportTargetFrame", &mUnk7D4, -1, 9999, 1, 0, 0);
    target->AddBool("OffensiveWithTarget", &mUnk7D8, 0, 0);
    memset(mUnk9C, 0, sizeof(mUnk9C));
    fn_805B3518(this);
}

AIManager::~AIManager() {
    lbl_8087EE68 = 0;
    fn_8001C1B8();
}

bool AIManager::Query() {
    if (IsChildTaskAllQueried() == 0) {
        return false;
    }
    SetTaskPause(1);
    return true;
}

