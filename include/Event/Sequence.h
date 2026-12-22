// Event::Sequence: atn::Task and Event::Node (+0x48) are its bases in the RTTI (0x80794408).
#pragma once
#ifndef EVENT_SEQUENCE_H
#define EVENT_SEQUENCE_H

#include "Event/Actor.h"
#include "Event/AnimationData.h"
#include "Event/EffectData.h"
#include "Event/MovieData.h"
#include "Event/Node.h"
#include "Event/StringData.h"
#include "atn/SoundHandle.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "boost/shared_ptr.h"
#include "std/vector.h"

class GameMessageWindow;

namespace Event {

class DialogHead;

// Texts of a sequence. The class name is not known.
struct MessageTable {
    // Element, sizeof 0x38.
    struct Entry {
        int mUnk00;               // +0x00: number of the text
        int mUnk04;               // +0x04
        const wchar_t* mText;     // +0x08
        unsigned char mUnk0C[0x2C];  // +0x0C
    };

    int mUnk00[2];         // +0x00
    unsigned int mCount;   // +0x08
    Entry* mEntries;       // +0x0C
    int mUnk10[2];         // +0x10
};

class Cut : public Node {
public:
    Sequence* mSequence;  // +0x08
    int mUnk0C;           // +0x0C
};

// The resources of one kind in a sequence, sizeof 0x10. The class name is in LastWorld_tools.rso.
template <typename T>
class DataManager {
public:
    // Out of line for Actor at 0x8055A404.
    T* Find(int id) {
        for (int i = 0; i < (int)mData.size(); i++) {
            T* data = &mData[i];
            if (id == data->GetUnk14()) {
                return data;
            }
        }
        return 0;
    }

private:
    std::vector<T> mData;  // +0x00
    int mUnk0C;            // +0x0C
};

class Sequence : public atn::Task, public Node {
public:
    virtual ~Sequence();                             // 0x8053E6E4
    virtual bool Query();                            // 0x8053E8C4
    virtual void LoopExecute();                      // 0x8053F114
    virtual void Draw();                             // 0x8053F4F4

    Cut* FindCut(int id) {
        for (int i = 0; i < (int)mCuts.size(); i++) {
            Cut* cut = mCuts[i].get();
            if (id == cut->mUnk0C) {
                return cut;
            }
        }
        return 0;
    }
    atn::SoundHandle* GetEnvSound(unsigned int index) { return index <= 3 ? &mEnvSounds[index] : 0; }

    int mUnk50;                                  // +0x050
    unsigned char mUnk54[0x44];                  // +0x054
    unsigned int mUnk98Rest0 : 8;                // +0x098: flag bits
    unsigned int mUnk98Bit23 : 1;                // the speaking actor is taken from mDialogHead
    unsigned int mUnk98Rest1 : 4;
    unsigned int mUnk98Bit18 : 1;                // cleared while ActionCheck waits
    unsigned int mUnk98Rest2 : 18;
    atn::Vector3 mUnk9C;                         // +0x09C: subtracted from positions of the event data
    atn::Vector3 mUnkA8;                         // +0x0A8: added after the rotation
    float mUnkB4;                                // +0x0B4: rotation about Y
    std::vector<boost::shared_ptr<Cut> > mCuts;  // +0x0B8
    unsigned char mUnkC4[0x10];                  // +0x0C4
    DataManager<AnimationData> mAnimations;        // +0x0D4
    DataManager<EffectData> mEffects;            // +0x0E4
    unsigned char mUnkF4[0x20];                  // +0x0F4
    DataManager<StringData> mSounds;               // +0x114: names of sounds
    unsigned char mUnk124[0x20];                 // +0x124
    DataManager<MovieData> mMovies;                // +0x144
    unsigned char mUnk154[0x10];                 // +0x154
    DataManager<Actor> mActors;                    // +0x164
    atn::SoundHandle mEnvSounds[4];              // +0x174
    unsigned char mUnk184[0xC];                  // +0x184
    int mUnk190;                                 // +0x190: number of the event
    int mUnk194;                                 // +0x194
    float mUnk198;                               // +0x198: current frame
    int mUnk19C;                                 // +0x19C
    int mCurrentCutIndex;                        // +0x1A0
    int mUnk1A4[2];                              // +0x1A4
    int mUnk1AC;                                 // +0x1AC
    int mUnk1B0;                                 // +0x1B0
    int mUnk1B4;                                 // +0x1B4
    int mUnk1B8;                                 // +0x1B8
    unsigned char mUnk1BC[0x18];                 // +0x1BC
    MessageTable mMessages;                      // +0x1D4
    GameMessageWindow* mMessageWindow;           // +0x1EC
    unsigned char mUnk1F0[0x90];                 // +0x1F0
    DialogHead* mDialogHead;                     // +0x280
};

}  // namespace Event

// Methods of Sequence that are still named after their address.
extern "C" atn::Vector3 fn_80541BDC(const Event::Sequence* sequence, const atn::Vector3& position);
extern "C" atn::Vector3 fn_80541C98(const Event::Sequence* sequence, const atn::Vector3& direction);

#endif  // EVENT_SEQUENCE_H
