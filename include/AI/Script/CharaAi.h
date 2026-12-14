#pragma once
#ifndef AI_SCRIPT_CHARAAI_H
#define AI_SCRIPT_CHARAAI_H

namespace AI {
namespace Script {

class CharaAi {
public:
    virtual int getStartState() = 0;
    virtual int updateState() = 0;
    virtual int getTargetId() = 0;
    virtual int getActionId() = 0;
    virtual int updateAttack() = 0;
    virtual int updateMove() = 0;
    virtual int executeAttack() = 0;
    virtual int updatePosition() = 0;
    virtual int checkRange() = 0;
    virtual int finishAction() = 0;
    virtual int getMoveTarget() = 0;
    virtual int getSkillId() = 0;
    virtual int getItemId() = 0;
    virtual int getSubState() = 0;
    virtual int checkState() = 0;
};

}  // namespace Script
}  // namespace AI

#endif  // AI_SCRIPT_CHARAAI_H
