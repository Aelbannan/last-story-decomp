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
#include "Unk8048A264.h"
#include "atn/SoundHandle.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_string.h"
#include "boost/shared_ptr.h"
#include "std/vector.h"

class GameMessageWindow;

namespace Event {

class DialogHead;

class Channel;

class Cut : public Node {
public:
    // Turns off parts of the automatic light (0x8048F9B0). The name is descriptive.
    struct AutoLightFixOff {
        AutoLightFixOff(unsigned char a, unsigned char b, unsigned char c, unsigned char d)
            : mUnk00(a), mUnk01(b), mUnk02(c), mUnk03(d) {}

        unsigned char mUnk00;  // +0x00: the first three belong to the first light
        unsigned char mUnk01;  // +0x01
        unsigned char mUnk02;  // +0x02
        unsigned char mUnk03;  // +0x03: ambient light
    };
    const AutoLightFixOff& fn_8048FC30() const { return mAutoLightFixOff; }  // 0x8048FC30

    Sequence* mSequence;     // +0x08
    int mUnk0C;              // +0x0C
    int mUnk10;              // +0x10: 0 to 3, what a skip does (0x8047FCC0)
    int mUnk14;              // +0x14: hides the black mask (0x804814F8)
    unsigned char mUnk18[0x14];  // +0x18
    int mUnk2C;              // +0x2C: length in frames
    unsigned char mUnk30[0xC];                           // +0x30
    std::vector<boost::shared_ptr<Channel> > mChannels;  // +0x3C
    AutoLightFixOff mAutoLightFixOff;                    // +0x48

    int GetChannelCount() const { return mChannels.size(); }
    Channel* GetChannel(int index) const { return HasChannel(index) ? mChannels[index].get() : 0; }
    bool HasChannel(int index) const { return index >= 0 && index < (int)mChannels.size(); }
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

    const T* Find(int id) const {
        for (int i = 0; i < (int)mData.size(); i++) {
            const T* data = &mData[i];
            if (id == data->GetUnk14()) {
                return data;
            }
        }
        return 0;
    }

    int GetCount() const { return mData.size(); }
    T& operator[](int index) { return mData[index]; }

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
    // Element of +0x184, sizeof 0x24. The name is not known.
    struct Unk184 {
        int mId;             // +0x00
        Unk8048A264 mCurve;  // +0x04
    };

    // Map of the event, sizeof 4.
    struct MapNo {
        unsigned short mId;    // +0x00
        unsigned char mType;   // +0x02
        unsigned char mSub;    // +0x03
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

    MapNo GetMapNo() const { return mUnk58; }
    int GetState() const { return mUnk194; }  // inlined; the name is descriptive
    int fn_8047E5D4() const { return mUnk190; }  // 0x8047E5D4
    bool fn_8047F400() const { return GetState() == 13 || GetState() == 14; }  // 0x8047F400: has it ended

    // Inlined in 0x80487C3C; the name is descriptive.
    bool IsState11Or12() const { return GetState() == 11 || GetState() == 12; }

    // Inlined in 0x8047EA34; null outside of the list.
    // The first cut of a sequence that may be missing. Inlined in 0x8047BFF4, 0x8048871C and 0x80488B5C; the name is
    // descriptive.
    static Cut* GetFirstCut(Sequence* sequence) { return sequence != 0 ? sequence->FindCut(sequence->mUnk94) : 0; }
    Cut* GetCut(int index) {
        return 0 <= index && index < (int)mCuts.size() ? mCuts[index].get() : 0;
    }
    Cut* FindCut(int id) const {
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
    MapNo mUnk58;                                // +0x058: 0
    std::vector<int> mUnk5C;                     // +0x05C: pairs of numbers of town blocks (0x804805F0)
    std::string mUnk68;                          // +0x068
    char mUnk74[0x20];                           // +0x074: a name, the constructor copies the string 0x8075E148
    int mUnk94;                                  // +0x094: 0
    unsigned int mUnk98Rest0 : 2;                // +0x098: flag bits
    unsigned int mUnk98Bit29 : 1;                // 0x8054FAD8 has to be called (0x80487C3C)
    unsigned int mUnk98Bit28 : 1;                // starts as 1
    unsigned int mUnk98Bit27 : 1;                // starts as 1
    unsigned int mUnk98Rest3 : 2;
    unsigned int mUnk98Bit24 : 1;
    unsigned int mUnk98Bit23 : 1;                // the speaking actor is taken from mDialogHead
    unsigned int mUnk98Bit22 : 1;
    unsigned int mUnk98Rest1 : 3;
    unsigned int mUnk98Bit18 : 1;                // cleared while ActionCheck waits
    unsigned int mUnk98Bit17 : 1;                // the sounds are prepared (0x8047EA34)
    unsigned int mUnk98Rest2 : 17;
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
