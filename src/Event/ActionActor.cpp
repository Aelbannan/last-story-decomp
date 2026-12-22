#include "Event/ActionActor.h"

#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "atn/ModelBase.h"
#include "std/ios_base/Init.h"

extern "C" float PSVECMag(const atn::Vector3* vec);
extern "C" void fn_80011E98(Event::Actor* actor, int, Event::Sequence* sequence, int, int, int, float);
extern "C" void fn_80097750(atn::ModelBase* model, const atn::Vector3& direction, int length, float, float);
extern "C" void fn_80551198(Event::Action* action, Event::Manager* manager, float frame);

// Turns a displacement that takes some frames into a velocity.
extern "C" void fn_8055110C(atn::Vector3* displacement, float frames) {
    float length = PSVECMag(displacement);
    if (length > 0.0f) {
        float velocity = length / frames;
        float step = Event::Manager::s_Instance->mFrameStep;
        velocity = velocity * step;
        PSVECNormalize((const Vec*)displacement, (Vec*)displacement);
        displacement->x *= velocity;
        displacement->y *= velocity;
        displacement->z *= velocity;
    }
}

namespace Event {

int ActionActorPosition::vfunc0(Action* action) {
    int fadeIn = action->mFadeIn;
    int start = action->mStartFrame;
    Sequence* sequence = action->fn_805381CC();
    float remaining = (float)(start + fadeIn);
    remaining -= sequence->mUnk198;
    if (remaining < Manager::s_Instance->mFrameStep) {
        remaining = 0.0f;
    }
    fn_80551198(action, Manager::s_Instance, remaining);
    return 0;
}

int ActionActorFacial::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        Channel* channel = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->mActors.Find(channel->mUnk10);
        int param0 = action->GetParamInt(0);
        float param1 = action->GetParamFloat(1);
        float param2 = (float)action->GetParamInt(2);
        int param4 = action->GetParamInt(4);
        int param5 = action->GetParamInt(5);
        int param6 = action->GetParamInt(6);
        fn_80011E98(actor, param0, sequence, param4, param5, param6, action->GetParamFloat(7));
    }
    return 0;
}

int ActionActorWind::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Channel* channel = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        int id = channel->mUnk10;
        Actor* actor = sequence->mActors.Find(id);
        atn::ModelBase* model = fn_8001296C(actor);
        if (model != 0) {
            atn::Vector3 direction;
            direction = action->fn_80538B1C(0);
            float param3 = action->GetParamFloat(3);
            float param4 = action->GetParamFloat(4);
            fn_80097750(model, direction, action->GetLength(), param4, param3);
        }
        break;
    }
    case MODE_IMPORT:
        action->fn_80538FD8(0);
        break;
    }
    return 0;
}

}  // namespace Event
