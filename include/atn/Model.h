#pragma once
#ifndef ATN_MODEL_H
#define ATN_MODEL_H

#include "atn/ModelBase.h"
#include "atn/Motion.h"
#include "atn/MotionBuffer.h"
#include "atn/MotionDBHandle.h"
#include "atn/PBoneInterface.h"
#include "atn/SimpleArray.h"
#include "atn/Vector3.h"
#include "atn/static_string.h"
#include "atn/static_vector.h"
#include "boost/function.h"

namespace atn {

// Model with motions, sizeof 0x3D0 (allocated in Event::ModelData::Load and at 0x803C3894).
// Vtable 0x80778888, constructor 0x80096E94, destructor 0x800971D4.
class Model : public ModelBase {
public:
    typedef boost::function<void(MotionBuffer*, int)> MotionCallback;

    // sizeof 0x12: allocated per node and cleared by the constructor (0x800979E8).
    class MotionNodeLastFrame {
    public:
        MotionNodeLastFrame();

        short mUnk00[9];  // +0x00: meaning of the elements unknown
    };

    // Playback state of one motion slot, sizeof 0x30.
    class MotionSet {
    public:
        MotionSet()
            : mMotionNo(-1), mFrame(0.0f), mSpeed(1.0f), mLoop(true), mBlend(0.0f), mBlendSpeed(0.1f),
              mBlendMax(1.0f), mUnk20(1.0f), mMotion(0), mPrevMotion(0), mPrevFrame(0.0f), mPrevBlend(0.0f) {}

        int mMotionNo;        // +0x00: -1 if empty
        Motion* mMotion;      // +0x04
        float mFrame;         // +0x08
        float mSpeed;         // +0x0C
        float mBlend;         // +0x10: grows by mBlendSpeed up to mBlendMax (0x80098698)
        float mBlendSpeed;    // +0x14
        bool mLoop;           // +0x18
        bool mUnk19;          // +0x19: last argument of 0x80097C08; not set by the constructor
        float mBlendMax;      // +0x1C
        float mUnk20;         // +0x20: 1
        Motion* mPrevMotion;  // +0x24
        float mPrevFrame;     // +0x28
        float mPrevBlend;     // +0x2C: saved by 0x80097C08
    };

    Model(unsigned int attributes, unsigned int motionNum);
    virtual ~Model();        // slot 0, 0x800971D4
    virtual int VFunc06();   // slot 6, 0x80097B74
    virtual void VFunc07();  // slot 7, 0x800977F0

    // Calculates the node matrices from the current motions: ModelBase::fn_800902C0 with mMotionBuffers.
    void fn_8000D430(const MotionCallback& callback);  // 0x8000D430

    void LoadMotion(int motionNo, const char* name);  // 0x80097A88
    void fn_80097A20(int motionNo);                   // 0x80097A20: removes a motion
    void fn_80097A9C(int motionNo, Motion& motion);   // 0x80097A9C: shares a motion that is already loaded
    // Starts a motion in one of the sets.
    void SetMotion(int set, int motionNo, float frame, int loop, int force, float blendSpeed, int arg6);  // 0x80097C08
    void ClearMotion(int set, float blendSpeed);      // 0x80097CCC
    Motion* GetMotion(int motionNo) const;            // 0x80097D40, 0 if the motion is not loaded
    float GetMotionEndFrame(int set) const;           // 0x80097D7C

    void fn_8031F2A4(MotionCallback callback) { mUnk35C = callback; }  // weak at 0x8031F2A4, name unknown

    int GetMotionNo(int set) const { return mMotionSets[set].mMotionNo; }  // 0x80139F2C
    const MotionBuffer* GetMotionBuffers() const { return &mMotionBuffers[0]; }  // 0x80147A00, the name is descriptive
    float GetMotionFrame(int set) const { return mMotionSets[set].mFrame; }
    void SetMotionFrame(int set, float frame) { mMotionSets[set].mFrame = frame; }
    // Has the motion reached its end; a loop never gets to the last frame. Inlined in 0x8015EB2C, the name is descriptive.
    bool IsMotionEnd(int set) const {
        if (!mMotionSets[set].mLoop) {
            return GetMotionFrame(set) >= GetMotionEndFrame(set);
        }
        return GetMotionFrame(set) >= GetMotionEndFrame(set) - GetMotionSpeed(set);
    }
    void SetUnk34C(int a) { mUnk34C = a; }                                 // 0x80139F24, the name is unknown
    int GetUnk34C() const { return mUnk34C; }                              // 0x8013C3DC, the name is unknown
    float GetUnk20(int set) const { return mMotionSets[set].mUnk20; }      // 0x8013C3E4, the name is unknown
    void SetUnk20(int set, float a) { mMotionSets[set].mUnk20 = a; }       // 0x8013C554, the name is unknown
    float GetMotionSpeed(int set) const { return mMotionSets[set].mSpeed; }
    void SetMotionSpeed(int set, float motionSpeed) { mMotionSets[set].mSpeed = motionSpeed; }  // 0x80139F3C
    void SetMotionBlend(int set, float blend) { mMotionSets[set].mBlend = blend; }              // 0x80339F5C

    SimpleArray<MotionNodeLastFrame> mNodeLastFrames; // +0x214
    SimpleArray<MotionBuffer> mMotionBuffers;         // +0x21C
    SimpleArray<Motion> mMotions;                     // +0x224
    MotionSet mMotionSets[6];                         // +0x22C
    int mUnk34C;                                      // +0x34C: 1, number of leading sets that are updated
    float mUnk350;                                    // +0x350: 1, multiplies the frame step (0x80098698)
    SimpleArray<MotionDBHandle> mMotionDBHandles;     // +0x354
    MotionCallback mUnk35C;                           // +0x35C: called by 0x80097E80
    MotionCallback mUnk370;                           // +0x370: called by 0x800991D0
    static_vector<PBoneInterface*, 8> mPBones;        // +0x384
    Vector3 mPBoneForceDir;                           // +0x3A8: normalised (0x80097750)
    float mUnk3B4;                                    // +0x3B4: second argument of 0x80097750
    float mUnk3B8;                                    // +0x3B8: third argument of 0x80097750
    int mUnk3BC;                                      // +0x3BC: fourth argument of 0x80097750
    int mHipsNodeNo;                                  // +0x3C0: -1 if none (0x80099E9C)
    float mHipsOffset;                                // +0x3C4
    static_string<8, char> mUnk3C8;                   // +0x3C8: third argument of 0x80099E9C
};

}  // namespace atn

#endif  // ATN_MODEL_H
