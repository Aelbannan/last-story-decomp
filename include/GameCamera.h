#pragma once
#ifndef GAMECAMERA_H
#define GAMECAMERA_H

#include "Random.h"
#include <math.h>

#include "atn/Camera.h"
#include "atn/MindowsScopePtr.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"

namespace atn {
class XSCAObject;
}  // namespace atn

class CharaTask;
namespace atn {
class XSCAObject;
}

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

extern const atn::Vector3 lbl_807C7030;  // (0, 0, 0)

// sizeof 0xCAC, embedded in GameTask at +0x6C. No virtual functions.
// The class, its nested types (Param, ParamChangeSet, FixProgramParam, BackupParam, Shake, Attention, ProgramOffset)
// and its methods are named in LastWorld_tools.rso. The members of Param and FixProgramParam and the members marked
// "menu" have the names of the debug menu (0x8037E9E0, 0x8037ECF0); the others are descriptive.
namespace gs {
struct CameraBox;
}

class GameCamera {
public:
    // The names are the ones of the csv file (0x8037E12C) and the debug menu; the others are not known.
    enum Mode {
        MODE_DEFAULT = 0,
        MODE_CONTROL = 1,
        MODE_HIDE = 2,
        MODE_SHOOT = 3,
        MODE_CROUCH = 4,
        MODE_CHANT = 5,
        MODE_BIRD_VIEW = 6,
        MODE_7 = 7,
        MODE_CHASE = 8,
        MODE_CHASE_REAR = 9,
        MODE_FIX = 10,
        MODE_FIX_ROT_Y = 11,
        MODE_12 = 12,
        MODE_13 = 13,
        MODE_14 = 14,
        MODE_15 = 15,
        MODE_16 = 16,
        MODE_17 = 17,
        MODE_18 = 18,
        MODE_19 = 19,
        MODE_20 = 20,
        MODE_MAX
    };

    // sizeof 0x3C.
    struct Param {
        Param() : mOffsetRotY(0.0f) {}

        // 0x8037F830: values from a to b; mUnk38 is the one of a. The name is descriptive.
        void Lerp(const Param& a, const Param& b, float rate);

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

        // The next four are weak functions; the names are descriptive.
        void Start(int state, const Param& param, float step) {  // 0x8037E89C
            if (mState != state && mState != 4) {
                mState = state;
                mParam = param;
                mStep = step;
                mRate = 1.0f;
            }
        }
        int IsActive() const { return mState != 0; }  // 0x803829C0
        void End() { mState = 0; }                    // 0x8032EC94
        void Update() {                               // 0x803829D4
            mRate -= mStep;
            mRate = MAX(0.0f, mRate);
        }
        // Inlined in 0x803731E8; the name is descriptive.
        void Start(const Param& param, float rate, float step) {
            if (mState != 1 && mState != 4) {
                mState = 1;
                mParam = param;
                mStep = step;
                mRate = rate;
            }
        }

        int mState;    // +0x00, 0 = off, 4 while a special attack changes the parameters (0x80261DC0)
        float mRate;   // +0x04
        float mStep;   // +0x08
        Param mParam;  // +0x0C
    };

    // sizeof 0x20, cleared with memset by the constructor.
    struct FixProgramParam {
        // Inlined in 0x8038DDE0, the name is descriptive.
        void GetPoints(atn::Vector3& position, atn::Vector3& target) const {
            position = mPosition;
            target = mTarget;
        }

        atn::Vector3 mPosition;  // +0x00
        atn::Vector3 mTarget;    // +0x0C
        float mAngleOfView;      // +0x18
        int mPlayerOffset;       // +0x1C
    };

    // Camera position kept over a mode change (0x80383254), sizeof 0x28.
    struct BackupParam {
        atn::Vector3 mPosition;  // +0x00
        atn::Vector3 mTarget;    // +0x0C
        atn::Vector3 mDirection;  // +0x18, from the position to the target
        float mUnk24;            // +0x24
    };

    // Mode and place of the camera, kept over the camera after a battle (0x80378C44), sizeof 0x28. The name is descriptive.
    struct BackupMode {
        int mMode;               // +0x00
        int mPrevMode;           // +0x04
        int mUnk08;              // +0x08, mUnk808
        atn::Vector3 mPosition;  // +0x0C
        atn::Vector3 mTarget;    // +0x18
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

        atn::Vector3 fn_803933F4() const;  // 0x803933F4: random offset of this frame, it fades out

        bool IsActive() const { return mUnk00 < mFrame; }  // inlined at 0x803920C8, name is descriptive

        int mUnk00;  // +0x00, only its lowest bit is kept when a shake starts
        int mFrame;  // +0x04
        float mX;    // +0x08
        float mY;    // +0x0C
    };

    // Point that the camera turns to during special attacks, sizeof 0x2C.
    struct Attention {
        Attention()
            : mEnable(false), mPrevEnable(false), mTime(0), mDuration(15), mPosition(0.0f, 0.0f, 0.0f),
              mUnk18(0.0f, 0.0f, 0.0f) {}

        // Inlined twice at 0x80392510; the name is descriptive.
        float GetRate() const {
            return 0.5f * (1.0f - cosf((float)M_PI * MIN(MAX((float)mTime / mDuration, 0.0f), 1.0f)));
        }

        // Both are inlined at 0x80392510, the names are descriptive: the values of the camera, moved towards this point.
        atn::Vector3 UpdateTarget(const atn::Vector3& target) {
            float rate = GetRate();
            if (mEnable && mPrevEnable) {
                mUnk18 = atn::Lerp(mUnk18, mPosition, rate);
            } else {
                mUnk18 = atn::Lerp(target, mPosition, rate);
            }
            return mUnk18;
        }
        float UpdateAngleOfView(float angle) {
            float rate = GetRate();
            if (mEnable && mPrevEnable) {
                if (mUnk24 > 0.0f) {
                    mUnk28 = atn::Lerp(mUnk28, mUnk24, rate);
                } else {
                    mUnk28 = atn::Lerp(mUnk28, angle, rate);
                }
            } else {
                if (mUnk24 > 0.0f) {
                    mUnk28 = atn::Lerp(angle, mUnk24, rate);
                } else {
                    mUnk28 = angle;
                }
            }
            return mUnk28;
        }

        // Inlined where enemies start a special attack (0x8026210C); the name is descriptive.
        void Start(const atn::Vector3& position, bool immediate = false, float a = 0.0f) {
            mPrevEnable = mEnable;
            mEnable = true;
            mPosition = position;
            mUnk24 = a;
            mTime = immediate ? mDuration : 0;
        }

        bool mEnable;            // +0x00
        bool mPrevEnable;        // +0x01
        int mTime;               // +0x04, 0 to mDuration
        int mDuration;           // +0x08
        atn::Vector3 mPosition;  // +0x0C
        atn::Vector3 mUnk18;     // +0x18
        float mUnk24;            // +0x24, angle of view, none if it is not above 0
        float mUnk28;            // +0x28, last angle of view
    };

    // sizeof 0x1C.
    struct ProgramOffset {
        ProgramOffset() : mPosition(0.0f, 0.0f, 0.0f), mTarget(0.0f, 0.0f, 0.0f), mUnk18(0.0f) {}

        atn::Vector3 mPosition;  // +0x00
        atn::Vector3 mTarget;    // +0x0C
        float mUnk18;            // +0x18
    };

    // Inlined at 0x80257934; the name is descriptive.
    void StartAttention(const atn::Vector3& position) {
        Attention& attention = mAttention;
        attention.Start(position);
    }

    // Inlined where enemies start a special attack (0x802620A4); the name is descriptive.
    const Param& fn_80122558() const { return mDefaultParam; }  // 0x80122558, weak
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
        mAttention.Start(position, immediate, a);
    }
    Attention& fn_80266164() { return mAttention; }           // 0x80266164

    GameCamera();   // 0x8037D8B8
    ~GameCamera();  // 0x8037DC68

    void fn_8037DD00();  // default values of the parameters
    // Reads the parameters of one camera of a map from a csv file. The data stays valid after the call.
    void fn_8037E12C(const char* data, unsigned int size, int id, int frame);
    void fn_8037E9E0();  // debug menu
    void fn_8037ECF0(const char* name, atn::MindowsFolder* parent, Param* param);

    // Turns the camera behind the player. The names are in LastWorld_tools.rso. A negative speed is the one of the
    // SetConfig; immediate moves the camera at once.
    bool IsModeChanged() const { return mMode != mPrevMode; }  // inlined at 0x803A923C; the name is descriptive
    void StartRollBack(int immediate, int reset, float speed);                           // 0x8037EF30
    void StartRollBack(const CharaTask* player, int immediate, int reset, float speed);  // 0x8037EF48

    void fn_8037F690(const atn::Vector3& position);  // moves the camera to a position, the target follows
    void fn_8037F6D8(const atn::Vector3& position);  // the same with mUnk858
    void fn_8037F724(const atn::Vector3& position);  // changes the position of the movement
    void Update();                                   // 0x8037F744
    void fn_8037F9AC(const CharaTask* player);       // default, chase, 16, 17

    // Turns the target around an axis with a stick. The speed is kept from frame to frame.
    static void fn_80383F7C(float& speed, atn::Vector3& target, const atn::Vector3& center, const atn::Vector3& axis,
                            const Param& param, int slow, float stick, float rate);
    void fn_80390A88();                              // moves the bird view with the sticks
    void fn_80387DE4(const CharaTask* player);       // bird view that follows the player (Config: AlwaysBirdview)

    // Every frame, one for each mode (table at 0x8074E114).
    void fn_80382A1C(const CharaTask* player);  // CHASE_REAR
    void fn_803830A8(const CharaTask* player);  // CONTROL
    void fn_8038378C(const CharaTask* player);  // HIDE
    void fn_80384188(const CharaTask* player);  // SHOOT
    void fn_80385B48(const CharaTask* player);  // CROUCH
    void fn_80387548(const CharaTask* player);  // CHANT
    void fn_80387910(const CharaTask* player);  // BIRD_VIEW
    void fn_803884B8(const CharaTask* player);  // 7
    void fn_80388A88(const CharaTask* player);  // FIX
    void fn_80388C44(const CharaTask* player);  // FIX_ROT_Y
    void fn_80389060(const CharaTask* player);  // 12
    void fn_80389210(const CharaTask* player);  // 13
    void fn_803893A0(const CharaTask* player);  // 14
    void fn_8038952C(const CharaTask* player);  // 15
    void fn_80389678(const CharaTask* player);  // 18, 19
    void fn_803897EC(const CharaTask* player);  // 20
    // First frame of a mode (table at 0x8074E018).
    void fn_80389A00(const CharaTask* player);  // DEFAULT, 16, 17
    void fn_8038A1B8(const CharaTask* player);  // CHASE_REAR
    void fn_8038A1D8(const CharaTask* player);  // CHASE
    void fn_8038A200(const CharaTask* player);  // CONTROL
    void fn_8038A5F0(const CharaTask* player);  // HIDE
    void fn_8038B148(const CharaTask* player);  // SHOOT
    void fn_8038B650(const CharaTask* player);  // CROUCH
    void fn_8038BD78(const CharaTask* player);  // CHANT
    void fn_8038C070(const CharaTask* player);  // BIRD_VIEW
    void fn_8038C5B0(const CharaTask* player);  // 7
    void fn_8038C928(const CharaTask* player);  // FIX
    void fn_8038CD94(const CharaTask* player);  // FIX_ROT_Y
    void fn_8038D1C0(const CharaTask* player);  // 12
    void fn_8038D4D4(const CharaTask* player);  // 13
    void fn_8038D854(const CharaTask* player);  // 14
    void fn_8038DBE4(const CharaTask* player);  // 15
    void fn_8038DDE0(const CharaTask* player);  // 18, 19
    void fn_8038DF5C(const CharaTask* player);  // 20

    // Moves the camera from the values at the start of the mode to the ones given.
    void fn_8038AEF0(const atn::Vector3& position, const atn::Vector3& target, const CharaTask* player, int arg4,
                     float angle, float rate);
    // Collisions of the camera. The base is the point that the camera must be able to see.
    void fn_8038E23C(const CharaTask* player, const Param& param, atn::Vector3& position, const atn::Vector3& target);
    void fn_8038E540(const CharaTask* player, const Param& param, atn::Vector3& position, const atn::Vector3& target,
                     const atn::Vector3& base);
    void fn_8038E9B0(const CharaTask* player, const Param& param, atn::Vector3& position, atn::Vector3& target,
                     const atn::Vector3& base);
    void fn_803903E0(const atn::Vector3& target, float rotationY, int arg2);  // moves the target of the bird view
    void SetMode(int mode);      // 0x80389838, the name is descriptive
    void fn_80389884(int mode);  // sets mUnk804 and swaps the values of the RenderConfig
    void fn_80390374();          // SetMode(mUnk804)
    void fn_8038F52C(const CharaTask* player);  // chooses the mode by the action of the player
    void fn_8038EF94(const Param& param, int mode);  // replaces the parameters of a mode

    // Applies the effects to mCamera and passes the result to the RenderManager.
    void fn_80392964(int swing = 1, int shake = 1, int attention = 1, int move = 1);
    void fn_803918EC();                       // swing (mUnk8F4)
    void fn_803920C8();                       // mShake
    void fn_80392510();                       // mAttention
    void fn_80392FE8();                       // movement from mUnkA20
    void fn_803928C0();                       // mProgramOffset
    void fn_80392C94(BackupMode& backup) const;
    void fn_80392CE0(const BackupMode& backup);
    void fn_80392D2C(const atn::Camera& camera, float speed);  // starts a movement from another camera
    void fn_8039328C();                       // draws the debug info
    void fn_803933A4();                       // stops the effects

    // Turns to the target of 0x8037F690, six frames long. Inlined in 0x80384188 and 0x80385B48, the name is
    // descriptive.
    void UpdateTurn(const Param& param) {
        mUnk83C++;
        if (mUnk83C > 6) {
            mUnk83C = 6;
        }
        float rate = mUnk83C / 6.0f;
        float angle = atn::Lerp(mUnk85C, 0.6f * param.mAngleOfView, rate);
        atn::Vector3 target = atn::Lerp(mUnk84C, mUnk840, rate);
        mCamera.SetAngleOfView(angle);
        mCamera.SetTarget(target);
        mCamera.CalcMatrix();
        fn_80392964(1, 1, 0, 0);
    }

    // Inlined in 52 places, for example gmk::ShakeCamera; the name is descriptive.
    void SetShake(int frame, float x, float y) {
        mShake.mUnk00 %= 2;
        mShake.mFrame = frame;
        mShake.mX = x;
        mShake.mY = y;
    }

    // Always inlined; the name is descriptive.
    void SetProgramOffset(const ProgramOffset& offset) { mProgramOffset = offset; }
    void ClearProgramOffset() {
        mProgramOffset.mPosition.Set(0.0f, 0.0f, 0.0f);
        mProgramOffset.mTarget.Set(0.0f, 0.0f, 0.0f);
        mProgramOffset.mUnk18 = 0.0f;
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

    const atn::Vector3& GetUnk8A4() const { return mUnk8A4; }   // inlined in 0x803903E0
    const atn::Vector3& GetUnk8BC() const { return mUnk8BC; }   // inlined in 0x80390A88
    float GetUnk8A0() const { return mUnk8A0; }                  // inlined in 0x80387DE4
    int GetMode() const { return mMode; }                        // 0x803D6F70, weak
    const atn::Camera& GetCamera() const { return mCamera; }  // 0x803D6EEC, weak
    // Inlined in 0x8019356C (stack layout), the name is descriptive.
    void KeepView() { mUnk960 = mCamera.GetPosition() - mCamera.GetTarget(); }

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
    int GetPrevMode() const { return mPrevMode; }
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
    CharaTask* mUnk860;                // +0x860, character that the camera turns to while the player aims
    float mUnk864;                     // +0x864, 0 to 1
    atn::Vector3 mUnk868;              // +0x868, target without the side offset
    float mUnk874;                     // +0x874
    float mUnk878;                     // +0x878
    float mUnk87C;                     // +0x87C
    int mUnk880;                       // +0x880
    atn::Vector3 mUnk884;              // +0x884
    atn::Vector3 mUnk890;              // +0x890
    int mUnk89C;                       // +0x89C
    float mUnk8A0;                     // +0x8A0, pi
    atn::Vector3 mUnk8A4;              // +0x8A4, drawn as a sphere
    atn::Vector3 mUnk8B0;              // +0x8B0, copy of mUnk8A4 (0x80387DE4)
    atn::Vector3 mUnk8BC;              // +0x8BC, copy of mUnk8A4 (0x803903E0)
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
    atn::XSCAObject* mUnk8F4;            // +0x8F4, ambient camera of the map (0x8049DEE4)
    float mUnk8F8;                     // +0x8F8
    float mUnk8FC;                     // +0x8FC, 1
    Shake mShake;                      // +0x900
    Attention mAttention;              // +0x910
    ProgramOffset mProgramOffset;      // +0x93C
    float mUnk958;                     // +0x958, set to 1.0 by chr::ControlThrustForCocoon (0x80196548)
    float mUnk95C;                     // +0x95C, 1
    atn::Vector3 mUnk960;              // +0x960, set by chr::ControlThrust (0x8019356C)
    float mUnk96C;                     // +0x96C
    float mUnk970;                     // +0x970
    float mUnk974;                     // +0x974
    atn::Vector3 mUnk978;              // +0x978
    int mUnk984;                       // +0x984
    float mUnk988;                     // +0x988
    atn::Vector3 mUnk98C[8];           // +0x98C
    float mInterpSpeed;                // +0x9EC, menu
    int mInterpFrame;                  // +0x9F0, menu
    int mCollisionMode;                // +0x9F4, menu
    atn::Vector3 mUnk9F8;              // +0x9F8, position of the node "hips" (0x8038B148)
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
    const gs::CameraBox* mUnkC20;              // +0xC20, last argument of 0x804A04AC
    atn::RenderConfig::Dof mUnkC24;               // +0xC24, saved values
    atn::RenderConfig::Dof mUnkC54;               // +0xC54, values while mUnkC20 is active
    int mUnkC84;                       // +0xC84, 1 while mUnkC54 is in use
    atn::Vector2 mUnkC88[3];           // +0xC88
    float mUnkCA0;                     // +0xCA0
    float mUnkCA4;                     // +0xCA4
    float mUnkCA8;                     // +0xCA8, 1
};

#endif  // GAMECAMERA_H
