#ifndef GMK_SPARKCUBE_H
#define GMK_SPARKCUBE_H

#include "GimmickCommon.h"
#include "atn/ColliObject.h"
#include "atn/EfpFile.h"
#include "atn/Model.h"
#include "atn/SimpleArray.h"
#include "gmk/ModelAnimeRow.h"

namespace gmk {

// Names of members and nested types: a word of the csv file or of the debug menu is real, every other one is descriptive.
// The same is true for the functions, apart from those that the RSO names.
class SparkCube : public GimmickCommon {
public:
    static SparkCube* SetTask(atn::Task* parent, int id, int no);  // 0x80426108
    SparkCube(atn::Task* parent, int id, int no);                  // 0x8042618C

    virtual ~SparkCube();                                          // 0x80426260
    virtual bool Query();                                          // 0x80426344
    virtual void LoopExecute();                                    // 0x804265E8
    virtual void Draw();                                           // 0x80426878
    virtual bool Slot5();                                          // 0x8042693C
    virtual void Slot6();                                          // 0x804269E0
    virtual void Slot8();                                          // 0x804264A0
    virtual atn::Model* GetCurrentModel();                         // 0x80427520
    virtual int ScriptTrigger(ScriptParam* param);                 // 0x80426CF8
    virtual int Slot15(GimmickDamageParam* param);                 // 0x804273A4
    virtual const atn::ColliBase* Slot18() const;                        // 0x80427568
    virtual atn::Vector3 Slot19() const;                           // 0x80427570
    virtual float Slot20() const;                                  // 0x8042758C
    virtual int Slot21() const;                                    // 0x804275BC
    virtual bool Slot22();                                         // 0x80427550
    virtual void Slot25(atn::MindowsFolder* folder);               // 0x804275D0
    virtual void Slot26(int state);                                // 0x804274C8

    // Public: mStateFrame is cleared by the code at 0x80352E44.
    atn::Model mModel;                             // +0x0F4
    atn::Model mModelSpark;                        // +0x4C4
    int mHasSparkModel;                            // +0x894
    atn::ColliObject mColli;                       // +0x898
    float mStateFrame;                             // +0x920
    float mStateTime;                              // +0x924
    atn::EfpFile mEfp[5];                          // +0x928
    float mStateChangeFrame[5];                    // +0x964, csv STATE_CHANGE_FRAME
    float mStateChangeFrameRand[5];                // +0x978, csv STATE_CHANGE_FRAME
    int mSkillId;                                  // +0x98C
    atn::SimpleArray<MaterialAlphaRow> mMatAlpha;  // +0x990
    int mIsHidden;                                 // +0x998
};

} // namespace gmk

#endif // GMK_SPARKCUBE_H
