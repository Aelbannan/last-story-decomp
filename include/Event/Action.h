#pragma once
#ifndef EVENT_ACTION_H
#define EVENT_ACTION_H

#include "Event/Node.h"
#include "atn/Crc.h"
#include "atn/Matrix3x4.h"
#include "atn/Vector3.h"
#include "boost/shared_ptr.h"
#include "std/basic_string.h"
#include "std/vector.h"

namespace atn {
class SoundCore;
}

namespace Event {

class Action;
class Section;
class Cut;
class Sequence;

// Owner of actions, inside a Section.
class Channel : public Node {
public:
    explicit Channel(Section* section);  // 0x8053A4E0

    Action* fn_8053A514(int index);  // adds an action; index is the one of the constructor of Action
    std::string GetFullName() const;  // removed by the linker: the names of the owners and its own

    // Inlined everywhere, like the ones of Section and Cut; the names are descriptive.
    int GetActionCount() const { return mActions.size(); }
    Action* GetAction(int index) const { return HasAction(index) ? mActions[index].get() : 0; }
    bool HasAction(int index) const { return index >= 0 && index < (int)mActions.size(); }

    Section* mSection;                                 // +0x08
    int mUnk0C;                                        // +0x0C: type of the actions
    int mUnk10;                                        // +0x10: 0 if the actions are not run
    std::vector<boost::shared_ptr<Action> > mActions;  // +0x14
};

// Part of a Cut. The class name is in the RTTI; mUnk10 names the actor or the camera its actions work on.
class Section : public Node {
public:
    Section(Cut* cut, int type);  // 0x8053C754

    Channel* fn_8053C78C();  // adds a channel
    std::string GetFullName() const;  // removed by the linker: the names of the owners and its own

    int GetChannelCount() const { return mChannels.size(); }
    Channel* GetChannel(int index) const { return HasChannel(index) ? mChannels[index].get() : 0; }
    bool HasChannel(int index) const { return index >= 0 && index < (int)mChannels.size(); }

    Cut* mCut;                                           // +0x08
    int mUnk0C;                                          // +0x0C
    int mUnk10;                                          // +0x10
    int mUnk14;                                          // +0x14: 0 if the channels are not run
    std::vector<boost::shared_ptr<Channel> > mChannels;  // +0x18

    int fn_802249E4() const { return mUnk0C; }  // weak at 0x802249E4
    int fn_80224618() const { return mUnk10; }  // weak at 0x80224618
};

// One command of an event sequence, sizeof 0x40 (allocated at 0x8053A514, constructor 0x8053770C).
// The chain of owners is Channel, Section, Cut, Sequence.
class Action : public Node {
public:
    // Type of a parameter: the constructor of an empty one sets 40.
    struct Param {
        Param() : mType(40), mInt(0) {}

        // Weak functions with the same code, one for each kind of value. The names are unknown.
        int fn_80551D2C() const { return mInt; }           // a selection
        int fn_80551D70() const { return mInt; }           // number of an actor
        unsigned int fn_80551D8C() const { return mInt; }  // CRC of the name of a node
        int fn_80552028() const { return mInt; }           // number of a path
        int fn_80224610() const { return mInt; }           // a flag
        float fn_80224600() const { return mFloat; }
        int fn_80224608() const { return mInt; }           // a frame
        int fn_802245B8() const { return mInt; }           // number of a motion

        int mType;  // +0x00
        union {
            int mInt;      // +0x04
            float mFloat;  // +0x04
            short mShort[2];  // +0x04
        };
    };

    // The order of the two allocation texts at 0x80793AF0 shows that the class names this vector before mForcePoints. The
    // typedef is descriptive.
    typedef std::vector<Param> ParamVector;

    // Nested type name from the RSO. One key of the curve that 0x8053A2EC evaluates.
    struct ForcePoint {
        ForcePoint() {}
        ForcePoint(float rate, float force) : mRate(rate), mForce(force) {}

        float mRate;   // +0x00: position in the action, 0 to 1
        float mForce;  // +0x04
    };

    // State that ActionCheck keeps in mWork.
    struct CheckState {
        unsigned int mCount : 16;
        unsigned int mFrame : 14;
        unsigned int mDone : 1;
        unsigned int mSide : 1;
    };

    // Free for the ActionProcessor of this action.
    union Work {
        int mInt;
        atn::SoundCore* mSound;
        CheckState mCheck;
    };

    Action(Channel* channel, int index);
    std::string GetFullName() const;  // removed by the linker: the names of the owners and its own
    virtual ~Action();
    virtual void vfunc1(int index, int value);

    Section* fn_805381A4();
    Section* fn_805381B0();
    Cut* fn_805381BC();
    Sequence* fn_805381CC() const;
    Sequence* fn_805381E0();
    atn::Vector3 fn_805381F4(int index);
    atn::Vector3 fn_805382C0(int index) const;
    atn::Vector3 fn_805384D0(int index);
    const atn::Matrix3x4* fn_805389BC(int index) const;
    atn::Vector3 fn_80538B1C(int index);
    atn::Vector3 fn_80538C18(int index);
    void fn_80538CE4(int index, const atn::Vector3& value);
    void fn_80538DC8(int index);
    void fn_80538FD8(int index);
    int fn_805391E8(unsigned int id);
    Param* fn_805392C0(unsigned int id);
    Param* fn_802245C0(const char* name) { return fn_805392C0(fn_800DC880(name, 0)); }  // weak at 0x802245C0
    Param* fn_80539334(unsigned int id);
    float fn_805393A8(int frame) const;
    int fn_805393FC(const ForcePoint& point);
    static bool fn_8053985C(const ForcePoint& a, const ForcePoint& b) { return a.mRate < b.mRate; }
    float fn_8053A2EC(float rate) const;

    bool HasParam(int index) const { return index >= 0 && index < (int)mParams.size(); }
    Param* GetParam(int index) {
        return HasParam(index) ? &mParams[index] : 0;
    }
    // The same out of line, for large functions.
    Param* fn_80551D34(int index) {
        return HasParam(index) ? &mParams[index] : 0;
    }
    int GetLength() const { return mEndFrame - mStartFrame; }  // inlined in 0x8055A4A0, descriptive
    int GetParamInt(int index) { return GetParam(index)->fn_80551D2C(); }
    float GetParamFloat(int index) { return GetParam(index)->fn_80224600(); }
    // The same for a const action (0x8055BB0C).
    const Param* GetParam(int index) const { return HasParam(index) ? &mParams[index] : 0; }
    int GetParamInt(int index) const { return GetParam(index)->mInt; }
    float GetParamFloat(int index) const { return GetParam(index)->mFloat; }
    void SetParam(int index, int type, float value) {
        Param* param = GetParam(index);
        param->mType = type;
        param->mFloat = value;
    }
    // Rate of the fades at a frame, 0 to 1. Inlined in 0x80561BD4 and 0x8055D0BC; the name is descriptive.
    float GetFadeRate(float frame, int start, int end) const {
        if (start <= frame && frame <= start + mFadeIn) {
            frame -= start;
            return frame <= 0.0f ? 0.0f : frame / mFadeIn;
        }
        if (end - mFadeOut <= frame && frame <= end) {
            frame -= end - mFadeOut;
            return frame <= 0.0f ? 1.0f : 1.0f - frame / mFadeOut;
        }
        return 1.0f;
    }
    int fn_8000D3A4() const { return mEndFrame - mStartFrame; }
    int fn_802239F8() const { return mStartFrame; }  // weak at 0x802239F8
    int fn_80223A00() const { return mEndFrame; }    // weak at 0x80223A00
    int fn_80223A08() const { return mType; }        // weak at 0x80223A08
    int fn_80223EC0() const { return mFadeOut; }     // weak at 0x80223EC0
    int fn_80223EB8() const { return mFadeIn; }  // weak at 0x80223EB8
    int GetWork() const { return mWork.mInt; }  // inlined in 0x805588F0; the name is descriptive

private:
    void Clear();
    void fn_805377F4(int type, int index);

public:
    Channel* mChannel;                     // +0x08
    int mType;                             // +0x0C: key of the table that 0x800081C0 searches
    int mStartFrame;                       // +0x10
    int mEndFrame;                         // +0x14
    int mFadeIn;                           // +0x18: frames
    int mFadeOut;                          // +0x1C: frames
    std::vector<ForcePoint> mForcePoints;  // +0x20
    ParamVector mParams;                   // +0x2C
    Work mWork;                            // +0x38
    int mUnk3C;                            // +0x3C: not set by the constructor
};

}  // namespace Event

// Description of one type of action, sizeof 0x28 (table 0x80775208). The name is not known.
struct ActionType {
    // One text of a parameter that is a selection.
    struct Selection {
        const char* mName;   // +0x00
        const char* mLabel;  // +0x04
    };

    // One parameter, sizeof 0x18.
    struct Param {
        union Value {
            Value() {}
            Value(int value) : mInt(value) {}
            Value(unsigned int value) : mInt(value) {}
            Value(const char* value) : mString(value) {}  // 0x8053AF38
            // The start-up code copies the bits through the stack (0x800084D8).
            Value(float value) {
                union {
                    float mFloat;
                    int mInt;
                } bits;
                bits.mFloat = value;
                mInt = bits.mInt;
            }

            int mInt;
            float mFloat;
            const char* mString;
        };

        const char* mName;            // +0x00
        unsigned int mId;             // +0x04: CRC of the name
        int mType;                    // +0x08: as in Event::Action::Param
        Value mDefault;               // +0x0C
        int mSelectionCount;          // +0x10
        const Selection* mSelection;  // +0x14
    };

    int mType;           // +0x00
    const char* mTitle;  // +0x04: text for the editor
    const char* mName;   // +0x08
    unsigned int mId;    // +0x0C: CRC of the name
    int mCategory;       // +0x10: 1 general, 2 camera, 3 actor, 4 dialog
    int mParamCount;     // +0x14
    Param* mParams;      // +0x18
    int mSelector;       // +0x1C: parameter that selects the variant, negative if there is none
    int mVariantCount;   // +0x20
    Param** mVariants;   // +0x24: descriptions of the parameters from mSelector on
};

extern "C" const ActionType* fn_800081C0(int type);
// Parameters of a type of action, or of one of its variants if that is not negative.
extern "C" ActionType::Param* fn_80008210(int type, int* paramCount, int variant);

#endif  // EVENT_ACTION_H
