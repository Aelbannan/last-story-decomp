#pragma once
#ifndef ATN_EFFSYSTEM_H
#define ATN_EFFSYSTEM_H

#include "MemoryTag.h"
#include "atn/Color.h"
#include "atn/LoadEffect.h"
#include "atn/Matrix3x4.h"
#include "atn/SimpleArray.h"
#include "atn/Vector3.h"
#include "atn/Vector4.h"

#include <std/vector.h>

namespace atn {

class EffFile;
class ModelBase;
class Scene;
class Texture;

// The namespace and these names are in LastWorld_tools.rso: NB_EFF_DIRECTOR, NB_LINK, NB_PTCL, EffTraceInfo (kept in a
// SimpleArray) and EffTraceInfoAllocator. The layouts below leave one candidate for each. It also has NB_EFF and
// NB_EMIT; nothing shows which of them Emitter is, so that name and all other names of types are descriptive.
namespace eff {

// Link at the start of everything that is kept in the lists of the system (0x8023793C, 0x80237C88).
struct NB_LINK {
    NB_LINK() : mPrev(0), mNext(0) {}

    NB_LINK* mPrev;  // +0x00
    NB_LINK* mNext;  // +0x04
};

// Source of a locator of type 3; the real class is unknown.
struct LocatorNode {
    unsigned char mUnk00[8];  // +0x00: unknown
    Matrix3x4 mMatrix;        // +0x08, 0x8022CCE4
};

// What an effect is attached to. sizeof 0x10, copied as a whole at 0x802383D8.
struct Locator {
    enum Type {
        TYPE_NONE = 0,
        TYPE_CAMERA = 1,
        TYPE_NODE = 3,  // a LocatorNode
        TYPE_KEEP = 4,           // leaves the matrix as it is
        TYPE_MATRIX = 5,
        TYPE_POSITION = 6
    };

    Locator() : mType(TYPE_NONE), mSource(0), mFlags(0), mLife(-1) {}
    Locator(unsigned int type, const void* source, unsigned int flags, int life)
        : mType(type), mSource(source), mFlags(flags), mLife(life) {}

    unsigned int mType;   // +0x00
    const void* mSource;  // +0x04: a matrix, a position or an object, see mType
    unsigned int mFlags;  // +0x08: 1 position only
    int mLife;            // +0x0C: frames until the locator is dropped, negative for no limit
};

// One point of the trail behind a particle, sizeof 0x14, constructor 0x8022BE8C.
struct EffTraceInfo {
    EffTraceInfo() : mPosition(0.0f, 0.0f, 0.0f), mAngle(0.0f), mSize(1.0f) {}

    void Set(const Vector3& position, float angle, float size) {
        mPosition = position;
        mAngle = angle;
        mSize = size;
    }

    Vector3 mPosition;  // +0x00
    float mAngle;       // +0x0C
    float mSize;        // +0x10
};

// Ring buffer over a piece of the EffTraceInfoAllocator, sizeof 0x10.
struct Trail {
    Trail() : mPoints(0), mCount(0), mStart(0), mCapacity(0) {}

    void Init(EffTraceInfo* points, unsigned int capacity) {
        mPoints = points;
        mCapacity = capacity;
        mStart = 0;
        mCount = 0;
    }
    unsigned int GetCount() const { return mCount; }
    void PopFront() {
        mStart = (mStart + 1) % mCapacity;
        mCount = mCount - 1 > 0 ? mCount - 1 : 0;
    }
    void PushBack(const EffTraceInfo& point) {
        if (mCount == mCapacity) {
            PopFront();
        }
        mPoints[(mStart + mCount) % mCapacity] = point;
        mCount++;
    }
    const EffTraceInfo& operator[](unsigned int index) const { return mPoints[(index + mStart) % mCapacity]; }

    EffTraceInfo* mPoints;     // +0x00
    unsigned int mCount;     // +0x04
    unsigned int mStart;     // +0x08
    unsigned int mCapacity;  // +0x0C
};

// Bits in a std::vector: its destructor is a level of its own in 0x80239AB8. The names are descriptive.
class BitArray {
public:
    void Resize(unsigned int num) { mBits.resize(num); }
    bool Test(size_t i) const { return (mBits[GetIndex(i)] & GetMask(i)) != 0; }
    void Set(size_t i) { mBits[GetIndex(i)] |= GetMask(i); }
    void Reset(size_t i) { mBits[GetIndex(i)] &= ~GetMask(i); }

private:
    static size_t GetIndex(size_t i) { return i / 32; }
    static unsigned long GetMask(size_t i) { return 1 << i % 32; }

    std::vector<unsigned long> mBits;
};

// The points of all trails, cut into pieces of equal length. sizeof 0x1C.
class EffTraceInfoAllocator {
public:
    EffTraceInfoAllocator() : mLength(0), mNum(0) {}  // inlined in 0x80239828

    void Create(unsigned int length, unsigned int num) {
        if (mLength == length && num == mNum) {
            return;
        }
        mLength = length;
        mNum = num;
        mPoints.Create(length * num, MEMORY_TAG_7, "");
        mUsed.Resize(num);
    }
    bool IsUsed(unsigned int i) const { return mUsed.Test(i); }
    void SetUsed(unsigned int i) { mUsed.Set(i); }
    EffTraceInfo* Alloc() {
        for (unsigned int i = 0; i < mNum; i++) {
            if (!IsUsed(i)) {
                SetUsed(i);
                return mPoints.GetData() + i * mLength;
            }
        }
        return 0;
    }
    void Free(EffTraceInfo* points) {
        unsigned int index = (points - mPoints.GetData()) / mLength;
        mUsed.Reset(index);
    }

    unsigned int mLength;              // +0x00: points in a piece
    unsigned int mNum;                 // +0x04: pieces
    SimpleArray<EffTraceInfo> mPoints;   // +0x08
    BitArray mUsed;                     // +0x10: one bit for each piece
};

// sizeof 0x1B8, constructor 0x8022BE1C. The address behind a member names one access.
// Member names without a source in their comment are descriptive.
struct NB_PTCL : NB_LINK {
    enum Flag {
        FLAG_2 = 2,
        FLAG_DEAD = 4,
        FLAG_8 = 8  // a point has to be added to the trail
    };

    NB_PTCL()
        : mTexture(0), mTexture2(0), mDrawFlags(0), mLife(0.0f), mTime(0.0f), mEntry(0), mStartTexFrame(0), mTexFrame(0),
          mTexRect(0.0f, 0.0f, 0.0f, 0.0f), mFlags(0) {}

    union {                     // +0x008: see EffectEntry::mType104
        ModelBase* mModel;
        Texture* mTexture;
    };
    Texture* mTexture2;         // +0x00C: second texture
    unsigned int mDrawFlags;    // +0x010: flags for drawing (0x80230D20)
    float mLife;                // +0x014: frames
    float mTime;                // +0x018: frames since it was made
    const EffectEntry* mEntry;  // +0x01C
    int mStartTexFrame;         // +0x020: random first frame of the texture animation (0x80230848)
    int mTexFrame;              // +0x024: frame of the texture animation
    Vector4 mTexRect;           // +0x028
    Matrix3x4 mMatrix;          // +0x038: the locator without its translation
    Vector3 mStartOffset;       // +0x068: start position relative to the locator
    Vector3 mBasePosition;      // +0x074: position without mMoved
    Vector3 mPosition;          // +0x080
    Vector3 mMoved;             // +0x08C: way covered so far
    Vector3 mVelocity;          // +0x098
    Vector3 mRotation;          // +0x0A4
    Vector3 mScale;             // +0x0B0
    Color mColor;               // +0x0BC
    float mOrbitRadius;         // +0x0CC: distance from the center of the rotation mOrbitRotation
    Vector3 mOrbitRotation;     // +0x0D0
    float mUnkDC;               // +0x0DC: curve 10
    float mUnkE0;               // +0x0E0: curve 11
    Vector3 mRandomScale;       // +0x0E4
    Color mRandomColor;         // +0x0F0
    Vector3 mRandomVelocity;    // +0x100
    unsigned char mUnk10C[8];   // +0x10C: unknown
    Vector3 mRandomPosition;    // +0x114
    Vector3 mRandomRotation;    // +0x120
    float mRandomCC;            // +0x12C
    Vector3 mRandomD0;          // +0x130
    float mPositionRatio[2];    // +0x13C: y / x and z / x of the first value
    float mRotationRatio[2];    // +0x144
    float mScaleRatio[2];       // +0x14C
    float mVelocityRatio[2];    // +0x154
    float mColorRatio[2];       // +0x15C
    unsigned char mUnk164[8];   // +0x164: unknown
    float mRatioD0[2];          // +0x16C
    Vector3 mDirection;         // +0x174: normalized way of the last frame
    float mRollAngle;           // +0x180: turned while it rolls over the ground
    Vector3 mRollAxis;          // +0x184
    unsigned int mFlags;        // +0x190
    EffTraceInfo mPoint;          // +0x194: newest point of the trail
    Trail mTrail;               // +0x1A8
};

class NB_EFF_DIRECTOR;

// One running element of an effect file, sizeof 0xE0, constructor 0x8022BDB4.
// Member names without a source in their comment are descriptive.
struct Emitter : NB_LINK {
    enum Flag {
        FLAG_2 = 2,       // stopped
        FLAG_4 = 4,       // hidden
        FLAG_8 = 8,
        FLAG_10 = 0x10,
        FLAG_80 = 0x80,   // stopped while FLAG_4000 is not set
        FLAG_4000 = 0x4000,  // set by drawing
        FLAG_8000 = 0x8000
    };

    Emitter()
        : mFlags(0), mUnk1A(0), mDelete(0), mTime(0.0f), mFile(0), mKey(0), mGroup(0), mId(0), mKind(0),
          mSub(0), mParam(0), mParticles(0), mNextRadius(0.0f), mRadius(0.0f), mStepScale(1.0f) {}

    // Removes it with the next 0x8022C3F0.
    static void Kill(Emitter* emitter) {
        if (emitter != 0) {
            emitter->mDelete = 1;
        }
    }

    Locator mLocator;           // +0x08
    unsigned short mFlags;      // +0x18
    unsigned char mUnk1A;       // +0x1A: bits 0 to 6 while it still makes particles
    unsigned char mDelete;      // +0x1B
    float mTime;                // +0x1C: frames
    const EffFile* mFile;       // +0x20: PlayEx and the destructor of EffFile pass it on (0x80232AC4, 0x80232ACC)
    const void* mKey;           // +0x24: who started the effect, set by 0x80232B7C
    int mGroup;                 // +0x28
    unsigned int mInfoId;       // +0x2C: set by 0x802346AC
    unsigned int mId;           // +0x30: number of the effect
    int mKind;                  // +0x34: what started the effect: 1 gimmick, 2 character, 3 bullet, 5 skill, 6 camp menu
    int mUnk38;                 // +0x38: compared with the scene that is drawn (0x8022D350)
    Matrix3x4 mMatrix;          // +0x3C
    Matrix3x4 mStartMatrix;     // +0x6C
    Vector3 mPosition;          // +0x9C: in the world
    float mScale;               // +0xA8
    Color mColor;               // +0xAC
    const EffectSub* mSub;      // +0xBC
    const EffectParam* mParam;  // +0xC0
    NB_LINK* mParticles;       // +0xC4
    float mNextRadius;          // +0xC8: radius around mPosition that is being computed
    float mRadius;              // +0xCC: radius of the last frame
    Vector3 mSpeed;             // +0xD0: added to the position every frame
    float mStepScale;           // +0xDC
};

// Running .efp part of an effect, sizeof 0x94, constructor 0x80238148.
// Member names without a source in their comment are descriptive.
struct EfpInstance {
    EfpInstance();   // 0x80238148
    ~EfpInstance();  // 0x802381D8, empty

    int fn_802383D8(NB_EFF_DIRECTOR* director, const Emitter* emitter, int index);  // 0x802383D8: starts it
    void fn_80238560();                                                // 0x80238560: removes it
    void fn_80238218(float step);                                      // 0x80238218: advances it
    void fn_80238588(Vector3* position, float* scale, Color* color);   // 0x80238588: brings the values into the world

    // The name is descriptive.
    void SetKey(const void* key, int group) {
        mKey = key;
        mGroup = group;
    }

    // Fades it out. The name is descriptive.
    void Stop() {
        mUnk14 = 1;
        mUnk18 = 0;
        mUnk1C = 0.1f;
        mUnk20 = 0.0f;
    }

    const EffectSub* mSub;    // +0x00: 0 while it is not used
    const EffectSub* mUnk04;  // +0x04
    unsigned int mId;         // +0x08: number of the effect
    int mIndex;               // +0x0C
    float mTime;              // +0x10
    unsigned char mUnk14;     // +0x14
    int mUnk18;               // +0x18
    float mUnk1C;             // +0x1C
    float mUnk20;             // +0x20
    const EffFile* mFile;     // +0x24
    const void* mKey;         // +0x28
    int mGroup;               // +0x2C
    unsigned int mInfoId;     // +0x30: like Emitter::mInfoId
    unsigned int mFlags;      // +0x34
    Locator mLocator;         // +0x38
    Matrix3x4 mMatrix;        // +0x48
    Vector3 mSpeed;           // +0x78
    float mScale;             // +0x84
    NB_EFF_DIRECTOR* mDirector;  // +0x88
    unsigned char mUnk8C;     // +0x8C
    int mKind;                // +0x90: like Emitter::mKind
};

// All running effects. It is the part of EffectManager at +0x4C and is set up by its constructor (0x80239828).
// Member names without a source in their comment are descriptive.
class NB_EFF_DIRECTOR {
public:
    NB_EFF_DIRECTOR()  // inlined in 0x80239828
        : mEmitterNum(0), mEmitters(0), mFreeEmitters(0), mUsedEmitters(0), mParticleNum(0), mParticles(0),
          mFreeParticles(0), mUnk1C(0), mEfpNum(0), mEfps(0), mUnk28(0), mTime(0.0f), mUsedEmitterNum(0),
          mUsedParticleNum(0), mUnk54(0), mTrailNum(0), mVertexNum(0), mModelNum(0), mUsedLayers(0), mStepCount(0), mKind(0),
          mUnk70(0), mBusy(0), mUnk78(0), mUnk7C(0) {}

    void fn_8022B850(int emitterNum, int particleNum, int efpNum);  // 0x8022B850: creates the lists
    void fn_8022BEAC(unsigned int num);                             // 0x8022BEAC: number of trails
    void fn_8022C2A0();                                             // 0x8022C2A0: frees everything
    void fn_8022D078(float step);                                   // 0x8022D078: advances everything
    void fn_8022D478(int arg1);                                     // 0x8022D478: draws the particles
    int fn_8022DA70(const EffectSub* sub, Emitter* emitter, const EffectParam* param, float time);  // 0x8022DA70
    // 0x8022FAC4: starts element index of an effect, all of them if it is negative.
    int fn_8022FAC4(const EffectSub* sub, int index, unsigned int type, const void* source, const Vector3* position,
                    const Vector3* rotation, float scale, const Color* color, unsigned int flags, int life);
    // 0x80230034: fewer particles far away from the camera.
    void fn_80230034(const Emitter* emitter, const EffectParam* param, const Matrix3x4* matrix, int* time,
                     int* interval, int* num);
    void fn_802301EC(Emitter* emitter, const EffectParam* param, const Matrix3x4* matrix);     // 0x802301EC
    void fn_802328EC(Emitter* emitter, int num);                                               // 0x802328EC
    void fn_80232ACC(const EffFile* file);                                                     // 0x80232ACC
    int fn_80232B98(const void* key, int group) const;                                         // 0x80232B98
    int fn_80232BEC(const void* key, int group, int num);                                      // 0x80232BEC
    int fn_80232D04(const void* key, int group, int stop);                                     // 0x80232D04
    void fn_80232E48();                                                                        // 0x80232E48
    void fn_80232ED4(int arg1);                                                                // 0x80232ED4
    void fn_80232F84(int arg1);                                                                // 0x80232F84
    int fn_80232FF4(const void* key, int group, unsigned int flags);                           // 0x80232FF4
    int fn_802330A4(const void* key, int group, unsigned int flags);                           // 0x802330A4
    void fn_80233158(const void* key, int group, const Color& color);                          // 0x80233158
    void fn_802331B0(const void* key, int group, const Vector3& speed);                        // 0x802331B0
    void fn_80233260(const void* key, int group, float scale);                                 // 0x80233260
    int fn_802346BC(unsigned int arg1) const;                                                  // 0x802346BC
    void fn_802346F0(unsigned int arg1, unsigned int flags);                                   // 0x802346F0
    void fn_80234764(unsigned int arg1, const Vector3& speed);                                 // 0x80234764
    void fn_802347DC(unsigned int arg1, int stop);                                             // 0x802347DC
    void fn_802348E4(unsigned int id, unsigned int flags);                                     // 0x802348E4
    void fn_80234958(unsigned int id, int stop);                                               // 0x80234958
    void fn_802380D4(float step);                                                              // 0x802380D4: advances the .efp parts

    // Gives the points of the trail back. The name is descriptive.
    void InitParticles();
    void FreeTrail(NB_PTCL* particle) {
        if (particle->mTrail.mPoints != 0) {
            mTrails.Free(particle->mTrail.mPoints);
        }
        particle->mTrail.mPoints = 0;
        particle->mTrail.mCapacity = 0;
        particle->mTrail.mStart = 0;
        particle->mTrail.mCount = 0;
    }

    Emitter* GetFirstEmitter() const { return static_cast<Emitter*>(mUsedEmitters); }

    int mEmitterNum;           // +0x00
    Emitter* mEmitters;        // +0x04
    NB_LINK* mFreeEmitters;   // +0x08
    NB_LINK* mUsedEmitters;   // +0x0C
    int mParticleNum;          // +0x10
    NB_PTCL* mParticles;      // +0x14
    NB_LINK* mFreeParticles;  // +0x18
    NB_LINK* mUnk1C;          // +0x1C: the used particles are in the lists of the emitters
    int mEfpNum;               // +0x20
    EfpInstance* mEfps;        // +0x24
    int mUnk28;                // +0x28
    EffTraceInfoAllocator mTrails;         // +0x2C
    float mTime;               // +0x48: 0 to 1, the part of the next frame
    int mUsedEmitterNum;       // +0x4C
    int mUsedParticleNum;      // +0x50
    int mUnk54;                // +0x54
    int mTrailNum;             // +0x58
    int mVertexNum;            // +0x5C
    int mModelNum;             // +0x60
    unsigned int mUsedLayers;  // +0x64: layers that have something to draw
    int mStepCount;            // +0x68: steps so far
    int mKind;                 // +0x6C: for Emitter::mKind, set by EffectManager::SetUnkB8
    int mUnk70;                // +0x70: for Emitter::mUnk38
    volatile int mBusy;        // +0x74: 1 while a function works on the lists of the effects
    int mUnk78;                // +0x78: new emitters get flag 0x20
    int mUnk7C;                // +0x7C: new emitters get flag 0x100
};

void fn_8022C3F0(NB_EFF_DIRECTOR* director);  // 0x8022C3F0: removes what has ended and counts what is left
void fn_802328DC(int steps);                  // 0x802328DC: steps that a new emitter does at once
// The next five set and return what the effects that are started next belong to.
void fn_80232AC4(const EffFile* file);
const void* fn_80232B88();
int fn_80232B90();
void fn_802346AC(unsigned int id);
unsigned int fn_802346B4();

// Places a matrix with a locator (0x8022C9C8). Flag 0x40 takes over the largest scale of a matrix.
void fn_8022C9C8(const Locator* locator, const Matrix3x4* local, Matrix3x4* matrix, Vector3* position,
                 unsigned int flags);

}  // namespace eff
}  // namespace atn

// Lists of the effects. A list is the pointer to its first element.
// Puts num elements of the given size into the second list and clears the first.
void fn_8023793C(atn::eff::NB_LINK** used, atn::eff::NB_LINK** free, atn::eff::NB_LINK* items, int size, int num);
// Adds an element at the front or at the end of a list.
atn::eff::NB_LINK* fn_80237B20(atn::eff::NB_LINK** list, atn::eff::NB_LINK* node, int atEnd);
// Moves the first free element to the end of the first list. With steal it takes the oldest used one if none is free.
atn::eff::NB_LINK* fn_80237B8C(atn::eff::NB_LINK** used, atn::eff::NB_LINK** free, int steal);
// Moves an element from one list to the front of another.
void fn_80237C88(atn::eff::NB_LINK** from, atn::eff::NB_LINK** to, atn::eff::NB_LINK* node);

#endif  // ATN_EFFSYSTEM_H
