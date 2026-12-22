#include "AIManager.h"

namespace atn {
class Mindows;
}

namespace Event {
struct GameSettingState;
}

extern "C" {
extern AIManager* lbl_8087EE68;
extern Event::GameSettingState* lbl_8087EFA8;
extern float lbl_808806BC;

int CheckCommonTask__13GimmickCommonFv(atn::Task* task);
void fn_8001C1B8();
void fn_80018834(AIManager* manager);
void DeleteParam__Q23atn7MindowsFPQ23atn13MindowsCommon(atn::Mindows*, atn::MindowsCommon* param);
}

namespace gmk {
extern atn::Mindows* gShakeCameraScriptObject;
}

AIManager::Entry::~Entry() {}

AIManager::~AIManager() {
    lbl_8087EE68 = 0;
    fn_8001C1B8();
    if (&mParam7DC != 0) {
        atn::MindowsCommon* param = mParam7DC;
        if (param != 0 && gmk::gShakeCameraScriptObject != 0) {
            DeleteParam__Q23atn7MindowsFPQ23atn13MindowsCommon(gmk::gShakeCameraScriptObject, param);
        }
    }
}

bool AIManager::Query() {
    if (CheckCommonTask__13GimmickCommonFv(this) == 0) {
        return false;
    }
    SetTaskPause(1);
    return true;
}

