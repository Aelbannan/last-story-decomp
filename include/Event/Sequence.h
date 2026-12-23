// Event::Sequence: atn::Task and Event::Node (+0x48) are its bases in the RTTI (0x80794408).
#pragma once
#ifndef EVENT_SEQUENCE_H
#define EVENT_SEQUENCE_H

#include "Event/Action.h"
#include "Event/Actor.h"
#include "Event/AnimationData.h"
#include "Event/CameraData.h"
#include "Event/DummyData.h"
#include "Event/EffectData.h"
#include "Event/ModelData.h"
#include "Event/MotionData.h"
#include "Event/MovieData.h"
#include "Event/Node.h"
#include "Event/Path.h"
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

extern "C" {
extern const atn::Vector3 lbl_807C7030;  // (0, 0, 0)
}

namespace Event {

class DialogHead;
class Label;

class Section;

// sizeof 0x4C (0x8053AFBC).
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
    int mUnk18;              // +0x18
    int mUnk1C;              // +0x1C
    int mUnk20;              // +0x20
    int mUnk24;              // +0x24
    int mUnk28;              // +0x28
    int mUnk2C;              // +0x2C: length in frames
    std::vector<boost::shared_ptr<Label> > mLabels;      // +0x30
    std::vector<boost::shared_ptr<Section> > mSections;  // +0x3C
    AutoLightFixOff mAutoLightFixOff;                    // +0x48: from the actions 0x10, 0x2F, 0x11, 0x12

    int fn_80221E00() const { return mUnk0C; }  // weak at 0x80221E00
    int GetSectionCount() const { return mSections.size(); }
    Section* GetSection(int index) const { return HasSection(index) ? mSections[index].get() : 0; }
    bool HasSection(int index) const { return index >= 0 && index < (int)mSections.size(); }
};

// Named place of a Cut, sizeof 0x14 (0x8053C6A8).
class Label : public Node {
public:
    Cut* mCut;   // +0x08
    int mUnk0C;  // +0x0C
    int mUnk10;  // +0x10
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
    // Inlined at 0x80576F74.
    T* Add(int id, const char* name) {
        mData.push_back(T(mSequence, name, id));
        return &mData.back();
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
    // Curve through points: cubic Bezier segments that share their end points, so 3 * n + 1 points. The class name is
    // in LastWorld_tools.rso; all functions are weak and their names are descriptive. sizeof 0x20.
    class BezierCurve {
    public:
        BezierCurve() { Clear(); }

        int GetCount() const { return mPoints.size(); }  // 0x8048A3A0
        atn::Vector3 GetPoint(int index) const {         // 0x8048A350
            if (index >= 0 && index < (int)mPoints.size()) {
                return mPoints[index];
            }
            return lbl_807C7030;
        }

        void Clear() {  // 0x8048A290
            mPoints.clear();
            mLength = 0.0f;
            mLengths.clear();
            mSegmentCount = 0;
        }

        void SetPoints(const std::vector<atn::Vector3>& points) {  // 0x8048A3A8
            SetPoints(&points[0], points.size());
        }
        void SetPoints(const atn::Vector3* points, int count) {
            Clear();
            mPoints.resize(count);
            for (int i = 0; i < count; i++) {
                mPoints[i] = points[i];
            }
            if (IsValid()) {
                mLength = 0.0f;
                mSegmentCount = (mPoints.size() - 1) / 3;
                mLengths.resize(mSegmentCount);
                for (int i = 0; i < mSegmentCount; i++) {
                    mLengths[i] = GetSegmentLength(i);
                    mLength += mLengths[i];
                }
            }
        }

        bool IsValid() const {
            int count = mPoints.size();
            if (count < 4) {
                return false;
            }
            return (count - 1) % 3 == 0;
        }

        // Point of a segment, rate 0 to 1.
        atn::Vector3 GetSegmentPoint(int segment, float rate) const {
            float rest = 1.0f - rate;
            int index = segment * 3;
            atn::Vector3 point;
            point = mPoints[index] * rest * rest * rest + mPoints[index + 1] * 3.0f * rate * rest * rest +
                   mPoints[index + 2] * 3.0f * rate * rate * rest + mPoints[index + 3] * rate * rate * rate;
            return point;
        }

        float GetSegmentLength(int segment) const {  // 0x8048A968
            float length = 0.0f;
            atn::Vector3 last;
            atn::Vector3 point;
            last = GetSegmentPoint(segment, 0.0f);
            for (int i = 0; i < 64; i++) {
                float rate = (i + 1) * (1.0f / 64.0f);
                point = GetSegmentPoint(segment, rate);
                length += (point - last).fn_8000D3A4();
                last = point;
            }
            return length;
        }

        // Point of the whole curve, rate 0 to 1 (0x8052DADC). Inlined in 0x8048B720.
        atn::Vector3 GetPosition(float rate) const {
            if (rate <= 0.0f) {
                return mPoints[0];
            }
            if (rate >= 1.0f) {
                return mPoints[mPoints.size() - 1];
            }
            float length = mLength * rate;
            for (int i = 0; i < mSegmentCount; i++) {
                if (length <= mLengths[i]) {
                    return GetSegmentPoint(i, length == 0.0f ? 0.0f : length / mLengths[i]);
                }
                length -= mLengths[i];
            }
            return lbl_807C7030;
        }

        // 0x8057C478 adds points to the list itself.
        std::vector<atn::Vector3> mPoints;  // +0x00
        float mLength;                      // +0x0C: of all segments
        std::vector<float> mLengths;        // +0x10: of each segment
        int mSegmentCount;                  // +0x1C
    };
    // Element of +0x184, sizeof 0x24. The name is not known.
    struct Unk184 {
        int mId;             // +0x00
        BezierCurve mCurve;  // +0x04
    };

    // Map of the event, sizeof 4.
    struct MapNo {
        MapNo(unsigned short id, unsigned char type, unsigned char sub) : mId(id), mType(type), mSub(sub) {}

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

    // The first cut of a sequence that may be missing. Inlined in 0x8047BFF4, 0x8048871C and 0x80488B5C; the name is
    // descriptive.
    static Cut* GetFirstCut(Sequence* sequence) { return sequence != 0 ? sequence->FindCut(sequence->mUnk94) : 0; }
    // Inlined in 0x8047EA34; null outside of the list.
    Cut* GetCut(int index) {
        return 0 <= index && index < (int)mCuts.size() ? mCuts[index].get() : 0;
    }
    Cut* FindCut(int id) const {
        for (int i = 0; i < (int)mCuts.size(); i++) {
            Cut* cut = mCuts[i].get();
            if (id == cut->fn_80221E00()) {
                return cut;
            }
        }
        return 0;
    }
    // The next six are inlined at 0x8057683C and 0x80576BD0.
    void SetUnk68(const char* text) { mUnk68 = text; }
    void SetUnk98Bit22(bool on) { mUnk98Bit22 = on; }
    void SetUnk98Bit23(bool on) { mUnk98Bit23 = on; }
    void SetUnk98Bit24(bool on) { mUnk98Bit24 = on; }
    void SetUnk98Bit27(bool on) { mUnk98Bit27 = on; }
    void SetUnk98Bit28(bool on) { mUnk98Bit28 = on; }
    int GetCutNum() const { return mCuts.size(); }
    void fn_8057D5F8(const char* name, unsigned long direct);  // reads the file of the sequence
    bool fn_8057D8C4();                                        // makes the sequence from the loaded file
    // The texts of the state and the kind, names descriptive.
    const char* GetStateName() const {
        switch (mUnk194) {
        case 0:
            return "error";
        case 1:
            return "created";
        case 2:
            return "loading xml";
        case 3:
            return "loading bin";
        case 4:
            return "loaded";
        case 5:
            return "unprepared";
        case 6:
            return "preparing";
        case 7:
            return "stop";
        case 8:
            return "ready";
        case 9:
            return "play";
        case 10:
            return "playing";
        case 11:
            return "pause";
        case 12:
            return "paused";
        case 13:
            return "finish";
        case 14:
            return "finished";
        }
        return 0;
    }
    const char* GetTypeName() const {
        switch (mUnk50) {
        case 1:
            return "main";
        case 2:
            return "background";
        case 3:
            return "in_game";
        }
        return 0;
    }
    DataManager<Actor>* fn_80224620() { return &mActors; }  // weak at 0x80224620
    atn::Vector3 GetUnk9C() const { return mUnk9C; }
    atn::Vector3 GetUnkA8() const { return mUnkA8; }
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
    unsigned int mUnk98Bit31 : 1;                // +0x098: the file is read at once into mFileBuffer
    unsigned int mUnk98Rest0 : 1;
    unsigned int mUnk98Bit29 : 1;                // 0x8054FAD8 has to be called (0x80487C3C)
    unsigned int mUnk98Bit28 : 1;                // starts as 1
    unsigned int mUnk98Bit27 : 1;                // starts as 1
    unsigned int mUnk98Bit26 : 1;                // the resources delete their tasks
    unsigned int mUnk98Rest3 : 1;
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
    DataManager<Path> mPaths;                    // +0x154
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
    atn::LH_Binary mFile;                        // +0x1C4
    unsigned int mFileSize;                      // +0x1CC: 0
    char* mFileBuffer;                           // +0x1D0: 0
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
