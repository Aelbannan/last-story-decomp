#pragma once
#ifndef EVENT_CAMERA_H
#define EVENT_CAMERA_H

#include "Event/Path.h"
#include "atn/Camera.h"
#include "atn/Vector3.h"

namespace atn {
class XSCAObject;
}  // namespace atn

namespace Event {

class Actor;

// Camera of an event, sizeof 0x65C (0x801162A4 updates it). Event::Camera is a class of the RSO; that it is this one is
// inferred. Names with an address are unknown.
class Camera : public atn::Camera {
public:
    // Place that the camera stands at or looks at: a point beside an actor or on a path. sizeof 0x18, the name is
    // descriptive.
    struct Place {
        // The caller 0x8055A4A8 passes no path in most modes; the copies of the offset show the parameter by value.
        Place(Actor* actor = 0, int nodeId = 0, atn::Vector3 offset = lbl_807C7030, Path* path = 0)
            : mActor(actor), mNodeId(nodeId), mOffset(offset), mPath(path) {}

        atn::Vector3 GetPosition(float rate) const;  // 0x80112A00, the name is descriptive

        Actor* mActor;         // +0x00
        int mNodeId;           // +0x04: CRC of the node name
        atn::Vector3 mOffset;  // +0x08: in the direction of the actor
        Path* mPath;           // +0x14
    };

    // Animation of the camera (0x80114AB4), sizeof 0x20. The name is descriptive.
    struct Animation {
        Animation()
            : mFile(0), mSpeed(1.0f), mFrame(1.0f), mPositionScale(1.0f), mRotationScale(1.0f), mBlendFrames(0.0f),
              mBlendTime(0.0f), mIsAbsolute(0) {}

        atn::XSCAObject* mFile;  // +0x00
        float mSpeed;            // +0x04
        float mFrame;            // +0x08
        float mPositionScale;    // +0x0C
        float mRotationScale;    // +0x10
        float mBlendFrames;      // +0x14: positive while it fades in, negative while it fades out
        float mBlendTime;        // +0x18
        int mIsAbsolute;         // +0x1C: the animation is the position itself, not a movement
    };

    // Depth of field that the RenderConfig gets (0x801144A8), sizeof 0x24. The name is descriptive.
    struct Focus {
        Focus()
            : mEnabled(0), mUnk04(0.0f), mUnk08(0.0f), mUnk0C(0.0f), mUnk10(0.0f), mUnk14(1.5f), mUnk18(1.5f),
              mFrames(0) {}

        int mEnabled;  // +0x00
        float mUnk04;  // +0x04: the next four are distances, RenderConfig::Dof::mUnk10 to mUnk1C
        float mUnk08;  // +0x08
        float mUnk0C;  // +0x0C
        float mUnk10;  // +0x10
        float mUnk14;  // +0x14: RenderConfig::Dof::mUnk2C
        float mUnk18;  // +0x18: RenderConfig::Dof::mUnk28
        int mFrames;   // +0x1C: frames until the values are reached
        int mUnk20;    // +0x20: RenderConfig::Dof::mClearFar
    };

    Camera();   // 0x80112254

    void fn_80112784();            // 0x80112784: turns everything off
    void fn_80112840();            // 0x80112840: takes the angle of view, the picture and the clipping again
    void fn_801128C4(int reset);   // 0x801128C4: takes the interpolation that was set with fn_80112918
    void fn_80112918(int type, int frames, int curve);         // 0x80112918: interpolation of the next change
    void fn_80112974(float rate, float b, int enable);         // 0x80112974: follows the target only partly
    void fn_801129B4();            // 0x801129B4: stands still
    void fn_801129C0(float rate);  // 0x801129C0: place on the way, 0 to 1
    void fn_80112B64(atn::Vector3 position, Path path, int keep);  // 0x80112B64: adds a point to a copy of a path
    // The next functions set the mode.
    void fn_80112F5C(const Place& position, const Place& target, int reset, int keep, int curve,
                     float roll);                                                   // 0x80112F5C: two points
    void fn_8011375C(const Place& position, int reset, float limitX, float limitY, float speed);  // 0x8011375C: controller
    void fn_801139E4(const Place& target, int reset, float distance, float roll);   // 0x801139E4: distance to a point
    void fn_80113CD4(const Place& position, const Place& target, int curve, int reset, float roll);  // 0x80113CD4: path
    void fn_801140A0(Path* path, const Place& target, int curve, int reset, float speed, float start,
                     float roll);                                                   // 0x801140A0: path and controller
    void fn_80114468();            // 0x80114468: turns the depth of field off
    void fn_8011447C(int frames, int clearFar, float a, float b, float c, float d, float e, float f);  // 0x8011447C: on
    void fn_801144A8();            // 0x801144A8: updates it
    // 0x8011462C: starts or stops the shaking
    void fn_8011462C(int enable, const atn::Vector3& width, const atn::Vector3& speed, float widthRandom,
                     float speedRandom);
    void fn_801146A4();            // 0x801146A4: updates it
    void fn_80114AB4();            // 0x80114AB4: updates the animation
    void fn_801151A4();            // 0x801151A4: turns with the controller
    void fn_80115704();            // 0x80115704: moves along the path with the controller
    void fn_801157DC();            // 0x801157DC: moves to the new position
    // Inlined three times in 0x801157DC; the name is descriptive.
    void FollowTarget(const atn::Vector3& target) {
        if (mUnk1F8Bit29 == 1) {
            atn::Vector3 from = mTarget;
            atn::Vector3 to = target;
            atn::Vector3 direction = to - from;
            float length = direction.fn_8000D3A4();
            direction.fn_800F7FF0();
            direction *= length * mFollowTarget;
            mTarget = from + direction;
        } else {
            mTarget = target;
        }
    }
    void fn_801162A4(int active);  // 0x801162A4: updates it
    void SetCamera(const atn::Camera& camera) { atn::Camera::operator=(camera); }  // inlined in 0x80487C3C, descriptive

    void SetUnk274(atn::Vector3 direction) { mUnk274 = direction; }  // inlined in 0x8055A4A0
    // Fade of the camera animation, negative at the end. Inlined in 0x8055D818; the name is descriptive.
    void SetMotionFade(float frames) {
        mAnimation.mBlendFrames = frames;
        mAnimation.mBlendTime = 0.0f;
    }
    // Plays a camera animation, 0 ends it. Inlined in 0x8055D818; the name is descriptive.
    void SetMotion(atn::XSCAObject* file, float speed, float positionScale, float rotationScale, float frame) {
        mAnimation.mFile = file;
        mAnimation.mSpeed = speed;
        mAnimation.mPositionScale = positionScale;
        mAnimation.mRotationScale = rotationScale;
        mAnimation.mFrame = frame;
        mAnimation.mIsAbsolute = 0;
    }

    bool IsProcessing() const;     // 0x80116E7C, the name is in LastWorld_tools.rso

    // Weak functions; the names are unknown.
    void fn_80116BB8(float angle) {
        mUnk1FC = angle;
        SetAngleOfView(mUnk1FC);
    }
    int fn_80116BC8() const { return mUnk1F8Bit30; }

    int mMode;                           // +0x1F4: 0 to 6
    union {
        struct {
            unsigned int mUnk1F8Bit31 : 1;  // +0x1F8: the camera goes to the new position at once
            unsigned int mUnk1F8Bit30 : 1;  // the renderer does not get this camera
            unsigned int mUnk1F8Bit29 : 1;  // the target is followed only partly (mFollowTarget)
            unsigned int mUnk1F8Rest : 29;
        };
        unsigned int mUnk1F8;            // +0x1F8: all of them
    };
    float mUnk1FC;                       // +0x1FC: set together with mAngleOfView
    float mUnk200;                       // +0x200: speed of the controller
    atn::Vector3 mNewPosition;           // +0x204: the place to go to
    Place mPositionPlace;                // +0x210
    atn::Vector3 mNewTarget;             // +0x228
    atn::Vector3 mUnk234;                // +0x234: target before the change
    Place mTargetPlace;                  // +0x240
    float mNewRoll;                      // +0x258
    atn::Vector3 mRotation;              // +0x25C: x and y from the controller, z is the roll
    atn::Vector3 mRotationLimit;         // +0x268
    atn::Vector3 mUnk274;                // +0x274: direction that mRotation starts from
    short mInterpolation;                // +0x280: 0 straight, 2 and 3 around the target
    short mInterpolationFrames;          // +0x282
    short mNextInterpolation;            // +0x284
    short mNextInterpolationFrames;      // +0x286
    float mInterpolationTime;            // +0x288
    int mInterpolationCurve;             // +0x28C: Event::Manager::mUnk2394
    int mPathCurve;                      // +0x290: Event::Manager::mUnk23A0
    float mPathRate;                     // +0x294: 0 to 1
    float mPathSpeed;                    // +0x298
    Path mPositionPath;                  // +0x29C
    Path mTargetPath;                    // +0x320
    atn::Vector3 mUnk3A4;                // +0x3A4
    float mFollowTarget;                 // +0x3B0: part of the way to the new target
    float mUnk3B4;                       // +0x3B4
    atn::Vector3 mShakeWidth;            // +0x3B8
    atn::Vector3 mShakeSpeed;            // +0x3C4
    float mShakeWidthRandom;             // +0x3D0
    float mShakeSpeedRandom;             // +0x3D4
    atn::Vector3 mCurrentShakeWidth;     // +0x3D8
    atn::Vector3 mCurrentShakeSpeed;     // +0x3E4
    atn::Vector3 mUnk3F0;                // +0x3F0
    float mShakeTime;                    // +0x3FC: -1 while it does not shake
    Animation mAnimation;                // +0x400
    Focus mFocus;                        // +0x420
    atn::Camera mUnk444;                 // +0x444: the camera of the game when the event starts (0x803A11D8)
    float mUnk638;                       // +0x638: 0
    float mUnk63C;                       // +0x63C: frames of the change from mUnk444 to this camera
    int mUnk640;                         // +0x640: set with the mode 2 (0x8055A4A8)
    atn::Vector3 mUnk644;                // +0x644: what the player looks at beside the event: angles and zoom
    atn::Vector3 mUnk650;                // +0x650
};

}  // namespace Event

#endif  // EVENT_CAMERA_H
