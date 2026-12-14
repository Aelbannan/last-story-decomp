#pragma once
#ifndef AI_SCRIPT_AI_ARCHER_ATTACK01_H
#define AI_SCRIPT_AI_ARCHER_ATTACK01_H

#include "AI/Script/CharaAi.h"

namespace AI {
namespace Script {

class AI_archer_attack01 : public AI::Script::CharaAi {
public:
    virtual int getStartState();
    virtual int updateState();
    virtual int getTargetId();
    virtual int getActionId();
    virtual int updateAttack();
    virtual int updateMove();
    virtual int executeAttack();
    virtual int updatePosition();
    virtual int checkRange();
    virtual int finishAction();
    virtual int getMoveTarget();
    virtual int getSkillId();
    virtual int getItemId();
    virtual int getSubState();
    virtual int checkState();

    int getDefaultTarget();
    int getDefaultAction();
    int getDefaultMove();
    int getDefaultSkill();
    int getDefaultItem();
    int getDefaultState();
    int getDefaultSubState();
};

}  // namespace Script
}  // namespace AI

#endif  // AI_SCRIPT_AI_ARCHER_ATTACK01_H
