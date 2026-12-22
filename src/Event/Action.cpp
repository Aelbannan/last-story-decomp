#include "Event/Action.h"

#include "Event/Sequence.h"
#include "atn/ModelBase.h"
#include "revolution/MTX.h"

extern "C" const atn::Vector3 lbl_807C7030;

// Description of one type of action, sizeof 0x28 (table 0x80775208). The name is not known.
struct ActionType {
    // One parameter, sizeof 0x18.
    struct Param {
        int mUnk00;            // +0x00
        unsigned int mId;      // +0x04
        int mUnk08[4];         // +0x08
    };

    int mType;           // +0x00
    int mUnk04[4];       // +0x04
    int mParamCount;     // +0x14
    Param* mParams;      // +0x18
    int mSelector;       // +0x1C: parameter that selects the variant, negative if there is none
    int mUnk20;          // +0x20
    Param** mVariants;   // +0x24: descriptions of the parameters from mSelector on
};

extern "C" ActionType* fn_800081C0(int type);

namespace Event {

Action::Action(Section* section, int index)
    : mSection(section), mType(0), mStartFrame(0), mEndFrame(0), mFadeIn(0), mFadeOut(0) {
    fn_805377F4(section->mUnk0C, index);
}

Channel* Action::fn_805381A4() {
    return mSection->mChannel;
}

Channel* Action::fn_805381B0() {
    return mSection->mChannel;
}

Cut* Action::fn_805381BC() {
    return mSection->mChannel->mCut;
}

Sequence* Action::fn_805381CC() {
    return mSection->mChannel->mCut->mSequence;
}

Sequence* Action::fn_805381E0() {
    return mSection->mChannel->mCut->mSequence;
}

// Three parameters as a vector.
atn::Vector3 Action::fn_805381F4(int index) {
    atn::Vector3 result;
    result.x = GetParamFloat(index);
    result.y = GetParamFloat(index + 1);
    result.z = GetParamFloat(index + 2);
    return result;
}

// Position relative to an actor: the actor, then the offset.
atn::Vector3 Action::fn_805382C0(int index) {
    Sequence* sequence = fn_805381CC();
    Actor* actor = sequence->mActors.Find(GetParamInt(index));
    atn::Vector3 offset;
    offset.x = GetParamFloat(index + 1);
    offset.y = GetParamFloat(index + 2);
    offset.z = GetParamFloat(index + 3);
    if (actor->GetState() == 6) {
        return fn_80541BDC(sequence, offset);
    }
    float rotation = fn_80011964(actor);
    atn::Matrix3x4 matrix;
    PSMTXRotRad(matrix.m, 'y', rotation);
    PSMTXMultVec(matrix.m, (const Vec*)&offset, (Vec*)&offset);
    offset += fn_80010374(actor);
    return offset;
}

// Matrix of a node of an actor: the actor, then the node.
atn::Matrix3x4* Action::fn_805389BC(int index) {
    Sequence* sequence = fn_805381CC();
    Actor* actor = sequence->mActors.Find(GetParamInt(index));
    atn::Matrix3x4* result = 0;
    atn::Vector3 position = lbl_807C7030;
    atn::ModelBase* model = fn_80012A1C(actor);
    if (model != 0) {
        result = model->GetNodeMtx(GetParamInt(index + 1));
    }
    return result;
}

// Direction in the space of the sequence.
atn::Vector3 Action::fn_80538B1C(int index) {
    atn::Vector3 direction;
    direction.x = GetParamFloat(index);
    direction.y = GetParamFloat(index + 1);
    direction.z = GetParamFloat(index + 2);
    return fn_80541C98(fn_805381CC(), direction);
}

atn::Vector3 Action::fn_80538C18(int index) {
    atn::Vector3 result;
    result.x = GetParamFloat(index);
    result.y = GetParamFloat(index + 1);
    result.z = GetParamFloat(index + 2);
    return result;
}

void Action::fn_80538CE4(int index, const atn::Vector3& value) {
    SetParam(index, 3, value.x);
    SetParam(index + 1, 3, value.y);
    SetParam(index + 2, 3, value.z);
}

// Turns a position given in the space of the sequence into a world position.
void Action::fn_80538DC8(int index) {
    atn::Vector3 position;
    position.x = GetParamFloat(index);
    position.y = GetParamFloat(index + 1);
    position.z = GetParamFloat(index + 2);
    position = fn_80541BDC(fn_805381CC(), position);
    SetParam(index, 4, position.x);
    SetParam(index + 1, 5, position.y);
    SetParam(index + 2, 6, position.z);
}

// The same for a direction.
void Action::fn_80538FD8(int index) {
    atn::Vector3 direction;
    direction.x = GetParamFloat(index);
    direction.y = GetParamFloat(index + 1);
    direction.z = GetParamFloat(index + 2);
    direction = fn_80541C98(fn_805381CC(), direction);
    SetParam(index, 1, direction.x);
    SetParam(index + 1, 1, direction.y);
    SetParam(index + 2, 1, direction.z);
}

// Index of the parameter with this ID in the description of the action, -1 if there is none.
int Action::fn_805391E8(unsigned int id) {
    ActionType* type = fn_800081C0(mType);
    ActionType::Param* params = type->mParams;
    for (int i = 0; i < type->mParamCount; i++) {
        if (type->mSelector >= 0 && i >= type->mSelector) {
            Param* selector = GetParam(type->mSelector);
            int variant = selector->mInt;
            params = type->mVariants[variant];
        }
        const ActionType::Param* param = &params[i];
        unsigned int paramId = param->mId;
        if (id == paramId) {
            return i;
        }
    }
    return -1;
}

Action::Param* Action::fn_805392C0(unsigned int id) {
    int index = fn_805391E8(id);
    if (index != -1) {
        return GetParam(index);
    }
    return 0;
}

Action::Param* Action::fn_80539334(unsigned int id) {
    int index = fn_805391E8(id);
    if (index != -1) {
        return GetParam(index);
    }
    return 0;
}

// Position of a frame in the action, 0 at the start and 1 at the end.
float Action::fn_805393A8(int frame) {
    int length = mEndFrame - mStartFrame;
    int elapsed = frame - mStartFrame;
    return (float)elapsed / (float)length;
}

// Value of the force curve at a position in the action.
float Action::fn_8053A2EC(float rate) {
    int count = mForcePoints.size();
    if (count == 0) {
        return 1.0f;
    }
    if (rate <= mForcePoints[0].mRate) {
        return mForcePoints[0].mForce;
    }
    if (rate >= mForcePoints[count - 1].mRate) {
        return mForcePoints[count - 1].mForce;
    }
    for (int i = 0; i < count - 1; i++) {
        if (rate <= mForcePoints[i + 1].mRate) {
            float rate0 = mForcePoints[i].mRate;
            float rate1 = mForcePoints[i + 1].mRate;
            if (rate0 == rate1) {
                return 0.5f * (mForcePoints[i].mForce + mForcePoints[i + 1].mForce);
            }
            return (rate - rate0) / (rate1 - rate0) * (mForcePoints[i + 1].mForce - mForcePoints[i].mForce) +
                   mForcePoints[i].mForce;
        }
    }
    return 1.0f;
}

void Action::vfunc1(int index, int value) {
    GetParam(index)->mInt = value;
}

Action::~Action() {}

}  // namespace Event
