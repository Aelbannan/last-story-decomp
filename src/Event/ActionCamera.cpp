#include "Event/ActionCamera.h"

#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "MapManager.h"
#include "atn/MatrixUtil.h"
#include "atn/Model.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/SoundManager.h"

#include <boost/bind.hpp>

extern "C" {
extern const atn::Vector3 lbl_807C7030;
}

namespace Event {

int ActionCameraMode::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        int type = action->GetParamInt(0);
        int param1 = action->GetParamInt(1);
        int param2 = action->GetParamInt(2);
        Camera* camera = &Manager::s_Instance->mCameras[section->mUnk10];
        camera->fn_80112918(param1, action->mFadeIn, param2);
        if (type != 1) {
            Manager::s_Instance->fn_80481818();
        }
        if (type == 0) {
            Actor* actor = sequence->mActors.Find(action->GetParamInt(3));
            int node = action->GetParamInt(4);
            atn::Vector3 position;
            position.x = action->GetParamFloat(5);
            position.y = action->GetParamFloat(6);
            position.z = action->GetParamFloat(7);
            if (actor->mState == 6) {
                position = sequence->fn_80541BDC(position);
            }
            Actor* targetActor = sequence->mActors.Find(action->GetParamInt(8));
            int targetNode = action->GetParamInt(9);
            atn::Vector3 target;
            target.x = action->GetParamFloat(10);
            target.y = action->GetParamFloat(11);
            target.z = action->GetParamFloat(12);
            if (targetActor->mState == 6) {
                target = sequence->fn_80541BDC(target);
            }
            float angle = atn::math::DegreeToRadian(action->GetParamFloat(13));
            int param14 = action->GetParamInt(14);
            int curve = action->GetParamInt(15);
            bool isFading = action->mFadeIn > 0;
            camera->fn_80112F5C(Camera::Place(actor, node, position, 0),
                        Camera::Place(targetActor, targetNode, target, 0), param14 == 0, isFading, curve, angle);
        } else if (type == 1) {
            Actor* actor = sequence->mActors.Find(action->GetParamInt(3));
            int node = action->GetParamInt(4);
            atn::Vector3 position;
            position.x = action->GetParamFloat(5);
            position.y = action->GetParamFloat(6);
            position.z = action->GetParamFloat(7);
            if (actor->mState == 6) {
                position = sequence->fn_80541BDC(position);
            }
            float angleX = atn::math::DegreeToRadian(action->GetParamFloat(8));
            float angleY = atn::math::DegreeToRadian(action->GetParamFloat(9));
            int param10 = action->GetParamInt(10);
            action->GetParamInt(11);
            int param12 = action->GetParamInt(12);
            int isHead = action->GetParamInt(13);
            camera->fn_8011375C(Camera::Place(actor, node, position, 0), param12 == 0, angleX, angleY, 0.035f);
            camera->mUnk640 = isHead;
            if (isHead) {
                atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                direction.fn_80011410(atn::GetRotationMatrix(*actor->fn_8001296C()->GetNodeMatrix("head")));
                camera->SetUnk274(direction);
            } else {
                camera->SetUnk274(actor->fn_800112E0());
            }
            if (param10 == 0) {
                Manager::s_Instance->fn_804816F4();
            }
        } else if (type == 2) {
            Actor* actor = sequence->mActors.Find(action->GetParamInt(3));
            int node = action->GetParamInt(4);
            atn::Vector3 position;
            position.x = action->GetParamFloat(5);
            position.y = action->GetParamFloat(6);
            position.z = action->GetParamFloat(7);
            if (actor->mState == 6) {
                position = sequence->fn_80541BDC(position);
            }
            float angle = atn::math::DegreeToRadian(action->GetParamFloat(8));
            float distance = action->GetParamFloat(9);
            if (distance < 0.01f) {
                distance = 0.01f;
            }
            int param10 = action->GetParamInt(10);
            camera->fn_801139E4(Camera::Place(actor, node, position, 0), param10 == 0, distance, angle);
        } else if (type == 3) {
            camera->fn_801129B4();
        } else if (type == 4) {
            Path* path = sequence->mPaths.Find(action->GetParamInt(3));
            if (path == 0) {
                break;
            }
            Path* targetPath = sequence->mPaths.Find(action->GetParamInt(4));
            if (targetPath == 0) {
                break;
            }
            Actor* actor = sequence->mActors.Find(action->GetParamInt(5));
            int node = action->GetParamInt(6);
            atn::Vector3 position;
            position.x = action->GetParamFloat(7);
            position.y = action->GetParamFloat(8);
            position.z = action->GetParamFloat(9);
            if (actor->mState == 6) {
                position = sequence->fn_80541BDC(position);
            }
            float angle = atn::math::DegreeToRadian(action->GetParamFloat(10));
            int curve = action->GetParamInt(11);
            int param12 = action->GetParamInt(12);
            camera->fn_80113CD4(Camera::Place(0, 0, lbl_807C7030, path),
                        Camera::Place(actor, node, position, targetPath), curve, param12 == 0, angle);
        } else if (type == 5) {
            Path* path = sequence->mPaths.Find(action->GetParamInt(3));
            if (path == 0) {
                break;
            }
            Path* targetPath = sequence->mPaths.Find(action->GetParamInt(4));
            if (targetPath == 0) {
                break;
            }
            Actor* actor = sequence->mActors.Find(action->GetParamInt(5));
            int node = action->GetParamInt(6);
            atn::Vector3 position;
            position.x = action->GetParamFloat(7);
            position.y = action->GetParamFloat(8);
            position.z = action->GetParamFloat(9);
            if (actor->mState == 6) {
                position = sequence->fn_80541BDC(position);
            }
            float angle = atn::math::DegreeToRadian(action->GetParamFloat(10));
            int curve = action->GetParamInt(11);
            float speed = action->GetParamFloat(12) / (action->mEndFrame - action->mStartFrame);
            float start = action->GetParamFloat(13);
            int param14 = action->GetParamInt(14);
            camera->fn_801140A0(path, Camera::Place(actor, node, position, targetPath), curve, param14 == 0, speed,
                        start, angle);
        }
        break;
    }
    case MODE_END:
    case MODE_STOP: {
        Section* section = action->fn_805381A4();
        Camera& camera = Manager::s_Instance->mCameras[section->mUnk10];
        Manager::s_Instance->fn_8048C884(camera.mInterpolationCurve);
        int type = action->GetParamInt(0);
        if (type == 1) {
            if (action->GetParamInt(11) == 0) {
                Manager::s_Instance->fn_804817D4();
            }
        } else if (type == 0 || type == 4 || type == 5) {
            Manager::s_Instance->fn_8048BD64(camera.mPathCurve);
        }
        break;
    }
    case MODE_IMPORT: {
        Sequence* sequence = action->fn_805381CC();
        int type = action->GetParamInt(0);
        if (type == 0) {
            if (sequence->mActors.Find(action->GetParamInt(3))->mState == 6) {
                action->fn_80538DC8(5);
            }
            if (sequence->mActors.Find(action->GetParamInt(8))->mState == 6) {
                action->fn_80538DC8(10);
            }
        } else if (type == 1) {
            if (sequence->mActors.Find(action->GetParamInt(3))->mState == 6) {
                action->fn_80538DC8(5);
            }
        } else if (type == 2) {
            if (sequence->mActors.Find(action->GetParamInt(3))->mState == 6) {
                action->fn_80538DC8(5);
            }
        }
        break;
    }
    }
    return 0;
}

int ActionCameraMode::vfunc0(Action* action) {
    Sequence* sequence = action->fn_805381CC();
    Section* section = action->fn_805381A4();
    float frame = sequence->mUnk198;
    int start = action->mStartFrame;
    int type = action->GetParamInt(0);
    int length;
    if (type == 0) {
        length = action->mFadeIn;
        if (length <= 0) {
            return 0;
        }
        Manager::s_Instance->mCameras[section->mUnk10].fn_801129C0((frame - start) / length);
    } else if (type == 4) {
        length = action->mEndFrame - start;
        if (length <= 0) {
            return 0;
        }
        Manager::s_Instance->mCameras[section->mUnk10].fn_801129C0((frame - start) / length);
    }
    return 0;
}

int ActionCameraShake::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Manager::s_Instance->fn_80481818();
        Section* section = action->fn_805381A4();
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
        Manager::s_Instance->mCameras[section->mUnk10].fn_8011462C(1, position, rotation, param3, param7);
        break;
    }
    case MODE_END:
    case MODE_STOP: {
        Section* section = action->fn_805381A4();
        Manager::s_Instance->mCameras[section->mUnk10].fn_8011462C(0, lbl_807C7030, lbl_807C7030, 0.0f, 0.0f);
        break;
    }
    }
    return 0;
}

int ActionCameraSetting::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        Manager::s_Instance->fn_80481818();
        Section* section = action->fn_805381A4();
        if (action->GetParamInt(0) != 0) {
            Manager::s_Instance->mCameras[section->mUnk10].fn_80112840();
        }
    }
    return 0;
}

int ActionCameraSetting::vfunc0(Action* action) {
    Section* section = action->fn_805381A4();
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
    Camera* camera = &Manager::s_Instance->mCameras[section->mUnk10];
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
    // The game reads the two last parameters and compares them, but it stores no result.
    float param3 = action->GetParamFloat(3);
    if (0.0f != param3) {
        float result = rate * param3;
    }
    float param4 = action->GetParamFloat(4);
    if (0.0f != param4) {
        float result = rate * param4;
    }
    return 0;
}

// Fog of a scene, with the parameters of the action. Inlined in 0x8055BB0C and 0x8055BCAC; the name is descriptive.
static inline void SetFog(atn::Scene* scene, const Action* action) {
    if (action->GetParamInt(1) != 0) {
        scene->mFog.mMode = action->GetParamInt(2) + 1;
        scene->mFog.mStart = action->GetParamFloat(3);
        scene->mFog.mEnd = action->GetParamFloat(4);
        scene->mFog.mColor = atn::Color((unsigned int)action->GetParamInt(5));
    } else {
        scene->mFog.mMode = 0;
    }
}

// The fog of the area, with the parameters of the action.
void ActionCameraEffect::fn_8055BB0C(MapArea* area, const void* data) {
    const Action* action = (const Action*)data;
    SetFog(&area->mScene, action);
}

void ActionCameraEffect::fn_8055BC60(MapArea* area, void* param) {
    area->mScene.mUnk1F8 = *(atn::RenderConfig::Haze*)param;
}

int ActionCameraEffect::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START:
        Manager::s_Instance->fn_80481818();
        action->fn_805381A4();
        switch (action->GetParam(0)->fn_80551D2C()) {
        case 1: {
            int enabled = action->GetParam(1)->fn_80224610();
            if (enabled != 0) {
                atn::RenderConfig::Bloom bloom = atn::RenderConfig::instance_->mBloom;
                bloom.mEnabled = enabled;
                bloom.mColor[0] = atn::Color((unsigned int)action->GetParam(2)->fn_80551D2C());
                for (int i = 0; i < 3; i++) {
                    bloom.mBias[i] = action->GetParam(i + 3)->fn_80551D2C();
                }
                for (int i = 0; i < 3; i++) {
                    bloom.mScale[i] = action->GetParam(i + 6)->fn_80551D2C();
                }
                bloom.mStrength = action->GetParam(9)->fn_80551D2C();
                if (bloom.mStrength < 0) {
                    bloom.mStrength = 0;
                }
                if (bloom.mStrength > 128) {
                    bloom.mStrength = 128;
                }
                atn::RenderConfig::instance_->SetBloom(bloom);
            } else {
                atn::RenderConfig::instance_->mBloom.mEnabled = enabled;
            }
            break;
        }
        case 2: {
            atn::Scene* scene = atn::RenderManager::instance_->fn_800C16B4();
            SetFog(scene, action);
            MapManager::instance_->fn_80491528(boost::bind(&ActionCameraEffect::fn_8055BB0C, this, _1, _2), action);
            break;
        }
        case 3:
            action->mWork.mInt = 0;
            break;
        case 4: {
            atn::RenderConfig::Unk374 param;
            param.mEnabled = 1;
            param.mColor = atn::Color((unsigned int)action->GetParam(1)->fn_80551D2C());
            param.mAngle = action->GetParamFloat(2);
            param.mScale = action->GetParamFloat(3);
            param.mZoom = MIN(MAX(action->GetParamFloat(4), -1.0f), 0.05f);
            atn::RenderConfig::instance_->SetUnk374(param);
            break;
        }
        case 5: {
            atn::RenderConfig::Rain param;
            param.mUnk00 = action->GetParam(1)->fn_80551D2C();
            param.mUnk0C = action->GetParamFloat(2);
            param.mUnk08 = action->GetParamFloat(3);
            atn::RenderConfig::instance_->mRain = param;
            break;
        }
        case 6: {
            atn::RenderConfig::Haze param;
            param.mEnabled = action->GetParam(1)->fn_80551D2C();
            param.mWarp = action->GetParamFloat(2);
            atn::Vector2 value;
            value.x = action->GetParamFloat(3);
            value.y = action->GetParamFloat(4);
            if (value.x <= 0.0f) {
                value.x = 0.01f;
            }
            if (value.y <= 0.0f) {
                value.y = 0.01f;
            }
            param.mScale = value;
            value.x = action->GetParamFloat(5);
            value.y = action->GetParamFloat(6);
            param.mScroll = value;
            value.x = action->GetParamFloat(7);
            value.y = action->GetParamFloat(8);
            param.mPosition = value;
            value.x = action->GetParamFloat(9);
            value.y = action->GetParamFloat(10);
            param.mSize = value;
            atn::Vector4 rect;
            rect.x = action->GetParamFloat(11);
            rect.y = action->GetParamFloat(12);
            rect.z = action->GetParamFloat(13);
            rect.w = action->GetParamFloat(14);
            param.mFade = rect;
            atn::RenderManager::instance_->fn_800C16B4()->mUnk1F8 = param;
            MapManager::instance_->fn_80491528(boost::bind(&ActionCameraEffect::fn_8055BC60, this, _1, _2), &param);
            break;
        }
        case 7: {
            action->mWork.mInt = 0;
            unsigned int color = action->GetParam(1)->fn_80551D2C();
            Manager::s_Instance->fn_8047F8A4(-1.0f);
            Manager::s_Instance->fn_8047F850(action->mFadeIn, color & 0x00FFFFFF, color | 0xFF000000);
            if (action->fn_805381CC()->mUnk190 == 5406 && action->mFadeIn > 0 && atn::SoundManager::instance_ != 0) {
                atn::SoundManager::instance_->SetPauseAll(1, 4, action->mFadeIn - 30);
            }
            break;
        }
        }
        break;
    case MODE_FADE_OUT:
        if (action->GetParam(0)->fn_80551D2C() == 7) {
            unsigned int color = action->GetParam(1)->fn_80551D2C();
            Manager::s_Instance->fn_8047F8A4(-1.0f);
            Manager::s_Instance->fn_8047F850(action->mFadeOut, color | 0xFF000000, color & 0x00FFFFFF);
        }
        break;
    case MODE_END:
        switch (action->GetParam(0)->fn_80551D2C()) {
        case 0:
            Manager::s_Instance->SaveMotionBlur();
            break;
        case 4: {
            atn::RenderConfig::Unk374 param;
            atn::RenderConfig::instance_->SetUnk374(param);
            break;
        }
        case 7: {
            Sequence* sequence = action->fn_805381CC();
            if (sequence == 0 || (sequence->mUnk190 != 3207 &&
                                  (sequence->mUnk190 != 4021 || sequence->fn_80541214() == 0 ||
                                   sequence->fn_80541214()->mUnk0C != 14))) {
                Manager::s_Instance->fn_8047F8A4(-100.0f);
            }
            if (action->fn_805381CC()->mUnk190 == 5406 && action->mFadeIn > 0 && atn::SoundManager::instance_ != 0) {
                atn::SoundManager::instance_->StopAll(0, 0);
            }
            break;
        }
        }
        break;
    }
    return 0;
}

int ActionCameraEffect::vfunc0(Action* action) {
    Sequence* sequence = action->fn_805381CC();
    float frame = sequence->mUnk198;
    int fadeIn = action->fn_80223EB8();
    int fadeOut = action->fn_80223EC0();
    int start = action->fn_802239F8();
    int end = action->fn_80223A00();
    switch (action->GetParamInt(0)) {
    case 0: {
        const atn::RenderConfig::MotionBlur& last = Manager::s_Instance->mUnk1DC0;
        atn::RenderConfig::MotionBlur blur;
        blur.mUnk00 = action->GetParamInt(1);
        float remaining = start + fadeIn - frame;
        float rate = remaining > 0.0f ? 1.0f - remaining / fadeIn : 1.0f;
        blur.mUnk0C = action->GetParamFloat(2);
        blur.mUnk10 = action->GetParamFloat(3);
        blur.mUnk0C = rate * (blur.mUnk0C - last.mUnk0C) + last.mUnk0C;
        blur.mUnk10 = rate * (blur.mUnk10 - last.mUnk10) + last.mUnk10;
        atn::RenderConfig::instance_->SetMotionBlur(blur);
        break;
    }
    case 3:
        if (action->mWork.mInt == 0) {
            if (fadeIn == 0) {
                fadeIn = end - start;
            }
            if (Manager::s_Instance->fn_8047F6B0(fadeIn) == 3) {
                action->mWork.mInt = 1;
            }
        }
        break;
    case 4: {
        atn::RenderConfig::Unk374 param;
        param.mEnabled = 1;
        param.mColor = atn::Color((unsigned int)action->GetParamInt(1));
        param.mAngle = action->GetParamFloat(2);
        param.mScale = action->GetParamFloat(3);
        float zoom = action->GetFadeRate(frame, start, end) * (1.0f + action->GetParamFloat(4));
        param.mZoom = MIN(MAX(zoom - 1.0f, -1.0f), 0.05f);
        atn::RenderConfig::instance_->SetUnk374(param);
        break;
    }
    case 7:
        if (fadeIn >= frame - start || fadeOut >= end - frame) {
            break;
        }
        if (action->mWork.mInt == 0) {
            unsigned int color = action->GetParamInt(1);
            color |= 0xFF000000;
            Manager::s_Instance->fn_8047F8A4(-1.0f);
            Manager::s_Instance->fn_8047F850(end - fadeOut - (start + fadeIn), color, color);
            action->mWork.mInt = 1;
        }
        break;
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
        Manager::s_Instance->fn_80481818();
        Section* section = action->fn_805381A4();
        if (action->GetParamInt(0) != 0) {
            float param1 = action->GetParamFloat(1);
            float param2 = action->GetParamFloat(2);
            float param3 = action->GetParamFloat(3);
            float param4 = action->GetParamFloat(4);
            int type = action->GetParamInt(5);
            int clearFar = action->GetParamInt(6);
            float param7 = sFocusTypes[type].mUnk00;
            float param8 = sFocusTypes[type].mUnk04;
            Manager::s_Instance->mCameras[section->mUnk10].fn_8011447C(action->mFadeIn, clearFar, param1, param2,
                        param3, param4, param8, param7);
        } else {
            Manager::s_Instance->mCameras[section->mUnk10].fn_80114468();
        }
    }
    return 0;
}

int ActionCameraMotion::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Manager::s_Instance->fn_80481818();
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        int id = action->GetParamInt(0);
        float param1 = action->GetParamFloat(1);
        float param2 = action->GetParamFloat(2);
        float param3 = action->GetParamFloat(3);
        int param4 = action->GetParamInt(4);
        atn::XSCAObject* motion = sequence->mCameras.Find(id)->GetXsca();
        Manager::s_Instance->mCameras[section->mUnk10].SetMotion(motion, param1, param2, param3, param4);
        float frame = sequence->mUnk198;
        Manager::s_Instance->mCameras[section->mUnk10].SetMotionFade(action->mFadeIn + (action->mStartFrame - frame));
        break;
    }
    case MODE_FADE_OUT: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        float frame = sequence->mUnk198;
        float frames = action->mFadeIn + (action->mEndFrame - action->mFadeOut - frame);
        Manager::s_Instance->mCameras[section->mUnk10].SetMotionFade(-frames);
        break;
    }
    case MODE_END:
    case MODE_STOP: {
        Section* section = action->fn_805381A4();
        Manager::s_Instance->mCameras[section->mUnk10].SetMotion(0, 1.0f, 1.0f, 1.0f, 0.0f);
        break;
    }
    }
    return 0;
}

int ActionCameraInertia::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Manager::s_Instance->fn_80481818();
        Section* section = action->fn_805381A4();
        float param0 = action->GetParamFloat(0);
        float param1 = action->GetParamFloat(1);
        Manager::s_Instance->mCameras[section->mUnk10].fn_80112974(param0, param1, 1);
        break;
    }
    case MODE_END:
    case MODE_STOP: {
        Section* section = action->fn_805381A4();
        Manager::s_Instance->mCameras[section->mUnk10].fn_80112974(1.0f, 1.0f, 0);
        break;
    }
    }
    return 0;
}

int ActionCameraInertia::vfunc0(Action* action) {
    return 0;
}

}  // namespace Event
