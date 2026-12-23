#include "Event/BehaviorFollow.h"
#include "Event/Action.h"
#include "Event/Actor.h"
#include "Event/Sequence.h"

#include "CharaTask.h"
#include "atn/MatrixUtil.h"
#include "atn/Vector3.h"

using atn::Vector3;

// Rotation around x and y that points along a direction.
inline Vector3 GetHeading(const Vector3& direction) {
    Vector3 normal = direction;
    PSVECNormalize((const Vec*)&normal, (Vec*)&normal);
    return atn::fn_80011034(normal);
}

namespace Event {

// The actor whose section runs the action.
inline Actor* FindActor(Action* action) {
    Section* section = action->fn_805381A4();
    Sequence* sequence = action->fn_805381CC();
    return sequence->mActors.Find(section->fn_80224618());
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
            actor->mUnk18Bit29 = 0;
        }
        break;
    }
    case 6: {
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->mActors.Find(action->GetParamInt(1));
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
        if (actor->mUnk18Bit29 != 1) {
            actor->mUnk18Bit29 = 1;
        }
        return 0;
    }
    CharaPointMove* pointMove = &chara->mAIData.mPointMove;
    if (actor->mUnk18Bit29 != 1) {
        Vector3 vec = action->fn_805382C0(1);
        float dist = action->GetParamFloat(5);
        Vector3 actorPos = actor->fn_80010374();
        Vector3 diff;
        diff.x = vec.x - actorPos.x;
        diff.y = vec.y - actorPos.y;
        diff.z = vec.z - actorPos.z;
        if (PSVECSquareMag((const Vec*)&diff) > dist * dist) {
            pointMove->fn_80128A30(vec, vec, 0.0f, 8);
            pointMove->mUnk28 = dist;
            pointMove->fn_801255C8();
            actor->mUnk18Bit29 = 0;
        }
    }
    Vector3 localVec = chara->mRotation;
    float scale = 0.0f;
    if (actor->mUnk18Bit29 != 1) {
        if (pointMove->mUnk2C != 0) {
            actor->mUnk18Bit29 = 1;
        }
        Vector3 targetVec = action->fn_805382C0(1);
        pointMove->mUnk30 = targetVec;
        pointMove->fn_80126214();
        Vector3 cur = pointMove->mUnk58;
        scale = PSVECMag((const Vec*)&cur);
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        if (scale > 0.10000000149011612f) {
            localVec = GetHeading(cur);
        }
    } else {
        Vector3 diff;
        diff.x = pointMove->mUnk30.x - chara->mPosition.x;
        diff.y = pointMove->mUnk30.y - chara->mPosition.y;
        diff.z = pointMove->mUnk30.z - chara->mPosition.z;
        float diffSq = PSVECSquareMag((const Vec*)&diff);
        if (__fabsf(diffSq) >= 1.1920928955078125e-07f) {
            localVec = GetHeading(diff);
        }
    }
    float factor = (action->GetParamInt(6) == 0) ? 0.5f : 1.0f;
    scale *= factor;
    chara->fn_8013CB68(scale, localVec, 1.0f, 0);
    return 0;
}

}  // namespace Event
