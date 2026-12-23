#include "FinishCamera.h"

#include "CharaTask.h"
#include "Config.h"
#include "GameUI.h"
#include "GameVoice.h"
#include "MP/Manager2.h"
#include "MenuCommonTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "Random.h"
#include "atn/ColliBase.h"
#include "atn/GraphicsDevice.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/XSCAObject.h"
#include "atn/XSCameraAnimation.h"
#include "db/CharaParam.h"
#include "db/Skill.h"

extern atn::ColliList* lbl_8087EE98;
extern "C" {
void fn_8012111C(CharaMotionCommand* command);
}

// Angle of view at the start and at the end of the zoom of two skills. Variables, not constants (.sdata).
float lbl_8087DCE0 = 1.0f;
float lbl_8087DCE4 = 0.3f;
float lbl_8087DCE8 = 1.0f;
float lbl_8087DCEC = 0.3f;

// 0x80378474
FinishCamera::FinishCamera()
    : mUnk000(0), mUnk308(0.0f, 0.0f, 0.0f), mUnk314(0.0f, 0.0f, 0.0f), mUnk35C(0), mUnk360(0), mUnk368(0), mUnk394(0),
      mUnk3A8(0), mUnk3AC(0.0f), mUnk3B0(0.0f), mUnk3B4(0) {
    mUnk2F8 = 0;
    mUnk3A4 = 0;
    mCamera.SetAspectRate(atn::GraphicsDevice::instance_->GetAspect());
    mAngleOfView = 50.0f * (float)M_PI / 180.0f;
    mLength = 25.0f;
    mTargetRatio = 0.5f;
    mOffsetY = 12.0f;
    atn::MindowsFolder* folder = mMindows.CreateFolder("FinishCamera");
    folder->AddFloat("Length", &mLength, 0.0f, 1000.0f, 1.0f, 0, 0);
    folder->AddFloat("TargetRatio", &mTargetRatio, 0.0f, 1.0f, 0.1f, 0, 0);
    folder->AddFloat("OffsetY", &mOffsetY, 0.0f, 100.0f, 1.0f, 0, 0);
    folder->AddRadian("AngleOfView", &mAngleOfView, 0.0f, 360.0f, 1.0f, 0, 0);
}

// 0x80378610
void FinishCamera::fn_80378610(int type, CharaTask* chara, const atn::Vector3& position) {
    mUnk004 = type;
    mUnk210 = chara;
    mUnk2FC = position;
    mUnk2FC.y += mOffsetY;
    mUnk308 = chara->mPosition;
    mUnk314 = chara->mRotation;
}

// 0x8037865C
void FinishCamera::fn_8037865C(CharaTask* chara, const atn::Vector3& position, const atn::Vector3& rotation, int skillNum) {
    Member member;
    member.mChara = chara;
    member.mPosition = position;
    member.mRotation = rotation;
    member.mSkillNum = skillNum;
    if (!mUnk214.full()) {
        mUnk214.push_back(member);
    }
}

// 0x803786F0
void FinishCamera::fn_803786F0() {
    mUnk214.clear();
}

// 0x803786FC
void FinishCamera::fn_803786FC(int frame) {
    atn::Vector3 position;
    atn::Vector3 target;
    atn::Vector3 hit;
    float angle = mAngleOfView;
    mUnk000 = 1;
    mUnk3B4 = 0;
    switch (mUnk004) {
    case TYPE_0:
        target = mUnk308;
        target.y += 6.0f + mOffsetY;
        position.Set(0.0f, 0.0f, mLength);
        position.fn_80011410(
            atn::RotMatrixY(1.2f * (float)M_PI + mUnk314.y - 0.4f * (float)M_PI * RANDOM_RATE()));
        position += target;
        if (lbl_8087EE98->fn_8004ECC0(&hit, target, position, 0x80000000, 0, 0)) {
            position = hit;
        }
        break;
    case TYPE_CHARA:
        target = mUnk210->mPosition;
        target.y += mOffsetY;
        position.Set(0.0f, 0.0f, mLength);
        position.fn_80011410(atn::RotMatrixY(2.0f * (float)M_PI * RANDOM_RATE()));
        position += target;
        if (lbl_8087EE98->fn_8004ECC0(&hit, target, position, 0x80000000, 0, 0)) {
            position = hit;
        }
        break;
    case TYPE_2:
    case TYPE_3:
        if (mUnk35C) {
            const atn::XSCameraAnimation* anim = mUnk35C->GetInstance(0);
            target = mUnk308;
            target += anim->GetTarget(0.0f) * atn::RotMatrixY(mUnk314.y);
            position = mUnk308;
            position += anim->GetPosition(0.0f) * atn::RotMatrixY(mUnk314.y);
        } else {
            target = atn::RenderManager::instance_->GetCamera().GetTarget();
            position = atn::RenderManager::instance_->GetCamera().GetPosition();
        }
        break;
    case TYPE_RESULT:
        target = atn::RenderManager::instance_->GetCamera().GetTarget();
        position = atn::RenderManager::instance_->GetCamera().GetPosition();
        mUnk394 = Config::instance_->mUnk0D0 == 1;
        break;
    case TYPE_RESULT_GROUP:
        target = atn::RenderManager::instance_->GetCamera().GetTarget();
        position = atn::RenderManager::instance_->GetCamera().GetPosition();
        mUnk394 = Config::instance_->mUnk0D0 == 1;
        break;
    }
    mUnk354 = frame;
    mUnk350 = frame;
    mUnk32C = position;
    mUnk344 = target;
    mCamera.SetTarget(target);
    mCamera.SetPosition(position);
    mCamera.SetAngleOfView(angle);
    mCamera.CalcMatrix();
    mUnk358 = 0;
    mUnk364 = 0;
    if (mUnk394) {
        mUnk368->fn_80392C94(mUnk36C);
        mUnk368->SetMode(GameCamera::MODE_BIRD_VIEW);
        mUnk368->fn_803903E0(target, (float)M_PI, 1);
    }
    mUnk398 = 0;
    mUnk3A0 = 1.0f;
    mUnk2F8 = 0;
    mUnk3A4 = 0;
    mUnk3A8 = 0;
}

// 0x80378CAC
void FinishCamera::fn_80378CAC() {
    if (mUnk394) {
        mUnk368->fn_80392C94(mUnk36C);
    }
}

// 0x80378CCC
void FinishCamera::fn_80378CCC() {
    mUnk000 = 0;
    mUnk35C = 0;
    mUnk360 = 0;
    mUnk3AC = 0.0f;
    mUnk3B0 = 0.0f;
    if (mUnk394) {
        mUnk368->fn_80392CE0(mUnk36C);
        mUnk394 = 0;
    }
}

// 0x80378D34: moves the position so that nothing is between it and the target.
static void fn_80378D34(atn::Vector3& position, const atn::Vector3& target, const atn::Vector3& lastPosition, int smooth) {
    atn::ColliEntry entry;
    atn::Vector3 start = target;
    atn::Vector3 end = position;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000008, 0, 0)) {
        position = entry.mUnk04 + entry.mUnk28;
    }
    float step = (target - position).fn_8000D3A4() / 4.0f;
    atn::Vector3 current = target;
    atn::Vector3 next;
    atn::Vector3 move;
    atn::Vector3 zero;
    int count = 0;
    for (int i = 1; i <= 4; i++) {
        move = (position - current).GetNormalize() * step;
        next = current + move;
        zero = atn::Vector3(0.0f, 0.0f, 0.0f);
        if (lbl_8087EE98->fn_8004D388(&entry, next, atn::Vector3(0.0f, 0.0f, 0.0f), 3.0f, 0x80000008, 0, 0)) {
            current.x = entry.mPosition.x;
            current.y = (next.y + entry.mPosition.y) / 2.0f;
            current.z = entry.mPosition.z;
            count++;
        } else {
            current = next;
        }
    }
    position = current;
    if (count > 0 && smooth) {
        if ((position - lastPosition).GetSquareLength() > 0.00001f) {
            position = atn::Lerp(lastPosition, position, 0.25f);
        }
    }
}

// 0x80379104: turns the animation in steps of 45 degrees until the camera sees the position; returns the angle.
static float fn_80379104(const atn::XSCameraAnimation* anim, const atn::Vector3& position, float frame, float rotationY) {
    atn::ColliEntry entry;
    float angle;
    for (unsigned int i = 0; i < 8; i++) {
        atn::Vector3 target;
        atn::Vector3 camera;
        target = position;
        camera = position;
        angle = (float)M_PI * i / 4.0f;
        camera += anim->GetPosition(frame) * atn::RotMatrixY(rotationY + angle);
        atn::Vector3 start;
        atn::Vector3 end;
        start = target;
        end = camera;
        if (!lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000008, 0, 0)) {
            break;
        }
    }
    return angle;
}

// Inlined in 0x803792F0; the name is descriptive.
inline const atn::Vector3& FinishCamera::GetPosition() const {
    return mUnk210 ? mUnk210->mPosition : mUnk308;
}

// 0x803792F0
void FinishCamera::fn_803792F0() {
    if (!mUnk000) {
        return;
    }
    atn::Vector3 position;
    atn::Vector3 target;
    atn::Vector3 up(0.0f, 1.0f, 0.0f);
    float angle = mAngleOfView;
    if (mUnk350 > 0) {
        if (mUnk350 == mUnk354) {
            mUnk338 = PlayerManager::instance_->GetHead()->mModel.fn_80266154().GetTranslation();
            mUnk338.y += mOffsetY;
            mUnk344 = mUnk210->mModel.fn_80266154().GetTranslation();
            mUnk344.y += mOffsetY;
            atn::Vector3 direction = mUnk32C - mUnk344;
            atn::DirectionToRotation(direction);
            mUnk320.Set(0.0f, 0.0f, mLength);
            mUnk320.fn_80011410(atn::RotMatrixY(0.1f * (float)M_PI + (0.2f * (float)M_PI * RANDOM_RATE() + direction.y)));
            mUnk320 += mUnk338;
            if (!mUnk398) {
                direction.Set(0.0f, 0.0f, 1.0f);
                atn::Matrix3x4 matrix = atn::GetRotationMatrix(mUnk210->mModel.fn_80266154());
                direction.fn_80011410(matrix);
                float rotation = 0.0f;
                direction.y = 0.0f;
                if (fabsf(direction.x) > fabsf(direction.z)) {
                    rotation = (float)M_PI / 2.0f * (direction.x >= 0.0f ? -1.0f : 1.0f);
                } else if (direction.z < 0.0f) {
                    rotation = (float)M_PI;
                }
                rotation -= 0.2f * (float)M_PI;
                mUnk39C = rotation;
                mUnk368->fn_803903E0(mUnk368->mUnk8A4, rotation, 1);
                mUnk398 = 1;
            }
        }
        target = mUnk210->mModel.fn_80266154().GetTranslation();
        target.y += mOffsetY;
        float rate = 0.5f * sinf(0.5f * ((float)M_PI * (2.0f * ((float)(mUnk354 - mUnk350) / mUnk354) - 1.0f))) + 0.5f;
        position = atn::Lerp(mUnk320, mUnk32C, rate);
        target = atn::Lerp(mUnk338, target, rate);
        mUnk368->fn_803903E0(mUnk368->mUnk8A4, mUnk39C + 0.2f * (float)M_PI * (1.0f - mUnk3A0), 1);
        mUnk350--;
    } else {
        switch (mUnk004) {
        case TYPE_0:
            if (mUnk358 < 20) {
                target = mUnk210->mModel.fn_80266154().GetTranslation();
                target.y += mOffsetY;
                position = mCamera.GetPosition();
                mUnk338 = target;
            } else if (mUnk358 < 50) {
                target = atn::Lerp(mUnk338, mUnk2FC, (mUnk358 - 20) / 30.0f);
                position = mCamera.GetPosition();
                atn::Vector3 direction = target - position;
                float length = direction.fn_8000D3A4();
                if (length > 60.0f) {
                    direction.fn_800F7FF0();
                    float distance = 0.5f * (60.0f + length);
                    position = target - direction * distance;
                }
            } else {
                target = mCamera.GetTarget();
                position = mCamera.GetPosition();
                if (mUnk394) {
                    return;
                }
            }
            mUnk358++;
            break;
        case TYPE_CHARA:
            if (mUnk358 < 160) {
                target = mUnk210->mModel.fn_80266154().GetTranslation();
                target.y += mOffsetY;
                float stickX = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
                float stickY = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
                position = mCamera.GetPosition();
                atn::Vector3 direction = target - position;
                float length = direction.fn_8000D3A4();
                direction.fn_800F7FF0();
                atn::Vector3 rotation = atn::fn_80011034(direction);
                float speedX = fabsf(stickX);
                if (speedX > 0.4f) {
                    speedX *= 0.2f;
                    speedX *= speedX;
                    rotation.y += stickX > 0.0f ? speedX : -speedX;
                }
                float speedY = fabsf(stickY);
                if (speedY > 0.4f) {
                    speedY *= 0.2f;
                    speedY *= speedY;
                    rotation.x += stickY > 0.0f ? speedY : -speedY;
                }
                direction.Set(0.0f, 0.0f, 1.0f);
                direction.fn_80011410(atn::EulerMatrix(rotation));
                position = direction * -length + target;
            } else if (mUnk394) {
                return;
            }
            mUnk358++;
            break;
        case TYPE_2:
            if (mUnk35C) {
                atn::Vector3 lastPosition = mCamera.GetPosition();
                const atn::XSCameraAnimation* anim = mUnk35C->GetInstance(0);
                float frame = mUnk358 > anim->GetEndFrame() ? anim->GetEndFrame() : mUnk358;
                float rotationY = mUnk3B4 ? fn_80379104(anim, mUnk308, 5.0f, mUnk314.y) : 0.0f;
                target = mUnk308;
                position = mUnk308;
                target += anim->GetTarget(frame) * atn::RotMatrixY(mUnk314.y + rotationY);
                position += anim->GetPosition(frame) * atn::RotMatrixY(mUnk314.y + rotationY);
                if (anim->IsAnimation(atn::XSCameraAnimation::ANIM_ELEMENT_ANGLE_OF_VIEW)) {
                    angle = atn::math::DegreeToRadian(
                        anim->GetKeyAnim(atn::XSCameraAnimation::ANIM_ELEMENT_ANGLE_OF_VIEW, frame));
                    float aspectRate = mCamera.mAspectRate;
                    angle = 2.0f * (float)atan((float)tan(0.5f * angle) / aspectRate);
                }
                if (frame > 50.0f && mUnk210->mSkill && mUnk210->mSkill->mId == 6042) {
                    float rate = MIN(1.0f, (frame - 50.0f) / 4.0f);
                    angle *= atn::Lerp(lbl_8087DCE0, lbl_8087DCE4, rate);
                    position.y += 2.0f * rate;
                    target.y += 2.5f * rate;
                    atn::RenderConfig::instance_->mFrameStep = 0.5f;
                }
                fn_80378D34(position, mUnk308 + atn::Vector3(0.0f, 5.0f, 0.0f), lastPosition, mUnk358 > 0);
                up.fn_80011410(atn::RotMatrixZ(atn::math::DegreeToRadian(anim->GetRotation(frame).z)));
                if ((mUnk360 && mUnk358 > anim->GetEndFrame() - 30.0f) || (!mUnk360 && mUnk358 > anim->GetEndFrame())) {
                    if (mUnk210->mSkill && mUnk210->mSkill->mId == 6042) {
                        atn::RenderConfig::instance_->mFrameStep = 1.0f;
                    }
                    if (mUnk360) {
                        mUnk35C = 0;
                        mUnk358 = -1;
                    } else {
                        fn_80378CCC();
                    }
                }
            } else if (mUnk360) {
                atn::Vector3 lastPosition = mCamera.GetPosition();
                const atn::XSCameraAnimation* anim = mUnk360->GetInstance(0);
                float frame = mUnk358 > anim->GetEndFrame() ? anim->GetEndFrame() : mUnk358;
                float rotationY =
                    fn_80379104(anim, mUnk2FC + atn::Vector3(0.0f, 5.0f, 0.0f), 5.0f, (float)M_PI + mUnk314.y);
                float scale = 1.5f * sinf(0.5f * rotationY);
                if (mUnk210->mSkill && mUnk210->mSkill->mId == 6042) {
                    frame = MIN(anim->GetEndFrame(), 0.6f * mUnk358);
                }
                target = mUnk2FC;
                position = mUnk2FC;
                target += anim->GetTarget(frame) * atn::RotMatrixY(rotationY + ((float)M_PI + mUnk314.y));
                position += anim->GetPosition(frame) * atn::RotMatrixY(rotationY + ((float)M_PI + mUnk314.y));
                atn::Vector3 direction = target - position;
                direction.y = 0.0f;
                position -= direction * (mUnk3AC + scale);
                if (anim->IsAnimation(atn::XSCameraAnimation::ANIM_ELEMENT_ANGLE_OF_VIEW)) {
                    angle = atn::math::DegreeToRadian(
                        anim->GetKeyAnim(atn::XSCameraAnimation::ANIM_ELEMENT_ANGLE_OF_VIEW, frame));
                    float aspectRate = mCamera.mAspectRate;
                    angle = 2.0f * (float)atan((float)tan(0.5f * angle) / aspectRate);
                }
                if (mUnk210->mSkill && mUnk210->mSkill->mId == 6042) {
                    angle *= 1.2f;
                }
                fn_80378D34(position, mUnk2FC + atn::Vector3(0.0f, 5.0f, 0.0f), lastPosition, mUnk358 > 0);
                up.fn_80011410(atn::RotMatrixZ(atn::math::DegreeToRadian(anim->GetRotation(frame).z)));
                up.fn_80011410(atn::RotMatrixY((float)M_PI + mUnk314.y));
                if (mUnk368->mShake.IsActive()) {
                    atn::Vector3 offset = mUnk368->mShake.fn_803933F4();
                    atn::Vector3 view = target - position;
                    if (!(atn::fn_80011220(view.GetSquareLength()) < FLT_EPSILON)) {
                        view.fn_800F7FF0();
                    }
                    offset.fn_80011410(atn::RotMatrixY(atn::fn_80011034(view).y));
                    target += offset;
                }
                if (mUnk210->mSkill && mUnk210->mSkill->mId == 6042) {
                    if (0.6f * mUnk358 > anim->GetEndFrame() && mUnk358 > mUnk3B0) {
                        fn_80378CCC();
                    }
                } else if (mUnk358 > anim->GetEndFrame() && mUnk358 > mUnk3B0) {
                    fn_80378CCC();
                }
            }
            mUnk358++;
            break;
        case TYPE_3:
            if (mUnk35C) {
                atn::Vector3 lastPosition = mCamera.GetPosition();
                const atn::XSCameraAnimation* anim = mUnk35C->GetInstance(0);
                float rotationY;
                float frame = mUnk358 > anim->GetEndFrame() ? anim->GetEndFrame() : mUnk358;
                if (frame >= 61.0f) {
                    const atn::Vector3& start = GetPosition();
                    rotationY = fn_80379104(anim, start, anim->GetEndFrame(), mUnk314.y);
                } else {
                    rotationY = fn_80379104(anim, GetPosition(), 5.0f, mUnk314.y);
                }
                target = GetPosition();
                position = GetPosition();
                target += anim->GetTarget(frame) * atn::RotMatrixY(mUnk314.y + rotationY);
                position += anim->GetPosition(frame) * atn::RotMatrixY(mUnk314.y + rotationY);
                if (frame >= 61.0f) {
                    atn::Vector3 direction = target - position;
                    direction.y = 0.0f;
                    position -= direction * mUnk3AC;
                }
                if (anim->IsAnimation(atn::XSCameraAnimation::ANIM_ELEMENT_ANGLE_OF_VIEW)) {
                    angle = atn::math::DegreeToRadian(
                        anim->GetKeyAnim(atn::XSCameraAnimation::ANIM_ELEMENT_ANGLE_OF_VIEW, frame));
                    float aspectRate = mCamera.mAspectRate;
                    angle = 2.0f * (float)atan((float)tan(0.5f * angle) / aspectRate);
                }
                if (frame < 61.0f && frame > 50.0f) {
                    float rate = MIN(1.0f, (frame - 50.0f) / 5.0f);
                    angle *= atn::Lerp(lbl_8087DCE8, lbl_8087DCEC, rate);
                }
                fn_80378D34(position, GetPosition() + atn::Vector3(0.0f, 5.0f, 0.0f), lastPosition, mUnk358 > 0);
                up.fn_80011410(atn::RotMatrixZ(atn::math::DegreeToRadian(anim->GetRotation(frame).z)));
                if (mUnk358 > anim->GetEndFrame()) {
                    fn_80378CCC();
                }
            }
            mUnk358++;
            break;
        case TYPE_RESULT: {
            int started = mUnk3A4;
            atn::Vector3 lastPosition = mCamera.GetPosition();
            int endFrame = mUnk214[mUnk2F8].mSkillNum * 30 + 120;
            atn::Vector3 charaPosition = mUnk214[mUnk2F8].mPosition;
            atn::Vector3 charaRotation = mUnk214[mUnk2F8].mRotation;
            const atn::XSCameraAnimation* anim = mUnk35C->GetInstance(0);
            float frame = anim->GetEndFrame();
            float time = mUnk214[mUnk2F8].mSkillNum > 0 ? 0.7f * mUnk358 : mUnk358;
            frame = time > frame ? frame : time;
            target = charaPosition;
            target += anim->GetTarget(frame) * atn::RotMatrixY(charaRotation.y);
            position = charaPosition;
            position += anim->GetPosition(frame) * atn::RotMatrixY(charaRotation.y);
            up.fn_80011410(atn::RotMatrixZ(anim->GetRotation(frame).z));
            atn::Vector3 side = target - position;
            side.y = 0.0f;
            side = side.GetNormalize().CrossProduct(up);
            fn_80378D34(position, charaPosition, lastPosition, mUnk358 > 0);
            if (mUnk358 < 3) {
                float rate = (3 - mUnk358) / 3.0f;
                target -= side * rate * rate * 6.0f;
                atn::RenderConfig::MotionBlur blur = atn::RenderConfig::instance_->GetMotionBlur();
                blur.mUnk00 = 1;
                atn::RenderConfig::instance_->SetMotionBlur(blur);
            } else if (mUnk358 > endFrame - 5) {
                float rate = (mUnk358 - (endFrame - 5)) / 5.0f;
                target += side * rate * rate * 10.0f;
                atn::RenderConfig::MotionBlur blur = atn::RenderConfig::instance_->GetMotionBlur();
                blur.mUnk00 = 1;
                atn::RenderConfig::instance_->SetMotionBlur(blur);
            } else {
                atn::RenderConfig::MotionBlur blur = atn::RenderConfig::instance_->GetMotionBlur();
                blur.mUnk00 = 0;
                atn::RenderConfig::instance_->SetMotionBlur(blur);
                if (!mUnk3A4) {
                    mUnk3A4 = 1;
                    GameUI::GetInstance()->fn_803E41AC(mUnk210);
                }
            }
            mUnk3A8 = mUnk210;
            atn::Model& model = mUnk3A8->mModel;
            if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
                if (lbl_8087F610) {
                    mUnk3A8->mModel.SetMotion(0, mUnk3A8->mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
                } else if (mUnk3A8->mParam->mUnk11C == 2) {
                    mUnk3A8->mModel.SetMotion(0, 4, 1.0f, 1, 0, 0.1f, 1);
                } else if (mUnk3A8->mCharaId == 1) {
                    mUnk3A8->mModel.SetMotion(0, 5, 1.0f, 1, 0, 0.1f, 1);
                } else {
                    mUnk3A8->mModel.SetMotion(0, 3, 1.0f, 1, 0, 0.1f, 1);
                }
            }
            fn_8012111C(&mUnk3A8->mMotionCommand);
            mUnk3A8->mModel.SetMotionSpeed(0, 1.0f);
            mUnk3A8->mModel.UpdateMotion(1);
            mUnk3A8->mModel.fn_8000D430(atn::Model::MotionCallback());
            mUnk3A8->fn_80148B38(10.0f);
            if (!started && mUnk3A4 && GameVoice::instance_) {
                GameVoice::instance_->fn_803EA77C(mUnk3A8, 40, 15, 1.0f, 10.0f);
            }
            if (mUnk358 > endFrame) {
                mUnk2F8++;
                if (mUnk2F8 >= (int)mUnk214.size()) {
                    fn_80378CCC();
                } else {
                    mUnk358 = 0;
                    mUnk210 = mUnk214[mUnk2F8].mChara;
                    mUnk3A4 = 0;
                }
            } else {
                mUnk358++;
                if (mUnk358 >= 3 && mUnk358 < endFrame - 5 && mUnk214[mUnk2F8].mSkillNum <= 0 &&
                    Config::instance_->mUnk48C.fn_801231D0(0) && !lbl_8087F610) {
                    mUnk358 = endFrame - 5;
                }
                if (GameUI::GetInstance()->fn_803E43A4()) {
                    if (mUnk358 == endFrame - 5) {
                        if (GameUI::GetInstance()->fn_803E43A4()) {
                            if (Config::instance_->mUnk48C.fn_801231D0(0) || lbl_8087F610) {
                                mUnk358 = endFrame - 5;
                            } else {
                                mUnk358 = endFrame - 6;
                                GameUI::GetInstance()->mUnk112C = 1;
                                lbl_8087F580->fn_804A5E40(14, atn::Vector3(lbl_807C7030), 0);
                            }
                        }
                    } else if (mUnk358 < endFrame - 5) {
                        GameUI::GetInstance()->mUnk112C = 1;
                    }
                }
            }
            break;
        }
        case TYPE_RESULT_GROUP: {
            int started = mUnk3A4;
            atn::Vector3 charaPosition = mUnk214[mUnk2F8].mPosition;
            atn::Vector3 charaRotation = mUnk214[mUnk2F8].mRotation;
            const atn::XSCameraAnimation* anim = mUnk35C->GetInstance(0);
            float frame = 0.6f * mUnk358;
            frame = frame > anim->GetEndFrame() ? anim->GetEndFrame() : frame;
            target = charaPosition;
            target += anim->GetTarget(frame) * atn::RotMatrixY(charaRotation.y);
            position = charaPosition;
            position += anim->GetPosition(frame) * atn::RotMatrixY(charaRotation.y);
            up.fn_80011410(atn::RotMatrixZ(anim->GetRotation(frame).z));
            atn::Vector3 side = target - position;
            side.y = 0.0f;
            side = side.GetNormalize().CrossProduct(up);
            if (mUnk358 < 3) {
                float rate = (3 - mUnk358) / 3.0f;
                target -= side * rate * rate * 6.0f;
                atn::RenderConfig::MotionBlur blur = atn::RenderConfig::instance_->GetMotionBlur();
                blur.mUnk00 = 1;
                atn::RenderConfig::instance_->SetMotionBlur(blur);
            } else if (mUnk358 > 40) {
                float rate = MIN(1.0f, (mUnk358 - 40) / 15.0f);
                float ease = 0.5f * (1.0f + sinf((float)M_PI * rate - (float)M_PI / 2.0f));
                side = position - target;
                side.fn_800F7FF0();
                side.y = -side.y;
                position += side * 30.0f * ease;
                atn::RenderConfig::MotionBlur blur = atn::RenderConfig::instance_->GetMotionBlur();
                blur.mUnk00 = ease < 0.9f;
                atn::RenderConfig::instance_->SetMotionBlur(blur);
            } else {
                atn::RenderConfig::MotionBlur blur = atn::RenderConfig::instance_->GetMotionBlur();
                blur.mUnk00 = 0;
                atn::RenderConfig::instance_->SetMotionBlur(blur);
                if (!mUnk3A4) {
                    mUnk3A4 = 1;
                    GameUI::GetInstance()->fn_803E41AC(mUnk210);
                }
            }
            for (unsigned int i = 0; i < mUnk214.size(); i++) {
                CharaTask* chara = mUnk214[i].mChara;
                if (chara->mModel.GetMotionFrame(0) >= chara->mModel.GetMotionEndFrame(0)) {
                    chara->mModel.SetMotion(0, chara->mUnk484[0], 0.0f, 1, 0, 0.05f, 1);
                }
                fn_8012111C(&chara->mMotionCommand);
                chara->mModel.SetMotionSpeed(0, 1.0f);
                chara->mModel.UpdateMotion(1);
                chara->mModel.fn_8000D430(atn::Model::MotionCallback());
                chara->fn_80148B38(10.0f);
                if (i == 0 && !started && mUnk3A4 && GameVoice::instance_) {
                    GameVoice::instance_->fn_803EA77C(chara, 40, 15, 1.0f, 10.0f);
                }
            }
            mUnk358++;
            break;
        }
        }
    }
    mCamera.SetPosition(position);
    mCamera.SetTarget(target);
    mCamera.SetAngleOfView(angle);
    mCamera.SetUpVector(up);
    mCamera.CalcMatrix();
    if (mUnk394) {
        mUnk368->fn_803903E0(target, mUnk368->mUnk8A0, 1);
        mUnk368->Update();
        atn::RenderManager::GetInstance()->SetCamera(mUnk368->GetCamera());
    } else {
        atn::RenderManager::GetInstance()->SetCamera(mCamera);
    }
}

// 0x8037C690
void FinishCamera::fn_8037C690(atn::XSCAObject* a, atn::XSCAObject* b) {
    mUnk35C = a;
    mUnk360 = b;
}

// 0x8037C69C
void FinishCamera::fn_8037C69C() {
    if (mUnk3A8) {
        mUnk3A8->DrawRegister();
    }
    if (mUnk004 == TYPE_RESULT_GROUP) {
        for (unsigned int i = 0; i < mUnk214.size(); i++) {
            mUnk214[i].mChara->DrawRegister();
        }
    }
}
