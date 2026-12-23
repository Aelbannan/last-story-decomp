#pragma once
#ifndef EVENT_ACTOR_H
#define EVENT_ACTOR_H

#include "Event/CommonData.h"
#include "Unk8032AF90.h"
#include "atn/ModelNodeVariation.h"
#include "atn/Color.h"
#include "atn/SimpleVector.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "std/vector.h"

class CharaTask;

namespace atn {
class Model;
class ModelBase;
}

namespace Event {

// The Event::Puppeteer<T> field read here. Puppeteer.h has no members yet.
struct ActorPuppeteerView : public atn::Task {
    union {
        CharaTask* mChara;  // +0x48, Puppeteer<CharaTask>
        atn::Model* mModel;      // +0x48, Puppeteer<atn::Model>
    };
};

class Action;

// sizeof 0x1C0, constructor 0x8000D528.
class Actor : public CommonData {
public:
    // The RSO has a nested type of this name; 0x8008A00C fills a vector of them.
    typedef atn::ModelNodeVariation NodeVar;

    // Arguments of one 0x8014F4FC call (nested type name from the RSO).
    struct Equipment {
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
        int mUnk0C;                            // +0x0C
        atn::Vector3 mUnk10;                   // +0x10, saved position
        atn::Vector3 mUnk1C;                   // +0x1C, saved rotation
        std::vector<unsigned int> mUnk28;      // +0x28, 4-byte elements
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

    virtual void load();
    virtual void release();
    virtual int check() const;
    Sequence* GetChara();  // returns the owning Event::Sequence

    int GetState() const { return mState; }
    // Its object is a CharaTask. Inlined in 0x804881B8 and 0x80488534; the name is descriptive.
    bool IsChara() const { return mState == 1 || mState == 7; }

    // Weak functions of ActionActor.cpp; the names are unknown.
    int fn_80551D78() const { return mState == 6; }  // is it no real actor, but the origin of the event
    int fn_80551DFC() const { return mUnk130; }
    atn::Vector3 fn_80551E04() const { return mUnkD0; }
    atn::Vector3 fn_80551E18() const { return mUnkC4; }
    void fn_80551E2C(const atn::Vector3& rotation) { mUnkC4 = rotation; }
    void fn_80551E40(const atn::Vector3& position) { mUnkD0 = position; }
    int fn_80551E90() const { return mState; }
    atn::Vector3 fn_80552030(float rate) const { return mPath.GetPosition(rate); }
    void fn_805521DC(const atn::Vector3& direction);  // turns it into the direction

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
    static atn::Vector3 GetNodeVector(const atn::SimpleVector<NodeVector>& vectors, int nodeNo) {
        for (unsigned int i = 0; i < vectors.size(); i++) {
            if (nodeNo == vectors[i].mNodeNo) {
                return vectors[i].mValue;
            }
        }
        return lbl_807C7030;
    }
    static void SetNodeVector(atn::SimpleVector<NodeVector>& vectors, int nodeNo, const atn::Vector3& value) {
        for (unsigned int i = 0; i < vectors.size(); i++) {
            if (nodeNo == vectors[i].mNodeNo) {
                vectors[i].mValue = value;
                return;
            }
        }
        NodeVector vector;
        vector.mNodeNo = nodeNo;
        vector.mValue = value;
        vectors.push_back(vector);
    }

    unsigned int mUnk18Rest0 : 7;           // +0x018, flag bits
    unsigned int mUnk18Bit24 : 1;           // no section of the sequence uses it (0x80541F1C)
    unsigned int mUnk18Rest1 : 24;
    ActorPuppeteerView* mObject;            // +0x01C, a Puppeteer in states 1, 3 and 7
    int mState;                             // +0x020
    Unk24 mUnk24;                           // +0x024
    int mUnk58;                             // +0x058
    Unk8032AF90 mPath;                      // +0x05C, way of ActionActorPosition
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
    std::vector<unsigned int> mUnk148;      // +0x148, 4-byte elements, used as pointers
    int mUnk154;                            // +0x154
    std::vector<atn::Color> mUnk158;        // +0x158, one colour per material
    std::vector<int> mUnk164;               // +0x164, one value per material
    std::vector<atn::Color> mUnk170;        // +0x170, same contents as mUnk158 at first
    std::vector<int> mUnk17C;               // +0x17C, same contents as mUnk164 at first
    unsigned char mUnk188;                  // +0x188
    EyeMotion mEyeMotion;                   // +0x18C
};

}  // namespace Event

// Methods of Actor that are still named after their address.
extern "C" atn::Vector3 fn_80010374(const Event::Actor* actor);
extern "C" float fn_80011964(const Event::Actor* actor);
extern "C" atn::Model* fn_8001296C(const Event::Actor* actor);
extern "C" atn::ModelBase* fn_80012A1C(const Event::Actor* actor);

#endif  // EVENT_ACTOR_H
