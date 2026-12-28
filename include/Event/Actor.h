#pragma once
#ifndef EVENT_ACTOR_H
#define EVENT_ACTOR_H

#include "Event/CommonData.h"
#include "atn/NaturalCubicCurve.h"
#include "atn/ModelNodeVariation.h"
#include "atn/Color.h"
#include "atn/SimpleVector.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "std/vector.h"

class CharaTask;
class GimmickCommon;
class Protector;

namespace atn {
class ColliBase;
class Matrix3x4;
class Model;
class ModelBase;
}

namespace Event {

class Action;
class DummyData;
template <typename T>
class Puppeteer;

// Somebody or something that acts in an event. sizeof 0x1C0, constructor 0x8000D528.
class Actor : public CommonData {
public:
    // The RSO has a nested type of this name; 0x8008A00C fills a vector of them.
    typedef atn::ModelNodeVariation NodeVar;

    // Arguments of one 0x8014F4FC call (nested type name from the RSO).
    struct Equipment {
        Equipment(int category, int number) : mUnk00(category), mUnk04(number) {}
        Equipment(const Equipment& other) : mUnk00(other.mUnk00), mUnk04(other.mUnk04) {}  // inlined in 0x80543F64

        int mUnk00;  // +0x00
        int mUnk04;  // +0x04
    };

    // Vector of a node, sizeof 0x10. The name is not known.
    struct NodeVector {
        NodeVector() {}  // 0x80544294

        int mNodeNo;          // +0x00
        atn::Vector3 mValue;  // +0x04
    };

    // State of the character before the event, sizeof 0x34. It has its own copy constructor (0x80543C04).
    struct Unk24 {
        atn::SimpleVector<NodeVar> mNodeVars;  // +0x00
        int mUnk0C;                            // +0x0C, saved weapon
        atn::Vector3 mUnk10;                   // +0x10, saved position
        atn::Vector3 mUnk1C;                   // +0x1C, saved rotation
        std::vector<int> mUnk28;               // +0x28, saved state of the bones that are moved by physics
    };

    // Random movement of the eyes, sizeof 0x34. It has its own copy constructor (0x805445C8).
    struct EyeMotion {
        int mFrame;            // +0x00, frames until the eyes move again; cleared with the next ones
        atn::Vector3 mUnk04;   // +0x04, random direction of the eyes
        atn::Vector3 mUnk10;   // +0x10, present value of it
        atn::Vector3 mUnk1C;   // +0x1C
        atn::Vector3 mUnk28;   // +0x28
    };

    Actor(Sequence* owner, const char* name, int id);  // 0x8000D528
    // Written out: the destructors of the members follow the constructor in the order of the class (0x8000D760).
    ~Actor() {}

    virtual void load();         // 0x8000E820
    virtual void release();      // 0x8000ECC8
    virtual int check() const;   // 0x8000EDA8

    // Each makes mObject for one kind of name (0x8000E820).
    void fn_8000DB24(Sequence* owner, int type, int no);      // character of the map with this number
    void fn_8000E474(Sequence* owner, int type, int charaId);  // character "ev"
    void fn_8000E5D0(int id, int no);                          // gimmick
    void fn_8000E6B0(Sequence* owner, int id);                 // model of the sequence
    void fn_8000E7B8(Sequence* owner, int id);                 // dummy of the sequence

    void fn_8000EE8C();  // update of every frame
    void fn_8000F1EC();  // saves the state of the character or gimmick and prepares it for the event
    void fn_8000FAE8();  // puts the saved state back

    void fn_8001011C(const atn::Vector3& position);  // sets the position
    atn::Vector3 GetPosition() const;                // 0x80010374, name descriptive: position
    void fn_80010490(const atn::Vector3& rotation);  // sets the rotation
    atn::Vector3 fn_80010B68() const;                // rotation
    // Hangs it on the matrix of a node.
    void fn_8001122C(const atn::Matrix3x4* parent, int useTranslation, int useRotation, atn::Matrix3x4& local);
    atn::Vector3 fn_800112E0() const;    // direction
    void fn_80011420(float angle);       // sets the rotation about y
    float fn_80011964() const;           // rotation about y
    static unsigned int fn_800119B8();   // a number of parts; CostumeEditChara counts to it

    // Plays a motion of the character, gimmick or model. part: 0 all, 1 lower body, 2 upper body, 3 single nodes.
    void fn_800119C0(int part, int motionNo, int loop, int blend, Sequence* sequence, int set, int a, float speed,
                     float frame);
    void fn_80011E98(int motionNo, Sequence* sequence, int a, int b, int c, float d);  // motion of the face
    // Plays one of the standard motions of the character.
    void fn_80012054(int index, int loop, int blend, float speed, float frame);
    void fn_800121F0(float speed, int motionNo);  // fits the speed of a motion to that of the way
    void fn_80012294(int part, int motionNo, int blend);  // ends a motion
    void fn_80012540(int a);
    void fn_8001256C(int visible);
    void fn_800125C8(int enable);                    // collision of the character
    const atn::ColliBase* fn_8001260C() const;       // the collision capsule of its character
    void fn_80012638(int play);                      // effects of the model
    void fn_8001268C(int state, int force);          // state of the gimmick
    void fn_8001271C(int enable);                    // effects of the motions
    void fn_80012774(int enable);                    // sounds of the motions
    int fn_800127CC(int category, int number) const; // has the character such a weapon
    void Equip(int category, int number);            // changes the weapon
    void ChangeProtector(int kind, const char* name);  // not in the game; the name is descriptive
    CharaTask* GetChara();                          // 0x800128FC, the name is in LastWorld_tools.rso
    const CharaTask* fn_80012934() const;            // the same
    atn::Model* GetModel();  // 0x8001296C, name descriptive
    const atn::Model* fn_80012A1C() const;
    const atn::Matrix3x4* fn_80012AC4(unsigned int nodeId) const;  // 0 is the actor itself

    // Turns the head to a node of another actor. Not in the game; the name is descriptive.
    void LookAtNode(const Actor* target, unsigned int nodeId, const atn::Vector3& offset, float speed);
    void fn_80012CBC(const atn::Vector3& rotation, float speed);  // turns the head
    void fn_80012CE4(const atn::Vector3& position, float speed);  // the same to a position
    void fn_80012D0C(float speed);                                // ends it
    // Turns the eyes to a node of another actor. offset turns the result once more.
    void fn_80012D34(const Actor* target, unsigned int nodeId, const atn::Vector3& position, int isAngle,
                     const atn::Vector3& offset, int hasLimit, float speed, float limit);
    void fn_800134B8(const atn::Vector3& rotation, float speed);  // turns the eyes
    void fn_800134E0(const atn::Vector3& position, float speed);  // the same to a position
    void fn_80013508(const atn::Matrix3x4* matrix, const atn::Vector3& offset, float speed);  // or to a node
    void fn_80013530(float speed);                                // ends it
    void fn_80013558();  // puts the colours and the visibility of the materials back

    int GetState() const { return mState; }
    // Inlined in 0x80011E98; the name is descriptive.
    CharaTask* GetCharaObject() const;
    // Inlined in 0x8000FAE8; the names are descriptive.
    unsigned int GetSavedFreeze() const { return mSavedFreeze; }
    // Inlined in 0x8010DD34, which reads the word again for each one; the names are descriptive.
    unsigned int GetUnk18Bit29() const { return mUnk18Bit29; }
    void SetUnk18Bit29(unsigned int value) { mUnk18Bit29 = value; }
    // Inlined in 0x8000F1EC, which reads the word again after it; the name is descriptive.
    unsigned int GetUnk18Bit24() const { return mUnk18Bit24; }
    unsigned int GetUnk18Bit9() const { return mUnk18Bit9; }
    // Its object is a CharaTask. Inlined in 0x804881B8 and 0x80488534; the name is descriptive.
    bool IsChara() const { return mState == 1 || mState == 7; }

    // Weak functions of ActionActor.cpp; the names are unknown.
    int fn_80551D78() const { return mState == 6; }  // is it no real actor, but the origin of the event
    int fn_80551DFC() const { return mUnk130; }
    atn::Vector3 fn_80551E04() const { return mUnkD0; }
    atn::Vector3 fn_80551E18() const { return mUnkC4; }
    void fn_80551E2C(const atn::Vector3& rotation) { mUnkC4 = rotation; }
    void fn_80551E40(atn::Vector3& position) { mUnkD0 = position; }
    int fn_80551E90() const { return mState; }
    atn::Vector3 fn_80552030(float rate) { return mPath.GetPosition(rate); }
    void fn_805521DC(const atn::Vector3& direction);  // turns it into the direction

    // Inlined in 0x8000EE8C, the name is descriptive.
    int IsLoadingProtector() const;

    // Inlined in ActionActor.cpp; the names are descriptive.
    int AddMotion(Action* action) {
        for (int i = 0; i < 3; i++) {
            if (mMotionActions[i] == 0) {
                mMotionActions[i] = action;
                return i;
            }
        }
        return -1;
    }
    void RemoveMotion(Action* action) {
        for (int i = 0; i < 3; i++) {
            if (mMotionActions[i] == action) {
                mMotionActions[i] = 0;
            }
        }
    }
    void ClearMotions() {
        for (int i = 0; i < 3; i++) {
            mMotionActions[i] = 0;
        }
    }
    atn::Color GetFirstColor(int materialNo) const { return mUnk158[materialNo]; }
    atn::Color GetLastColor(int materialNo) const { return mUnk170[materialNo]; }
    // The next four are inlined in ActionActorNode::vfunc0, the names are descriptive.
    atn::Vector3 GetNodeTranslation(int nodeNo) const {
        for (unsigned int i = 0; i < mUnk118.size(); i++) {
            if (nodeNo == mUnk118[i].mNodeNo) {
                return mUnk118[i].mValue;
            }
        }
        return atn::constant::VEC3_ZERO;
    }
    atn::Vector3 GetNodeRotation(int nodeNo) const {
        for (unsigned int i = 0; i < mUnk124.size(); i++) {
            if (nodeNo == mUnk124[i].mNodeNo) {
                return mUnk124[i].mValue;
            }
        }
        return atn::constant::VEC3_ZERO;
    }
    void SetNodeTranslation(int nodeNo, const atn::Vector3& value) {
        for (unsigned int i = 0; i < mUnk118.size(); i++) {
            if (nodeNo == mUnk118[i].mNodeNo) {
                mUnk118[i].mValue = value;
                return;
            }
        }
        NodeVector vector;
        vector.mNodeNo = nodeNo;
        vector.mValue = value;
        mUnk118.push_back(vector);
    }
    void SetNodeRotation(int nodeNo, const atn::Vector3& value) {
        for (unsigned int i = 0; i < mUnk124.size(); i++) {
            if (nodeNo == mUnk124[i].mNodeNo) {
                mUnk124[i].mValue = value;
                return;
            }
        }
        NodeVector vector;
        vector.mNodeNo = nodeNo;
        vector.mValue = value;
        mUnk124.push_back(vector);
    }

    // State of the character or gimmick before the event, saved by 0x8000F1EC.
    union {
        unsigned int mUnk18;                // +0x018, cleared as a whole
        struct {
            unsigned int mIsSaved : 1;
            unsigned int mUnk18Bit30 : 1;
            unsigned int mUnk18Bit29 : 1;   // it has arrived (BehaviorFollow, BehaviorMoveTo)
            unsigned int mUnk18Rest0 : 3;
            unsigned int mUnk18Bit25 : 1;   // the object comes from the map
            unsigned int mUnk18Bit24 : 1;   // the event leaves the character alone
            unsigned int mSavedCtrlMode : 8;
            unsigned int mSavedFreeze : 1;
            unsigned int mSavedPause : 1;
            unsigned int mSavedVisible : 1;
            unsigned int mSavedColli : 1;
            unsigned int mUnk18Bit11 : 1;   // bit 1 of CharaParamBase::mFlags
            unsigned int mUnk18Bit10 : 1;   // CharaTask::mModelEfpPlaying
            unsigned int mUnk18Bit9 : 1;    // CharaMotionCommand::mUnk10
            unsigned int mUnk18Rest1 : 9;
        };
    };
    union {
        Puppeteer<CharaTask>* mCharaPuppeteer;   // +0x01C, states 1 and 7
        GimmickCommon* mGimmick;                 // state 2
        Puppeteer<atn::Model>* mModelPuppeteer;  // state 3
        DummyData* mDummy;                       // state 4
    };
    int mState;                             // +0x020
    Unk24 mUnk24;                           // +0x024
    int mUnk58;                             // +0x058, motion to go back to, -1 for the standard one
    atn::NaturalCubicCurve mPath;           // +0x05C, way of ActionActorPosition
    std::vector<Equipment> mEquipment;      // +0x0AC
    Action* mMotionActions[3];              // +0x0B8, the actions that play a motion
    atn::Vector3 mUnkC4;                    // +0x0C4, rotation of ActionActorPosition
    atn::Vector3 mUnkD0;                    // +0x0D0, position of ActionActorPosition
    atn::Vector3 mUnkDC;                    // +0x0DC, rotation of ActionActorHeading
    atn::Vector3 mUnkE8;                    // +0x0E8, position that ActionActorHeading looks at
    atn::Vector3 mUnkF4;                    // +0x0F4, rotation of ActionActorEyes
    atn::Vector3 mUnk100;                   // +0x100, position that ActionActorEyes looks at
    atn::Vector3 mUnk10C;                   // +0x10C
    atn::SimpleVector<NodeVector> mUnk118;  // +0x118, translations of ActionActorNode
    atn::SimpleVector<NodeVector> mUnk124;  // +0x124, rotations of ActionActorNode
    int mUnk130;                            // +0x130, number of the curve of ActionActorPosition
    int mUnk134;                            // +0x134, the same for ActionActorHeading
    int mUnk138;                            // +0x138, the same for ActionActorEyes
    int mUnk13C;                            // +0x13C, the same for ActionActorNode
    int mUnk140;                            // +0x140, the same for ActionActorMaterial
    unsigned char mUnk144;                  // +0x144, ActionActorHeading starts from the present direction
    unsigned char mUnk145;                  // +0x145, the same for ActionActorEyes
    unsigned char mUnk146;                  // +0x146, ActionActorNode drops its vectors
    std::vector<Protector*> mUnk148;        // +0x148, armor that the character puts on once it is loaded
    int mUnk154;                            // +0x154
    std::vector<atn::Color> mUnk158;        // +0x158, one colour per material
    std::vector<int> mUnk164;               // +0x164, one value per material
    std::vector<atn::Color> mUnk170;        // +0x170, same contents as mUnk158 at first
    std::vector<int> mUnk17C;               // +0x17C, same contents as mUnk164 at first
    unsigned char mUnk188;                  // +0x188
    EyeMotion mEyeMotion;                   // +0x18C
};

}  // namespace Event

#endif  // EVENT_ACTOR_H
