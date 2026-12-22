#include "AIManager.h"

namespace Event {
struct GameSettingState;
}

extern "C" {
extern float lbl_808806BC;

void fn_8001C1B8();
void fn_80018834(AIManager* manager);
}

AIManager::Entry::~Entry() {}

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

