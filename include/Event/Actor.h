#pragma once
#ifndef EVENT_ACTOR_H
#define EVENT_ACTOR_H

#include "Event/CommonData.h"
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

// std::string: the bytes and the three methods below are MSL basic_string<char>, which has no header here yet.
// symbols.txt still names the methods after this class.
struct ActorNameString {
    union {
        int mWord0;
        unsigned char mLength;
        char mInlineA[4];
    };
    union {
        int mCapacity;
        char mInlineB[4];
    };
    union {
        char* mPtr;
        char mInlineC[4];
    };
    int GetLength();
    char* GetAt(int index);
    bool Equals(const char* other);
};

// The Event::Puppeteer<T> field read here. Puppeteer.h has no members yet.
struct ActorPuppeteerView : public atn::Task {
    union {
        CharaTask* mChara;  // +0x48, Puppeteer<CharaTask>
        atn::Model* mModel;      // +0x48, Puppeteer<atn::Model>
    };
};

// sizeof 0x1C0, constructor 0x8000D528. The RTTI base is Event::CommonData (owner, name and mUnk14).
class Actor {
public:
    // 0x2C-byte element (nested type name from the RSO).
    struct NodeVar {
        int mUnk00;            // +0x00
        int mUnk04;            // +0x04
        atn::Vector3 mUnk08;   // +0x08
        atn::Vector3 mUnk14;   // +0x14
        atn::Vector3 mUnk20;   // +0x20
    };

    // Arguments of one 0x8014F4FC call (nested type name from the RSO).
    struct Equipment {
        int mUnk00;  // +0x00
        int mUnk04;  // +0x04
    };

    virtual void vfunc0();
    virtual void vfunc1();
    virtual int vfunc2();
    CommonOwner* GetChara();  // returns the owning Event::Sequence

    int GetUnk14() const { return mUnk14; }
    int GetState() const { return mState; }

private:
    CommonOwner* mOwner;                    // +0x004, the owning Event::Sequence
    ActorNameString mName;                  // +0x008
    int mUnk14;                             // +0x014
    unsigned int mUnk18;                    // +0x018, flag bits
    ActorPuppeteerView* mObject;            // +0x01C, a Puppeteer in states 1, 3 and 7
    int mState;                             // +0x020
    atn::SimpleVector<NodeVar> mNodeVars;   // +0x024
    int mUnk30;                             // +0x030
    atn::Vector3 mUnk34;                    // +0x034, saved position
    atn::Vector3 mUnk40;                    // +0x040, saved rotation
    std::vector<unsigned int> mUnk4C;       // +0x04C, 4-byte elements
    int mUnk58;                             // +0x058
    int mUnk5C;                             // +0x05C
    float mUnk60;                           // +0x060
    unsigned char mUnk64[0x18];             // +0x064, unknown: not initialised
    int mUnk7C[12];                         // +0x07C
    std::vector<Equipment> mEquipment;      // +0x0AC
    int mUnkB8;                             // +0x0B8
    int mUnkBC;                             // +0x0BC
    int mUnkC0;                             // +0x0C0
    atn::Vector3 mUnkC4[7];                 // +0x0C4
    int mUnk118[6];                         // +0x118
    int mUnk130;                            // +0x130
    int mUnk134;                            // +0x134
    unsigned char mUnk138[0xC];             // +0x138, unknown: not initialised
    unsigned char mUnk144;                  // +0x144
    unsigned char mUnk145;                  // +0x145
    unsigned char mUnk146;                  // +0x146
    std::vector<unsigned int> mUnk148;      // +0x148, 4-byte elements, used as pointers
    int mUnk154;                            // +0x154
    std::vector<atn::Color> mUnk158;        // +0x158, one colour per material
    std::vector<int> mUnk164;               // +0x164, one value per material
    std::vector<atn::Color> mUnk170;        // +0x170, same contents as mUnk158 at first
    std::vector<int> mUnk17C;               // +0x17C, same contents as mUnk164 at first
    unsigned char mUnk188;                  // +0x188
    int mUnk18C[13];                        // +0x18C, cleared with one memset
};

}  // namespace Event

// Methods of Actor that are still named after their address.
extern "C" atn::Vector3 fn_80010374(const Event::Actor* actor);
extern "C" float fn_80011964(const Event::Actor* actor);
extern "C" atn::ModelBase* fn_8001296C(const Event::Actor* actor);
extern "C" atn::ModelBase* fn_80012A1C(const Event::Actor* actor);

#endif  // EVENT_ACTOR_H
