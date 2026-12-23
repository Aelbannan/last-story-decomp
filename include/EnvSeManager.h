#pragma once
#ifndef ENVSEMANAGER_H
#define ENVSEMANAGER_H

#include "atn/LH_Binary.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SimpleArray.h"
#include "atn/SoundHandle.h"
#include "atn/Task.h"
#include "atn/Vector3.h"

class EnvSeBase;

namespace atn {
class Bgm;
class Csv;
}

// One sound of the csv file, sizeof 0x58 (constructor inlined in 0x8035FCB4). The names
// EnvSeParam and ENVSE_TYPE are in the RSO; that they name these types is inferred.
struct EnvSeParam {
    // Set by the constructors of the classes and used as index into the names "Point", "Line", "Sphere",
    // "Box", "Global" and "Area" (0x8074B658).
    enum ENVSE_TYPE {
        ENV_SE_TYPE_POINT = 0,
        ENV_SE_TYPE_LINE = 1,
        ENV_SE_TYPE_SPHERE = 2,
        ENV_SE_TYPE_BOX = 3,
        ENV_SE_TYPE_GLOBAL = 4,
        ENV_SE_TYPE_AREA = 5,
        ENV_SE_TYPE_NONE = 6
    };

    void Load(atn::Csv* csv);  // 0x80360B40, name descriptive

    int mType;               // +0x00, ENVSE_TYPE
    char mName[0x20];        // +0x04
    unsigned int mSoundId;   // +0x24, looked up from mName (0x80049B74)
    float mVolume;           // +0x28, "Volume"
    atn::Vector3 mPosition;  // +0x2C, "Position"; where the sound is heard, updated by the line, sphere and box
    float mDistance;         // +0x38, "Distance"; the sound plays inside this radius (0x803610C4)
    float mLpf;              // +0x3C, "LPF"
    int mUnk40;              // +0x40, 1: not played during events, uses the GameVoice (0x8036105C, 0x80360308)
    int mUseFlag;            // +0x44, the sound depends on the game flag below (0x80360F60)
    int mFlagIsGlobal;       // +0x48, 1: GameTask::GetGlobalFlag, otherwise GetLocalFlag
    int mFlagIndex;          // +0x4C
    int mFlagValue;          // +0x50, value the flag must have
    atn::SoundHandle mSound;  // +0x54
};

// "EnvSeArea" entry of the csv file: a box with its own music, sizeof 0xA8 (constructor 0x8035FDE4, destructor
// 0x8035E2A0, loaded by 0x80362FA4). It has no RTTI; the name is the tag in the file.
struct EnvSeArea {
    int mId;                          // +0x00
    int mUnk04;                       // +0x04
    EnvSeParam mParam;                // +0x08, mType is ENV_SE_TYPE_AREA
    atn::Vector3 mSize;               // +0x60, half size of the box
    atn::Matrix3x4 mMatrix;           // +0x6C, rotation about y and centre of the box
    int mReverbParamId;               // +0x9C, "ReverbParamId"
    float mUnkA0;                     // +0xA0, 1.0f
    atn::MindowsScopePtr mMindows;    // +0xA4
};

// End points of a line: two indices into EnvSeManager::mSounds (0x80361DF4). The name is in
// the RSO; that it names this type is inferred.
struct EnvSeConnection {
    EnvSeConnection() : mStart(0), mEnd(0) {}

    int mStart;  // +0x00
    int mEnd;    // +0x04
};

// State of the area music, three copies (0x8035FF94 fills the last one). sizeof 0x40.
struct EnvSeMusic {
    char mName[0x20];       // +0x00
    unsigned int mSoundId;  // +0x20
    float mVolume;          // +0x24
    float mLpf;             // +0x28
    int mUnk2C;             // +0x2C
    int mReverbParamId;     // +0x30
    float mUnk34;           // +0x34, copy of EnvSeArea::mUnkA0
    int mUnk38;             // +0x38, third argument of 0x8035FF94
    int mUnk3C;             // +0x3C, fourth argument of 0x8035FF94
};

// Environment sounds, sizeof 0x1B0 (0x8035DF48). Primary vtable 0x80789CB8.
class EnvSeManager : public atn::Task {
public:
    // Element of mSounds, sizeof 0x5C (0x8035FCB4). The name is in the RSO; that it names this type is inferred.
    struct EnvSe {
        EnvSeBase* mTask;   // +0x00
        EnvSeParam mParam;  // +0x04
    };

    explicit EnvSeManager(atn::Task* parent);  // 0x8035DFB8
    virtual ~EnvSeManager();                   // slot 0 0x8035E314
    virtual bool Query();                      // slot 1 0x8035E524
    virtual void LoopExecute();                // slot 2 0x8035E550
    virtual void Draw();                       // slot 3 0x8035E5B8

    static EnvSeManager* SetTask(atn::Task* parent);  // 0x8035DF48, creates instance_ when needed
    bool IsLoading();                                 // 0x8035E730, name descriptive; also parses the file
    EnvSeBase* FindPoint(int number);                  // 0x8035FF44, name descriptive: counts only the points
    void SetMusic(int areaId, int arg1, int arg2);   // 0x8035FF94, name descriptive
    int Play(int index);                              // 0x80360230, name descriptive
    void Stop(int index, int fadeFrames);             // 0x80360504, name descriptive
    void UpdatePosition(int index);                   // 0x8036055C, name descriptive
    void UpdateSound(int index);                      // 0x80360574, name descriptive
    void fn_803605EC(float volume, int frame);        // 0x803605EC, sets mUnk188 and mUnk184
    void fn_80360848(int clear, unsigned int bits, int frame);  // 0x80360848, changes mUnk080 and stops or starts the music

    // Inlined in 0x8036E494 and 0x8036E624; the name is descriptive.
    void SetUnk06C(int a) {
        mUnk070 = mUnk06C;
        mUnk06C = a;
    }

    // Inlined in 0x8037CB38; the names are descriptive.
    void ReduceVolume(int frame) {
        if (mUnk18C == 0) {
            mUnk18C = 1;
            fn_803605EC(mReduceVolume, frame);
        }
    }
    void RestoreVolume(int frame) {
        if (mUnk18C != 0) {
            mUnk18C = 0;
            fn_803605EC(mUnk188, frame);
        }
    }
    bool IsMusicChanging() const {
        bool changing = false;
        if (mUnk180 == 1 || mUnk180 == 2) {
            changing = true;
        }
        return changing;
    }

    static EnvSeManager* instance_;  // 0x8087F418

    atn::LH_Binary mFile;                         // +0x048, csv file
    int mState;                                   // +0x050, 2: file loading, 3: tasks loading, 4: ready, 5: running
    atn::SimpleArray<EnvSe> mSounds;              // +0x054
    atn::SimpleArray<EnvSeArea> mAreas;           // +0x05C
    atn::SimpleArray<EnvSeConnection> mLines;     // +0x064
    int mUnk06C;                                  // +0x06C
    int mUnk070;                                  // +0x070
    int mUnk074;                                  // +0x074
    int mUnk078;                                  // +0x078, no sound starts while this is set (0x80360EDC)
    int mUnk07C;                                  // +0x07C
    int mUnk080;                                  // +0x080
    int mAreaId;                                  // +0x084, EnvSeArea::mId of the current music
    int mUnk088;                                  // +0x088, previous value of mAreaId
    unsigned char mUnk08C[0x28];                  // +0x08C, two music players of 0x14 bytes, see atn/Bgm.h
    atn::Bgm* mUnk0B4;                            // +0x0B4, one of the two players
    atn::Bgm* mUnk0B8;                            // +0x0B8, the other one
    int mUnk0BC;                                  // +0x0BC, index 0 or 1 of the player in mUnk0B8
    EnvSeMusic mMusic[3];                         // +0x0C0
    int mUnk180;                                  // +0x180, state of the music change
    float mUnk184;                                // +0x184, 1.0f
    float mUnk188;                                // +0x188, 1.0f
    int mUnk18C;                                  // +0x18C
    float mReduceVolume;                          // +0x190, "ReduceVolume"
    atn::SoundHandle mUnk194;                     // +0x194
    int mUnk198;                                  // +0x198
    int mUnk19C;                                  // +0x19C, set when mUnk194 is stopped (0x80360B00)
    int mUnk1A0;                                  // +0x1A0
    int mDebugLevel;                              // +0x1A4, "DebugLevel"; the sounds are drawn from 1 on
    atn::MindowsScopePtr mMindows;                // +0x1A8
    atn::MindowsFolder* mFolder;                  // +0x1AC, folder "EnvSE", parent of the folders of the sounds
};

#endif  // ENVSEMANAGER_H
