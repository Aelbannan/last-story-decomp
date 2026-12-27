#include "Event/BehaviorFollow.h"
#include "Event/Action.h"
#include "Event/Actor.h"
#include "Event/Sequence.h"

#include "CharaTask.h"
#include "atn/MatrixUtil.h"
#include "atn/Vector3.h"

using atn::Vector3;

namespace Event {

// The actor whose section runs the action.
inline Actor* FindActor(Action* action) {
    Section* section = action->fn_805381A4();
    Sequence* sequence = action->fn_805381CC();
    return sequence->fn_80551D24().Find(section->fn_80224618());
}

int BehaviorFollow::vfunc1(Action* action, int mode) {
    switch (mode) {
    case 0: {
        Actor* actor = FindActor(action);
        if (actor->GetChara() != 0) {
            Vector3 vec = action->fn_805382C0(1);
            float velocity = action->GetParamFloat(5);
            CharaPointMove* pointMove = &actor->GetChara()->mAIData.mPointMove;
            pointMove->fn_80128A30(vec, vec, 0.0f, 8);
            pointMove->mUnk28 = velocity;
            pointMove->fn_801255C8();
            actor->SetUnk18Bit29(0);
        }
        break;
    }
    case 6: {
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(action->GetParam(1)->fn_80551D70());
        if (actor->GetState() == 6) {
            action->fn_80538DC8(2);
        }
        break;
    }
    }
    return 0;
}

int BehaviorFollow::vfunc0(Action* action) {
    Actor* actor = FindActor(action);
    CharaTask* chara = actor->GetChara();
    if (chara == 0) {
        if (actor->GetUnk18Bit29() != 1) {
            actor->SetUnk18Bit29(1);
        }
        return 0;
    }
    CharaPointMove* pointMove = &chara->mAIData.mPointMove;
    if (actor->GetUnk18Bit29() == 1) {
        Vector3 vec = action->fn_805382C0(1);
        float dist = action->GetParamFloat(5);
        if ((vec - actor->fn_80010374()).GetSquareLength() > dist * dist) {
            pointMove->fn_80128A30(vec, vec, 0.0f, 8);
            pointMove->mUnk28 = dist;
            pointMove->fn_801255C8();
            actor->SetUnk18Bit29(0);
        }
    }
    Vector3 localVec = chara->mRotation;
    float scale = 0.0f;
    if (actor->GetUnk18Bit29() != 1) {
        if (pointMove->mUnk2C != 0) {
            actor->SetUnk18Bit29(1);
        }
        pointMove->mUnk30 = action->fn_805382C0(1);
        pointMove->fn_80126214();
        Vector3 cur = pointMove->mUnk58;
        scale = cur.fn_8000D3A4();
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        if (scale > 0.10000000149011612f) {
            localVec = atn::fn_80011034(cur.GetNormalize());
        }
    } else {
        Vector3 diff = pointMove->mUnk30 - chara->mPosition;
        if (!(atn::fn_80011220(diff.GetSquareLength()) < FLT_EPSILON)) {
            localVec = atn::fn_80011034(diff.GetNormalize());
        }
    }
    float factor = (action->GetParamInt(6) == 0) ? 0.5f : 1.0f;
    scale *= factor;
    chara->fn_8013CB68(scale, localVec, 1.0f, 0);
    return 0;
}

}  // namespace Event
