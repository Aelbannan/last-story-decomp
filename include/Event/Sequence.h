// Event::Sequence: atn::Task and Event::Node (+0x48) are its bases in the RTTI (0x80794408).
#pragma once
#ifndef EVENT_SEQUENCE_H
#define EVENT_SEQUENCE_H

#include "boost/shared_ptr.h"

#include "Event/CommonData.h"

#include "Event/Action.h"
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
#include "Unk80081DC8.h"
#include "atn/LoadMotionSet.h"
#include "atn/SimpleArray.h"
#include "atn/SoundHandle.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_string.h"
#include "std/basic_string.h"
#include "std/vector.h"

class GameMessageWindow;
struct GameMessage;

namespace Event {

class Actor;
class Dialog;
class Label;

class Section;

// sizeof 0x4C.
class Cut : public Node {
public:
    Cut(Sequence* sequence, int id);  // 0x8053AFBC
    int fn_8053B02C() const;               // number of the next cut, -1 if there is none
    Label* fn_8053B034(int id);            // adds a label, -1 takes the next free number
    Section* fn_8053B82C(int type);        // adds a section
    const char* fn_8053C128(int type) const;  // name of a kind of skipping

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

    int GetUnk2C() const { return mUnk2C; }
    // Inlined twice in 0x8022354C, the name is descriptive.
    const char* GetSkipName() const { return fn_8053C128(mUnk10); }
    int fn_80221E00() const { return mUnk0C; }  // weak at 0x80221E00
    int GetLabelCount() const { return mLabels.size(); }
    Label* GetLabel(int index) const { return HasLabel(index) ? mLabels[index].get() : 0; }
    bool HasLabel(int index) const { return index >= 0 && index < (int)mLabels.size(); }
    int GetSectionCount() const { return mSections.size(); }
    Section* GetSection(int index) const { return HasSection(index) ? mSections[index].get() : 0; }
    bool HasSection(int index) const { return index >= 0 && index < (int)mSections.size(); }
};

// Named place of a Cut, sizeof 0x14 (0x8053C6A8).
class Label : public Node {
public:
    Label(Cut* cut, int id);  // 0x8053C6A8

    Cut* mCut;   // +0x08
    int mUnk0C;  // +0x0C
    int mUnk10;  // +0x10
};

// The resources of one kind in a sequence, sizeof 0x10. The class name is in LastWorld_tools.rso.
template <typename T>
class DataManager {
public:
    DataManager() : mSequence(0) {}

    // Inlined at 0x80576F74.
    T* Add(const char* name, int id);
    void SetSequence(Sequence* sequence);
    // Inlined in 0x8053F81C, 0x805406C0 and 0x80540120; the names are descriptive.
    void Load() {
        for (int i = 0; i < (int)mData.size(); i++) {
            mData[i].load();
        }
    }
    void Release() {
        for (int i = 0; i < (int)mData.size(); i++) {
            mData[i].release();
        }
    }
    int Check() const {
        for (int i = 0; i < (int)mData.size(); i++) {
            if (!mData[i].check()) {
                return 0;
            }
        }
        return 1;
    }
    T* Find(int id);

    const T* Find(int id) const;

    // Not in the game, see Sequence::ReserveData.
    void Reserve(int count) { mData.reserve(count); }
    void Resize(int count);  // not in the game, see Sequence::ResizePaths
    int GetCount() const { return mData.size(); }
    T& operator[](int index) { return mData[index]; }

private:
    std::vector<T> mData;  // +0x00
    Sequence* mSequence;   // +0x0C: set at the end of the constructor of Sequence (0x805436FC)
};

template <typename T>
T* DataManager<T>::Find(int id) {
    for (int i = 0; i < (int)mData.size(); i++) {
        if (id == mData[i].GetUnk14()) {
            return &mData[i];
        }
    }
    return 0;
}

template <typename T>
const T* DataManager<T>::Find(int id) const {
    for (int i = 0; i < (int)mData.size(); i++) {
        if (id == mData[i].GetUnk14()) {
            return &mData[i];
        }
    }
    return 0;
}

// These are outside of the class: SetSequence and Add are at the end of Sequence.cpp in reversed order (0x8054310C to
// 0x805436FC), Find is the last function of ActionActor.cpp (0x8055A404) and the const one of DebugInfo.cpp (0x802249EC).
template <typename T>
T* DataManager<T>::Add(const char* name, int id) {
    mData.push_back(T(mSequence, name, id));
    return &mData.back();
}

template <typename T>
void DataManager<T>::Resize(int count) {
    mData.resize(count);
}

template <typename T>
void DataManager<T>::SetSequence(Sequence* sequence) {
    mSequence = sequence;
}

// The members follow the constructor 0x8053D0F8 and the destructor; sizeof 0x2C8.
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
            return atn::constant::VEC3_ZERO;
        }

        void Clear() {  // 0x8048A290
            mPoints.clear();
            mLength = 0.0f;
            mLengths.clear();
            mSegmentCount = 0;
        }

        // Adds a point and makes the curve again. Inlined in 0x8057C478, the name is descriptive.
        void AddPoint(const atn::Vector3& point) {
            mPoints.push_back(point);
            std::vector<atn::Vector3> points;
            for (int i = 0; i < (int)mPoints.size(); i++) {
                points.push_back(mPoints[i]);
            }
            const atn::Vector3* data = &points[0];
            SetPoints(data, points.size());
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
            float rate = 0.0f;
            last = GetSegmentPoint(segment, rate);
            for (int i = 0; i < 64; i++) {
                rate = (i + 1) / 64.0f;
                point = GetSegmentPoint(segment, rate);
                length += point.GetDistance(last);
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
                    float segmentRate = length == 0.0f ? 0.0f : length / mLengths[i];
                    return GetSegmentPoint(i, segmentRate);
                }
                length -= mLengths[i];
            }
            return atn::constant::VEC3_ZERO;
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
        MapNo() : mId(0), mType(0), mSub(0) {}  // 0x8053D3FC
        MapNo(unsigned short id, unsigned char type, unsigned char sub) : mId(id), mType(type), mSub(sub) {}

        unsigned short mId;    // +0x00
        unsigned char mType;   // +0x02
        unsigned char mSub;    // +0x03
    };

    // Effect that goes on after its action, sizeof 8. The class name is in LastWorld_tools.rso.
    struct ContinueEffectData {
        int mEffectId;  // +0x00
        int mGroup;     // +0x04
    };

    // Text on the screen, sizeof 0x24. The class name is in LastWorld_tools.rso.
    struct Text {
        void Clear() {  // 0x8053D488
            mMessage = 0;
            mStart = mLength = mY = 0.0f;
            mX = 0.5f;
            mUnk14 = 0;
            mAlign = 0;
            mColor = 0xFFFFFFFF;
            mFlags = 0;
        }

        const GameMessage* mMessage;  // +0x00
        float mStart;           // +0x04: frames
        float mLength;          // +0x08
        float mX;               // +0x0C: part of the screen
        float mY;               // +0x10
        int mUnk14;             // +0x14: if it and mAlign are 0, the text depends on SetConfig +0x78
        int mAlign;             // +0x18: 0 centre, 1 left, 2 right
        unsigned int mColor;    // +0x1C
        unsigned int mFlags;    // +0x20: 1 outline, 2 shadow, 0x01000000 stays, 0x02000000 does not fade in
    };

    // Jump that the next update makes. The class name is in LastWorld_tools.rso, the members are descriptive.
    struct Transition {
        int mType;   // +0x00: 0 none, 1 and 2
        int mCut;    // +0x04
        int mFrame;  // +0x08
    };

    // The names are those of GetStateName.
    enum State {
        STATE_ERROR = 0,
        STATE_CREATED = 1,
        STATE_LOADING_XML = 2,
        STATE_LOADING_BIN = 3,
        STATE_LOADED = 4,
        STATE_UNPREPARED = 5,
        STATE_PREPARING = 6,
        STATE_STOP = 7,
        STATE_READY = 8,
        STATE_PLAY = 9,
        STATE_PLAYING = 10,
        STATE_PAUSE = 11,
        STATE_PAUSED = 12,
        STATE_FINISH = 13,
        STATE_FINISHED = 14
    };

    // Kinds of resources, in the order of the members. Not proven, see ReserveData.
    enum DataKind {
        DATA_MOTION,
        DATA_ANIMATION,
        DATA_EFFECT,
        DATA_MODEL,
        DATA_DUMMY,
        DATA_SOUND,
        DATA_CAMERA,
        DATA_POSE,
        DATA_MOVIE,
        DATA_PATH,
        DATA_ACTOR
    };

    Sequence(atn::Task* parent);  // 0x8053D0F8
    virtual ~Sequence();          // 0x8053E6E4
    virtual bool Query();         // 0x8053E8C4
    virtual void LoopExecute();   // 0x8053F114
    virtual void Draw();          // 0x8053F4F4

    static Sequence* SetTask(atn::Task* parent);  // 0x8053E870

    // Names with an address are unknown.
    void SetState(int state);               // 0x8053E8CC
    void fn_8053E8D4();                     // 0x8053E8D4: prepares the game for the start of the event
    void fn_8053ED50();                     // 0x8053ED50: takes that back
    void fn_8053EF74();                     // 0x8053EF74: lets the actors and the other characters go on
    void fn_8053F1B8();                     // 0x8053F1B8: updates the state
    void fn_8053F6F0();                     // 0x8053F6F0: begins to load the resources
    void fn_8053F81C();                     // 0x8053F81C: requests them
    int IsPrepareComplete();                // 0x80540120: are all of them ready
    void fn_80540668(int keepActors);       // 0x80540668: releases them in the next Draw
    void fn_805406A4();                     // 0x805406A4: keeps the actors
    void fn_805406C0(int deleteTasks);      // 0x805406C0: releases the resources
    Cut* AddCut();                          // 0x80540A0C
    void ReserveData(DataKind kind, int count);  // removed by the linker: asks for the memory of the resources
    int GetCutIndex(const Cut* cut) const;  // 0x8054119C: -1 if it is not in the list
    // Goes to the last frame of the current cut. Inlined in 0x8047FCC0 and 0x80489C98, the name is descriptive.
    void SkipCurrentCut() {
        Cut* cut = GetCurrentCut();
        if (cut != 0) {
            fn_80541538(GetCutIndex(cut), cut->mUnk2C);
        }
    }
    Cut* fn_805411E0() const;               // 0x805411E0: the current cut
    Cut* GetCurrentCut();                   // 0x80541214: the same again
    void SetCurrentCutIndex(int cut);       // 0x80541248
    Label* FindLabel(int id) const;         // 0x805412AC
    void fn_80541370(int id);               // 0x80541370: jumps to a label, or to a cut with bit 15
    void JumpToLabel(const Label* label);    // inlined in 0x80541370, the name is descriptive
    void fn_80541524(int cut, int frame);   // 0x80541524
    void fn_80541538(int cut, int frame);   // 0x80541538
    void SetText(int index, const GameMessage* message, int arg2, int align, unsigned int color, unsigned int flags,
                 float start, float length, float x, float y);  // 0x8054154C
    void DrawText(const wchar_t* text, float x, float y, float alpha, int arg4, int align, unsigned int color,
                  unsigned int flags);                      // 0x8054158C
    atn::Vector3 fn_80541BDC(const atn::Vector3& position) const;   // 0x80541BDC: position in the world
    atn::Vector3 fn_80541C98(const atn::Vector3& direction) const;  // 0x80541C98: direction in the world
    float fn_80541CF4(float angle) const;   // 0x80541CF4: angle in the world
    int fn_80541D00(int kind, int id);      // 0x80541D00: has it an actor of a character; 1 npc, 2 enemy, 3 friend
    void fn_80541F1C();                     // 0x80541F1C: marks the actors without a section
    void AddCurve(int id, const BezierCurve& curve);  // 0x80542050
    BezierCurve* FindCurve(int id);                   // 0x80543064
    void SetContinueEffect(unsigned int index, int effectId, int group);  // 0x805430A4
    int GetContinueEffect(unsigned int index, int effectId);              // 0x805430C0: -1 if it has another effect
    void ResizePaths(int count);  // removed by the linker

    // In the file that runs the actions (0x8054E578).
    void Play();                            // 0x8054F9E0: plays
    void Pause();                           // 0x8054FAD8: pauses
    void Stop(int keepActors);              // 0x8054FB14: stops
    void fn_8054FBCC();                     // 0x8054FBCC: lets the kept actors go on
    void fn_8054FBE4(int stopActions);      // 0x8054FBE4: makes the jump of mTransition
    void fn_8054FFE4();                     // 0x8054FFE4: fades of the current cut
    void fn_805501E0(Action* action);       // 0x805501E0: sets the action that stops the time, or null
    void fn_80550258();                     // 0x80550258: runs the actions of the current frame
    void fn_80550A7C();                     // 0x80550A7C: stops the actions of the current frame
    void fn_80550CE4();                     // 0x80550CE4: skips to the end
    int RunWaitingAction();
    // Is the frame one of those between the last update and this one. Inlined in 0x80550258, the name is descriptive.
    bool IsPassed(float frame) const { return frame >= mUnk19C - 0.00001f && frame < mUnk198; }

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
    Cut* GetCut(int index) const {
        return 0 <= index && index < (int)mCuts.size() ? mCuts[index].get() : 0;
    }
    Cut* FindCut(int id) const {
        for (int i = 0; i < (int)mCuts.size(); i++) {
            if (id == mCuts[i]->fn_80221E00()) {
                return mCuts[i].get();
            }
        }
        return 0;
    }
    // The next six are inlined at 0x8057683C and 0x80576BD0.
    void SetUnk68(const char* text) { mUnk68 = text; }
    void SetUnk98Bit22(int on) { mUnk98Bit22 = on != 0; }
    void SetUnk98Bit23(int on) { mUnk98Bit23 = on != 0; }
    void SetUnk98Bit24(int on) { mUnk98Bit24 = on != 0; }
    void SetUnk98Bit27(int on) { mUnk98Bit27 = on != 0; }
    void SetUnk98Bit28(int on) { mUnk98Bit28 = on != 0; }
    bool IsUnk98Bit20() const { return mUnk98Bit20 == 1; }
    int GetUnk98Bit16() const { return mUnk98Bit16; }
    int GetUnk98Bit24() const { return mUnk98Bit24; }
    int GetCutNum() const { return mCuts.size(); }
    unsigned int fn_80575F10() const;                           // 0x80575F10: size of the file, 0 while it is loaded
    const char* fn_80575F70();                                  // 0x80575F70: data of the file
    void fn_80575FD0();                                         // 0x80575FD0: frees the file
    // 0x80576034: reads the file with the name "event2/x.event"; direct also goes to Manager::fn_80480468.
    void Import(const char* name, unsigned long direct);
    std::string GetXmlName(const char* name) const;             // removed by the linker
    void fn_8057625C();                                         // 0x8057625C: sets AutoLightFixOff of all cuts
    void CreateFromBinary(const char* name, unsigned long direct);  // reads the file of the sequence
    bool fn_8057D8C4();                                        // makes the sequence from the loaded file
    // The texts of the state and the kind, names descriptive.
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
    int fn_80116B98() const { return mUnk98Bit18; }  // weak at 0x80116B98
    float GetUnk198() const { return mUnk198; }
    float GetUnkB4() const { return mUnkB4; }
    int GetUnk54() const { return mUnk54; }
    atn::Vector3 GetUnk9C() const { return mUnk9C; }
    atn::Vector3 GetUnkA8() const { return mUnkA8; }
    atn::SoundHandle* GetEnvSound(unsigned int index) { return index <= 3 ? &mEnvSounds[index] : 0; }

    int mUnk50;                                  // +0x050
    int mUnk54;                                  // +0x054: 0
    MapNo mUnk58;                                // +0x058: 0
    std::vector<int> mUnk5C;                     // +0x05C: pairs of numbers of town blocks (0x804805F0)
    std::string mUnk68;                          // +0x068
    char mUnk74[0x20];                           // +0x074: a name, the constructor copies the string 0x8075E148
    int mUnk94;                                  // +0x094: 0
    union {
        struct {
            unsigned int mUnk98Bit31 : 1;        // +0x098: the file is read at once into mFileBuffer
            unsigned int mUnk98Bit30 : 1;        // the resources are requested
            unsigned int mUnk98Bit29 : 1;        // 0x8054FAD8 has to be called (0x80487C3C)
            unsigned int mUnk98Bit28 : 1;        // starts as 1
            unsigned int mUnk98Bit27 : 1;        // starts as 1
            unsigned int mUnk98Bit26 : 1;        // the resources delete their tasks
            unsigned int mUnk98Bit25 : 1;        // the resources are released in the next Draw
            unsigned int mUnk98Bit24 : 1;
            unsigned int mUnk98Bit23 : 1;        // the speaking actor is taken from mDialog
            unsigned int mUnk98Bit22 : 1;
            unsigned int mUnk98Bit21 : 1;        // the resources are requested as soon as the file is loaded
            unsigned int mUnk98Bit20 : 1;        // plays as soon as it is ready
            unsigned int mUnk98Bit19 : 1;        // mUnk29C is being loaded
            unsigned int mUnk98Bit18 : 1;        // cleared while ActionCheck waits
            unsigned int mUnk98Bit17 : 1;        // the sounds are prepared (0x8047EA34)
            unsigned int mUnk98Bit16 : 1;        // the actors are kept at the end
            unsigned int mUnk98Bit15 : 1;        // the kept actors are released in the next Draw
            unsigned int mUnk98Rest : 15;
        };
        unsigned int mUnk98;                     // +0x098: all of them
    };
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
    float mUnk19C;                               // +0x19C
    int mCurrentCutIndex;                        // +0x1A0
    int mUnk1A4;                                 // +0x1A4: -1
    int mUnk1A8;                                 // +0x1A8: 0
    int mUnk1AC;                                 // +0x1AC
    Transition mTransition;                      // +0x1B0
    Actor* mUnk1BC;                              // +0x1BC: 0, actor of the section whose actions run
    Action* mUnk1C0;                             // +0x1C0: 0, action that stops the time (0x805501E0)
    atn::LH_Binary mFile;                        // +0x1C4
    unsigned int mFileSize;                      // +0x1CC: 0
    char* mFileBuffer;                           // +0x1D0: 0
    GameMessageList mMessages;                       // +0x1D4
    GameMessageWindow* mMessageWindow;           // +0x1EC
    Text mTexts[4];                              // +0x1F0
    Dialog* mDialog;                             // +0x280
    int mUnk284;                                 // +0x284: free memory before the resources are loaded
    int mUnk288;                                 // +0x288: memory of the resources
    int mUnk28C;                                 // +0x28C: 0
    int mUnk290;                                 // +0x290: 0
    atn::SimpleArray<ContinueEffectData> mContinueEffects;  // +0x294: 4
    atn::MotionSetRefHolder mUnk29C;             // +0x29C: the file of all resources, /eventpacks
    atn::static_string<32, char> mUnk2A0;        // +0x2A0: name of that file
    atn::D2A_Task* mUnk2C0;                      // +0x2C0: ui_demo_end
    int mUnk2C4;                                 // +0x2C4: frames of the fade after it

    const DataManager<Actor>* fn_80224620() const { return &mActors; }  // weak at 0x80224620
    DataManager<Path>& GetPaths() { return mPaths; }           // inlined in 0x8055A4A0, descriptive
    const DataManager<StringData>& GetSounds() const { return mSounds; }  // inlined in 0x80488E00, descriptive
    DataManager<StringData>& GetSounds() { return mSounds; }  // inlined in 0x8055F690, descriptive
    DataManager<Actor>& fn_80551D24() { return mActors; }  // weak at 0x80551D24
};

// The actor whose section runs the action. Inlined in three behaviors, the name is descriptive.
inline Actor* FindActor(Action* action) {
    Section* section = action->fn_805381A4();
    Sequence* sequence = action->fn_805381CC();
    return sequence->fn_80551D24().Find(section->fn_80224618());
}

}  // namespace Event

#endif  // EVENT_SEQUENCE_H
