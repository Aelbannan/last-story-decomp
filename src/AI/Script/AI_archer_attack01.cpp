#include "AI/Script/AI_archer_attack01.h"

extern "C" int fn_8001BEB0(unsigned int value);
extern "C" int fn_8001FB08();

struct ArcherSourceState {
    unsigned int mFields[13];
};

struct ArcherState {
    unsigned int mFields[9];
};

extern ArcherSourceState lbl_807C68C0;
extern ArcherState lbl_807C6A40;

namespace AI {
namespace Script {

int AI_archer_attack01::getStartState() {
    lbl_807C6A40.mFields[7] = lbl_807C68C0.mFields[12];
    lbl_807C6A40.mFields[8] = 0x5A;
    lbl_807C6A40.mFields[0] = 1;
    int result = 1;
    if (fn_8001BEB0(lbl_807C68C0.mFields[0]) != 0) {
        result = 7;
    }
    return result;
}

int AI_archer_attack01::updateState() {
    return -1;
}

int AI_archer_attack01::getTargetId() {
    return -1;
}

int AI_archer_attack01::getActionId() {
    return -1;
}

int AI_archer_attack01::updateAttack() {
    return -1;
}

int AI_archer_attack01::updateMove() {
    return -1;
}

int AI_archer_attack01::executeAttack() {
    return -1;
}

int AI_archer_attack01::updatePosition() {
    return -1;
}

int AI_archer_attack01::checkRange() {
    return -1;
}

int AI_archer_attack01::finishAction() {
    return -1;
}

int AI_archer_attack01::getMoveTarget() {
    return -1;
}

int AI_archer_attack01::getSkillId() {
    return -1;
}

int AI_archer_attack01::getItemId() {
    return -1;
}

int AI_archer_attack01::getSubState() {
    return -1;
}

int AI_archer_attack01::checkState() {
    if (fn_8001FB08() == 0) {
        lbl_807C6A40.mFields[0] = 1;
        return 0;
    }
    int state;
    if ((int)lbl_807C6A40.mFields[4] >= 1) {
        state = -1;
    } else {
        lbl_807C6A40.mFields[0] = 1;
        state = 1;
    }
    if (state == 1) {
        lbl_807C6A40.mFields[0] = 1;
        return 1;
    }
    return -1;
}

int AI_archer_attack01::getDefaultTarget() {
    return -1;
}

int AI_archer_attack01::getDefaultAction() {
    return -1;
}

int AI_archer_attack01::getDefaultMove() {
    return -1;
}

int AI_archer_attack01::getDefaultSkill() {
    return -1;
}

int AI_archer_attack01::getDefaultItem() {
    return -1;
}

int AI_archer_attack01::getDefaultState() {
    return -1;
}

int AI_archer_attack01::getDefaultSubState() {
    return -1;
}

}  // namespace Script
}  // namespace AI
