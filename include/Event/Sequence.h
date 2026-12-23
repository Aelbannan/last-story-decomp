// Event::Sequence: atn::Task and Event::Node (+0x48) are its bases in the RTTI (0x80794408).
#pragma once
#ifndef EVENT_SEQUENCE_H
#define EVENT_SEQUENCE_H

#include "Event/Actor.h"
#include "Event/AnimationData.h"
#include "Event/CameraData.h"
#include "Event/DummyData.h"
#include "Event/EffectData.h"
#include "Event/ModelData.h"
#include "Event/MotionData.h"
#include "Event/MovieData.h"
#include "Event/Node.h"
#include "Event/PoseData.h"
#include "Event/StringData.h"
#include "GameMessage.h"
#include "atn/SoundHandle.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_string.h"
#include "boost/shared_ptr.h"
#include "std/vector.h"

class GameMessageWindow;

namespace Event {

class DialogHead;

class Cut : public Node {
public:
    Sequence* mSequence;  // +0x08
    int mUnk0C;           // +0x0C
    int mUnk10;           // +0x10, how the event can be skipped, 1 to 3 (0x8036AB50)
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
    Sequence* mSequence;   // +0x0C: set at the end of the constructor of Sequence (0x805436FC)
};

// The members follow the constructor 0x8053D0F8 and the destructor; sizeof 0x2C0.
class Sequence : public atn::Task, public Node {
public:
    // Point of a path, sizeof 0x10.
    struct Point {
        atn::Vector3 mPosition;  // +0x00
        int mUnk0C;              // +0x0C
    };
    // Element of +0x154, sizeof 0x84. The members follow the destructor (0x8053DE6C); the name is not known.
    struct Unk154 {
        int mUnk00[2];        // +0x00
        std::string mUnk08;   // +0x08
        int mUnk14;           // +0x14
        int mUnk18;           // +0x18
        std::string mUnk1C;   // +0x1C
        std::vector<Point> mUnk28;  // +0x28
        int mUnk34[8];        // +0x34
        std::vector<int> mUnk54;  // +0x54
        std::vector<int> mUnk60;  // +0x60
        std::vector<int> mUnk6C;  // +0x6C
        std::vector<int> mUnk78;  // +0x78

        int GetUnk14() const { return mUnk14; }
    };
    // Element of +0x184, sizeof 0x24. The members follow the destructor (0x8053E58C); the name is not known.
    struct Unk184 {
        int mUnk00;               // +0x00
        std::vector<int> mUnk04;  // +0x04
        int mUnk10;               // +0x10
        std::vector<int> mUnk14;  // +0x14
        int mUnk20;               // +0x20
    };

    struct Unk298;  // sizeof 8
    struct Unk29C;  // data of a loaded file

    // sizeof 0x24 (0x8053D488). The name is not known.
    struct Unk1F0 {
        Unk1F0()
            : mUnk00(0), mUnk04(0.0f), mUnk08(0.0f), mUnk0C(0.5f), mUnk10(0.0f), mUnk14(0), mUnk18(0), mUnk1C(-1),
              mUnk20(0) {}

        int mUnk00;    // +0x00
        float mUnk04;  // +0x04
        float mUnk08;  // +0x08
        float mUnk0C;  // +0x0C
        float mUnk10;  // +0x10
        int mUnk14;    // +0x14
        int mUnk18;    // +0x18
        int mUnk1C;    // +0x1C
        int mUnk20;    // +0x20
    };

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
    DataManager<Actor>& fn_80551D24() { return mActors; }  // weak at 0x80551D24
    float fn_80541CF4(float angle) const { return angle + mUnkB4; }  // weak at 0x80541CF4: into the world
    atn::SoundHandle* GetEnvSound(unsigned int index) { return index <= 3 ? &mEnvSounds[index] : 0; }

    int mUnk50;                                  // +0x050
    int mUnk54;                                  // +0x054: 0
    unsigned short mUnk58;                       // +0x058: 0
    unsigned char mUnk5A[2];                     // +0x05A: 0
    std::vector<int> mUnk5C;                     // +0x05C: numbers or pointers
    std::string mUnk68;                          // +0x068
    char mUnk74[0x20];                           // +0x074: a name, the constructor copies the string 0x8075E148
    int mUnk94;                                  // +0x094: 0
    unsigned int mUnk98Rest0 : 3;                // +0x098: flag bits
    unsigned int mUnk98Bit28 : 1;                // starts as 1
    unsigned int mUnk98Bit27 : 1;                // starts as 1
    unsigned int mUnk98Rest3 : 2;
    unsigned int mUnk98Bit24 : 1;
    unsigned int mUnk98Bit23 : 1;                // the speaking actor is taken from mDialogHead
    unsigned int mUnk98Bit22 : 1;
    unsigned int mUnk98Rest1 : 3;
    unsigned int mUnk98Bit18 : 1;                // cleared while ActionCheck waits
    unsigned int mUnk98Rest2 : 18;
    atn::Vector3 mUnk9C;                         // +0x09C: subtracted from positions of the event data
    atn::Vector3 mUnkA8;                         // +0x0A8: added after the rotation
    float mUnkB4;                                // +0x0B4: rotation about Y
    std::vector<boost::shared_ptr<Cut> > mCuts;  // +0x0B8
    DataManager<MotionData> mMotions;            // +0x0C4
    DataManager<AnimationData> mAnimations;        // +0x0D4
    DataManager<EffectData> mEffects;            // +0x0E4
    DataManager<ModelData> mModels;              // +0x0F4
    DataManager<DummyData> mDummies;             // +0x104
    DataManager<StringData> mSounds;               // +0x114: names of sounds
    DataManager<CameraData> mCameras;            // +0x124
    DataManager<PoseData> mPoses;                // +0x134
    DataManager<MovieData> mMovies;                // +0x144
    DataManager<Unk154> mUnk154;                 // +0x154
    DataManager<Actor> mActors;                    // +0x164
    atn::SoundHandle mEnvSounds[4];              // +0x174
    std::vector<Unk184> mUnk184;                 // +0x184
    int mUnk190;                                 // +0x190: number of the event
    int mUnk194;                                 // +0x194
    float mUnk198;                               // +0x198: current frame
    int mUnk19C;                                 // +0x19C
    int mCurrentCutIndex;                        // +0x1A0
    int mUnk1A4;                                 // +0x1A4: -1
    int mUnk1A8;                                 // +0x1A8: 0
    int mUnk1AC;                                 // +0x1AC
    int mUnk1B0;                                 // +0x1B0
    int mUnk1B4;                                 // +0x1B4
    int mUnk1B8;                                 // +0x1B8
    int mUnk1BC;                                 // +0x1BC: 0
    int mUnk1C0;                                 // +0x1C0: 0
    atn::LH_Binary mUnk1C4;                      // +0x1C4
    int mUnk1CC;                                 // +0x1CC: 0
    int mUnk1D0;                                 // +0x1D0: 0
    GameMessageTable mMessages;                      // +0x1D4
    GameMessageWindow* mMessageWindow;           // +0x1EC
    Unk1F0 mUnk1F0[4];                           // +0x1F0
    DialogHead* mDialogHead;                     // +0x280
    int mUnk284;                                 // +0x284: 0
    int mUnk288;                                 // +0x288: 0
    int mUnk28C;                                 // +0x28C: 0
    int mUnk290;                                 // +0x290: 0
    int mUnk294;                                 // +0x294: number of elements of 8 bytes, made with 4 (0x8053E65C)
    Unk298* mUnk298;                             // +0x298: the elements, freed with delete[]
    Unk29C* mUnk29C;                             // +0x29C: freed by 0x80470528
    atn::static_string<32, char> mUnk2A0;        // +0x2A0
};

}  // namespace Event

// Methods of Sequence that are still named after their address.
extern "C" atn::Vector3 fn_80541BDC(const Event::Sequence* sequence, const atn::Vector3& position);
extern "C" atn::Vector3 fn_80541C98(const Event::Sequence* sequence, const atn::Vector3& direction);

#endif  // EVENT_SEQUENCE_H
