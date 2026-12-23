#pragma once
#ifndef GAMECAMERA_H
#define GAMECAMERA_H

#include "Random.h"
#include "atn/Camera.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"

namespace atn {
class XscaData;
}  // namespace atn

class CharaTask;

extern const atn::Vector3 lbl_807C7030;  // (0, 0, 0)

// sizeof 0xCAC, embedded in GameTask at +0x6C. No virtual functions.
// The class, its nested types (Param, ParamChangeSet, FixProgramParam, BackupParam, Shake, Attention, ProgramOffset)
// and its methods are named in LastWorld_tools.rso. The members of Param and FixProgramParam and the members marked
// "menu" have the names of the debug menu (0x8037E9E0, 0x8037ECF0); the others are descriptive.
class GameCamera {
public:
    // sizeof 0x3C.
    struct Param {
        Param() : mOffsetRotY(0.0f) {}

        float mLength;           // +0x00
        float mAngleOfView;      // +0x04
        float mPitch;            // +0x08
        float mOffsetX;          // +0x0C
        float mOffsetY;          // +0x10
        float mOffsetZ;          // +0x14
        float mCrouchOffset;     // +0x18
        float mMoveSpeed;        // +0x1C
        float mPitchSpeed;       // +0x20
        float mZoomSpeed;        // +0x24
        float mRollSpeed;        // +0x28
        float mAutoRollSpeed;    // +0x2C
        float mAutoLockOnSpeed;  // +0x30
        float mOffsetRotY;       // +0x34
        int mUnk38;              // +0x38
    };

    // Replaces the parameters while it is active, sizeof 0x48.
    struct ParamChangeSet {
        ParamChangeSet() : mState(0) {}

        void fn_8032EC94() { mState = 0; }  // weak in the game

        int mState;    // +0x00, 0 = off, 4 while a special attack changes the parameters (0x80261DC0)
        float mRate;   // +0x04
        float mStep;   // +0x08
        Param mParam;  // +0x0C
    };

    // sizeof 0x20, cleared with memset by the constructor.
    struct FixProgramParam {
        atn::Vector3 mPosition;  // +0x00
        atn::Vector3 mTarget;    // +0x0C
        float mAngleOfView;      // +0x18
        int mPlayerOffset;       // +0x1C
    };

    // Camera position kept over a mode change (0x80383254), sizeof 0x28.
    struct BackupParam {
        atn::Vector3 mPosition;  // +0x00
        atn::Vector3 mTarget;    // +0x0C
        unsigned char mUnk18[8];  // +0x18, unknown
        float mUnk20;            // +0x20
        float mUnk24;            // +0x24
    };

    // sizeof 0x10, set by SetShake.
    struct Shake {
        Shake() : mUnk00(0), mFrame(0), mX(0.0f), mY(0.0f) {}  // 0x804533B4

        // Inlined in 52 places, for example gmk::ShakeCamera; the name is descriptive.
        void Start(int frame, float x, float y) {
            mUnk00 %= 2;
            mFrame = frame;
            mX = x;
            mY = y;
        }

        void Update() {  // 0x80454538, the name is descriptive
            if (mUnk00 < mFrame) {
                mUnk00++;
            }
        }

        // Inlined in 0x80454F08; the name is descriptive.
        atn::Vector3 GetOffset() const {
            if (mUnk00 >= mFrame) {
                return lbl_807C7030;
            }
            float z = 0.7f * mY + 0.3f * mY * RANDOM_RATE();
            float x = 2.0f * mX * RANDOM_RATE() - mX;
            atn::Vector3 offset(x, 0.0f, z);
            if (mUnk00 % 2 == 0) {
                offset = -offset;
            }
            offset *= (float)mUnk00 / mFrame;
            return offset;
        }

        int mUnk00;  // +0x00, only its lowest bit is kept when a shake starts
        int mFrame;  // +0x04
        float mX;    // +0x08
        float mY;    // +0x0C
    };

    // Point that the camera turns to during special attacks, sizeof 0x28.
    struct Attention {
        Attention()
            : mEnable(false), mPrevEnable(false), mTime(0), mDuration(15), mPosition(0.0f, 0.0f, 0.0f),
              mUnk18(0.0f, 0.0f, 0.0f) {}

        // Inlined where enemies start a special attack (0x8026210C); the name is descriptive.
        void Start(const atn::Vector3& position, bool immediate = false) {
            mPrevEnable = mEnable;
            mEnable = true;
            mPosition = position;
            mUnk24 = 0.0f;
            mTime = immediate ? mDuration : 0;
        }

        bool mEnable;            // +0x00
        bool mPrevEnable;        // +0x01
        int mTime;               // +0x04, 0 to mDuration
        int mDuration;           // +0x08
        atn::Vector3 mPosition;  // +0x0C
        atn::Vector3 mUnk18;     // +0x18
        float mUnk24;            // +0x24
    };

    // sizeof 0x1C.
    struct ProgramOffset {
        ProgramOffset() : mPosition(0.0f, 0.0f, 0.0f), mTarget(0.0f, 0.0f, 0.0f), mUnk18(0.0f) {}

        atn::Vector3 mPosition;  // +0x00
        atn::Vector3 mTarget;    // +0x0C
        float mUnk18;            // +0x18
    };

    // Swapped with +0x0D4..+0x100 of atn::RenderConfig by 0x80389884, sizeof 0x30. The type name is unknown.
    struct RenderParam {
        RenderParam()
            : mUnk00(1), mUnk04(0), mUnk08(0), mUnk0C(1), mUnk10(200.0f), mUnk14(500.0f), mUnk18(30.0f), mUnk1C(10.0f),
              mUnk20(320), mUnk24(224), mUnk28(1.5f), mUnk2C(1.5f) {}

        int mUnk00;    // +0x00
        int mUnk04;    // +0x04
        int mUnk08;    // +0x08
        int mUnk0C;    // +0x0C
        float mUnk10;  // +0x10
        float mUnk14;  // +0x14
        float mUnk18;  // +0x18
        float mUnk1C;  // +0x1C
        int mUnk20;    // +0x20
        int mUnk24;    // +0x24
        float mUnk28;  // +0x28
        float mUnk2C;  // +0x2C
    };

    // Inlined at 0x80257934; the name is descriptive.
    void StartAttention(const atn::Vector3& position) {
        Attention& attention = mAttention;
        attention.Start(position);
    }

    // Inlined where enemies start a special attack (0x802620A4); the name is descriptive.
    void StartParamChange(const Param& param, float step) {
        ParamChangeSet& set = mUnk46C;
        if (set.mState != 4) {
            set.mState = 4;
            set.mParam = param;
            set.mStep = step;
            set.mRate = 1.0f;
        }
    }

    // Weak functions in the game: small functions inline them, large ones call them. The names are unknown.
    void fn_8026616C(CharaTask* chara) { mTarget = chara; }
    void fn_80266174(int resetTime) {
        mAttention.mEnable = false;
        if (resetTime) {
            mAttention.mTime = 0;
        }
    }
    ParamChangeSet* fn_8032ECA0() { return &mUnk46C; }
    void fn_8026610C(const atn::Vector3& position, bool immediate, float a) {  // 0x8026610C: starts the attention
        mAttention.mPrevEnable = mAttention.mEnable;
        mAttention.mEnable = true;
        mAttention.mPosition = position;
        mAttention.mUnk24 = a;
        mAttention.mTime = immediate ? mAttention.mDuration : 0;
    }
    Attention& fn_80266164() { return mAttention; }           // 0x80266164

    GameCamera();   // 0x8037D8B8
    ~GameCamera();  // 0x8037DC68

    void fn_8037DD00();  // default values of the parameters
    void fn_8037E12C(const char* text, unsigned int size, int level, int arg3);  // 0x8037E12C: reads the camera file
    void fn_8037E9E0();  // debug menu
    void fn_80389884(int mode);  // 0x80389884

    // Inlined in 52 places, for example gmk::ShakeCamera; the name is descriptive.
    void SetShake(int frame, float x, float y) {
        mShake.mUnk00 %= 2;
        mShake.mFrame = frame;
        mShake.mX = x;
        mShake.mY = y;
    }

    // Turns the camera to a point near a character. Always inlined; the names of the two are descriptive.
    void StartAttention(CharaTask* chara, const atn::Vector3& position, bool immediate = false) {
        mTarget = chara;
        mAttention.Start(position, immediate);
    }

    void EndAttention() {
        mTarget = 0;
        mAttention.mEnable = false;
    }

    // Inlined in 0x802995D4, 0x80259DE8 and 0x80261F58; the names are descriptive.
    void SetTarget(CharaTask* target) { mTarget = target; }
    void StopAttention() { mAttention.mEnable = false; }

    atn::Camera mCamera;               // +0x000, the camera that is drawn
    atn::Camera mUnk1F4;               // +0x1F4
    Param mUnk3E8;                     // +0x3E8
    ParamChangeSet mUnk424;            // +0x424
    ParamChangeSet mUnk46C;            // +0x46C, used by the special attacks of enemies (0x8025922C)
    ParamChangeSet mUnk4B4;            // +0x4B4, used by GameTask (0x803731E8)
    FixProgramParam mFixProgramParam;  // +0x4FC
    Param mDefaultParam;               // +0x51C, menu "Default"
    Param mControlParam;               // +0x558, menu "Control"
    Param mHideParam;                  // +0x594, menu "Hide"
    Param mShootParam;                 // +0x5D0, menu "Shoot"
    Param mCrouchParam;                // +0x60C, menu "Crouch"
    Param mChantParam;                 // +0x648, menu "Chant"
    Param mBirdViewParam;              // +0x684, menu "BirdView"
    Param mChaseParam;                 // +0x6C0, menu "Chase"
    Param mChaseRearParam;             // +0x6FC, menu "ChaseRear"
    Param mFixParam;                   // +0x738, menu "Fix"
    Param mFixRotYParam;               // +0x774, menu "FixRotY"
    Param mWallUpParam;                // +0x7B0, menu "WallUp"
    atn::MindowsScopePtr mMindows;     // +0x7EC
    int mDrawDebugInfo;                // +0x7F0, menu
    int mUnk7F4;                       // +0x7F4
    float mUnk7F8;                     // +0x7F8, not set by the constructor
    int mMode;                         // +0x7FC, set by 0x80389838
    int mPrevMode;                     // +0x800
    int mUnk804;                       // +0x804
    int mUnk808;                       // +0x808
    BackupParam mBackupParam;          // +0x80C
    CharaTask* mTarget;                // +0x834, character that the camera looks at
    int mUnk838;                       // +0x838, 1 = move from the values below (0x8037F690)
    int mUnk83C;                       // +0x83C
    atn::Vector3 mUnk840;              // +0x840
    atn::Vector3 mUnk84C;              // +0x84C, target of mCamera when 0x8037F690 was called
    int mUnk858;                       // +0x858
    float mUnk85C;                     // +0x85C, angle of view at that time
    int mUnk860;                       // +0x860
    float mUnk864;                     // +0x864
    unsigned char mUnk868[8];          // +0x868, unknown
    float mUnk870;                     // +0x870
    float mUnk874;                     // +0x874
    float mUnk878;                     // +0x878
    float mUnk87C;                     // +0x87C
    int mUnk880;                       // +0x880
    atn::Vector3 mUnk884;              // +0x884
    atn::Vector3 mUnk890;              // +0x890
    int mUnk89C;                       // +0x89C
    float mUnk8A0;                     // +0x8A0, pi
    float mUnk8A4;                     // +0x8A4
    float mUnk8A8;                     // +0x8A8
    float mUnk8AC;                     // +0x8AC
    float mUnk8B0;                     // +0x8B0
    float mUnk8B4;                     // +0x8B4
    float mUnk8B8;                     // +0x8B8
    float mUnk8BC;                     // +0x8BC
    float mUnk8C0;                     // +0x8C0
    float mUnk8C4;                     // +0x8C4
    float mUnk8C8;                     // +0x8C8
    int mUnk8CC;                       // +0x8CC
    int mUnk8D0;                       // +0x8D0, -1
    int mUnk8D4;                       // +0x8D4
    float mBirdViewLockOnSpeed;        // +0x8D8, menu
    float mBirdViewLockOnLength;       // +0x8DC, menu
    int mUnk8E0;                       // +0x8E0, 1
    int mUnk8E4;                       // +0x8E4
    int mUnk8E8;                       // +0x8E8
    int mUnk8EC;                       // +0x8EC
    int mUnk8F0;                       // +0x8F0
    atn::XscaData* mUnk8F4;            // +0x8F4, ambient camera of the map (0x8049DEE4)
    float mUnk8F8;                     // +0x8F8
    float mUnk8FC;                     // +0x8FC, 1
    Shake mShake;                      // +0x900
    Attention mAttention;              // +0x910
    float mUnk938;                     // +0x938
    ProgramOffset mProgramOffset;      // +0x93C
    float mUnk958;                     // +0x958, set to 1.0 by chr::ControlThrustForCocoon (0x80196548)
    float mUnk95C;                     // +0x95C, 1
    atn::Vector3 mUnk960;              // +0x960, set by chr::ControlThrust (0x8019356C)
    float mUnk96C;                     // +0x96C
    float mUnk970;                     // +0x970
    float mUnk974;                     // +0x974
    unsigned char mUnk978[8];          // +0x978, unknown
    float mUnk980;                     // +0x980
    int mUnk984;                       // +0x984
    float mUnk988;                     // +0x988
    atn::Vector3 mUnk98C[8];           // +0x98C
    float mInterpSpeed;                // +0x9EC, menu
    int mInterpFrame;                  // +0x9F0, menu
    int mCollisionMode;                // +0x9F4, menu
    unsigned char mUnk9F8[8];          // +0x9F8, unknown
    float mUnkA00;                     // +0xA00
    float mPadDisableAngle;            // +0xA04, menu
    int mPadDisableFrame;              // +0xA08, menu
    float mUnkA0C;                     // +0xA0C, the next five are cleared when the mode changes
    float mUnkA10;                     // +0xA10
    float mUnkA14;                     // +0xA14
    float mUnkA18;                     // +0xA18
    float mUnkA1C;                     // +0xA1C
    atn::Camera mUnkA20;               // +0xA20, written by 0x80392D2C
    float mUnkC14;                     // +0xC14, -1
    float mUnkC18;                     // +0xC18, not set by the constructor
    float mUnkC1C;                     // +0xC1C
    int mUnkC20;                       // +0xC20, pointer to an object with flags at +0x34 (0x80389884)
    RenderParam mUnkC24;               // +0xC24, saved values
    RenderParam mUnkC54;               // +0xC54, values while mUnkC20 is active
    int mUnkC84;                       // +0xC84, 1 while mUnkC54 is in use
    atn::Vector2 mUnkC88[3];           // +0xC88
    float mUnkCA0;                     // +0xCA0
    float mUnkCA4;                     // +0xCA4
    float mUnkCA8;                     // +0xCA8, 1
};

#endif  // GAMECAMERA_H
