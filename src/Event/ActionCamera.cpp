#include "Event/ActionCamera.h"

#include "Event/Manager.h"
#include "Event/Sequence.h"

extern "C" {
extern const atn::Vector3 lbl_807C7030;

void fn_80112840(Event::Camera* camera);
void fn_80112974(Event::Camera* camera, float, float, int);
void fn_801129C0(Event::Camera* camera, float rate);
void fn_8011462C(Event::Camera* camera, int, const atn::Vector3& position, const atn::Vector3& rotation, float, float);
void fn_80114468(Event::Camera* camera);
void fn_8011447C(Event::Camera* camera, int frame, int, float, float, float, float, float, float);
void fn_80481818(Event::Manager* manager);
}

namespace Event {

int ActionCameraMode::vfunc0(Action* action) {
    Sequence* sequence = action->fn_805381CC();
    Channel* channel = action->fn_805381A4();
    float frame = sequence->mUnk198;
    int start = action->mStartFrame;
    int type = action->GetParamInt(0);
    int length;
    if (type == 0) {
        length = action->mFadeIn;
        if (length <= 0) {
            return 0;
        }
        fn_801129C0(&Manager::s_Instance->mCameras[channel->mUnk10], (frame - start) / length);
    } else if (type == 4) {
        length = action->mEndFrame - start;
        if (length <= 0) {
            return 0;
        }
        fn_801129C0(&Manager::s_Instance->mCameras[channel->mUnk10], (frame - start) / length);
    }
    return 0;
}

int ActionCameraShake::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        fn_80481818(Manager::s_Instance);
        Channel* channel = action->fn_805381A4();
        action->fn_805381CC();
        atn::Vector3 position;
        position.x = action->GetParamFloat(0);
        position.y = action->GetParamFloat(1);
        position.z = action->GetParamFloat(2);
        float param3 = action->GetParamFloat(3);
        atn::Vector3 rotation;
        rotation.x = action->GetParamFloat(4);
        rotation.y = action->GetParamFloat(5);
        rotation.z = action->GetParamFloat(6);
        float param7 = action->GetParamFloat(7);
        fn_8011462C(&Manager::s_Instance->mCameras[channel->mUnk10], 1, position, rotation, param3, param7);
        break;
    }
    case MODE_END:
    case MODE_STOP: {
        Channel* channel = action->fn_805381A4();
        fn_8011462C(&Manager::s_Instance->mCameras[channel->mUnk10], 0, lbl_807C7030, lbl_807C7030, 0.0f, 0.0f);
        break;
    }
    }
    return 0;
}

int ActionCameraSetting::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        fn_80481818(Manager::s_Instance);
        Channel* channel = action->fn_805381A4();
        if (action->GetParamInt(0) != 0) {
            fn_80112840(&Manager::s_Instance->mCameras[channel->mUnk10]);
        }
    }
    return 0;
}

int ActionCameraSetting::vfunc0(Action* action) {
    Channel* channel = action->fn_805381A4();
    Sequence* sequence = action->fn_805381CC();
    float frame = sequence->mUnk198;
    float remaining = action->mStartFrame + action->mFadeIn - frame;
    float rate;
    if (remaining > 0.0f) {
        rate = Manager::s_Instance->mFrameStep / remaining;
        if (rate > 1.0f) {
            rate = 1.0f;
        }
    } else {
        rate = 1.0f;
    }
    Camera* camera = &Manager::s_Instance->mCameras[channel->mUnk10];
    float angle = action->GetParamFloat(1);
    if (0.0f != angle) {
        float current = camera->mAngleOfView;
        float target = 0.017453292f * angle;
        float result = rate * (target - current) + current;
        camera->mUnk1FC = result;
        camera->mAngleOfView = result;
    }
    float param2 = action->GetParamFloat(2);
    if (0.0f != param2) {
        float current = camera->mAspectRate;
        camera->mAspectRate = rate * (param2 - current) + current;
    }
    if (0.0f != action->GetParamFloat(3)) {
        // Nothing is done with this parameter.
    }
    if (0.0f != action->GetParamFloat(4)) {
        // Nothing is done with this parameter.
    }
    return 0;
}

// Settings of the focus types.
struct FocusType {
    float mUnk00;  // +0x00
    float mUnk04;  // +0x04
};

static FocusType sFocusTypes[5] = {
    {0.5f, 0.5f}, {1.0f, 1.0f}, {1.5f, 1.5f}, {0.1f, 0.1f}, {0.01f, 0.01f},
};

int ActionCameraFocus::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        fn_80481818(Manager::s_Instance);
        Channel* channel = action->fn_805381A4();
        if (action->GetParamInt(0) != 0) {
            float param1 = action->GetParamFloat(1);
            float param2 = action->GetParamFloat(2);
            float param3 = action->GetParamFloat(3);
            float param4 = action->GetParamFloat(4);
            int type = action->GetParamInt(5);
            fn_8011447C(&Manager::s_Instance->mCameras[channel->mUnk10], action->mFadeIn, action->GetParamInt(6), param1,
                        param2, param3, param4, sFocusTypes[type].mUnk04, sFocusTypes[type].mUnk00);
        } else {
            fn_80114468(&Manager::s_Instance->mCameras[channel->mUnk10]);
        }
    }
    return 0;
}

int ActionCameraInertia::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        fn_80481818(Manager::s_Instance);
        Channel* channel = action->fn_805381A4();
        float param0 = action->GetParamFloat(0);
        float param1 = action->GetParamFloat(1);
        fn_80112974(&Manager::s_Instance->mCameras[channel->mUnk10], param0, param1, 1);
        break;
    }
    case MODE_END:
    case MODE_STOP: {
        Channel* channel = action->fn_805381A4();
        fn_80112974(&Manager::s_Instance->mCameras[channel->mUnk10], 1.0f, 1.0f, 0);
        break;
    }
    }
    return 0;
}

int ActionCameraInertia::vfunc0(Action* action) {
    return 0;
}

}  // namespace Event
