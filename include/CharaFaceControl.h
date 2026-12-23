#pragma once
#ifndef CHARAFACECONTROL_H
#define CHARAFACECONTROL_H

#include "atn/LH_Binary.h"
#include "atn/ModelNodeVariation.h"
#include "atn/SimpleArray.h"
#include "atn/SimpleVector.h"

namespace atn {
class Model;
}  // namespace atn

// sizeof 0x80, constructor 0x8011D24C. Class and nested type names from LastWorld_tools.rso.
class CharaFaceControl {
public:
    // 0x10-byte array element (destructor 0x8011D320).
    struct MotionPart {
        int mUnk00;                    // +0x00, motion id
        float mUnk04;                  // +0x04
        atn::SimpleArray<int> mUnk08;  // +0x08
    };

    // sizeof 0x20 (constructor 0x8011D2E0, destructor 0x8011D394).
    struct MotionSet {
        MotionSet();

        float mUnk00;                         // +0x00
        float mUnk04;                         // +0x04
        float mUnk08;                         // +0x08, current frame, limited by mUnk10
        float mUnk0C;                         // +0x0C, added to mUnk08 on update
        float mUnk10;                         // +0x10
        atn::SimpleArray<MotionPart> mParts;  // +0x14
        unsigned char mUnk1C;                 // +0x1C
        unsigned char mUnk1D;                 // +0x1D, initially 1
        unsigned char mUnk1E;                 // +0x1E, initially 1
        // +0x1F: padding
    };

    CharaFaceControl();
    ~CharaFaceControl() {}

    // The names are in LastWorld_tools.rso, the parameter types too.
    void SetMotion(int motionNo, bool a, bool b, bool c, float d, float e);                              // 0x8011E81C
    void SetMotionParts(const atn::SimpleArray<MotionPart>& parts, bool a, bool b, float c, float d);    // 0x8011EB18
    void StartBlink(float a, float b, float c, float d, float e);                                        // 0x8011EE58
    void SetNodeVariationList(const atn::SimpleVector<atn::ModelNodeVariation>& list) { mUnk44[mUnk5C] = list; }

    atn::Model* mModel;                                  // +0x00
    MotionSet mMotionSets[2];                            // +0x04
    atn::SimpleVector<atn::ModelNodeVariation> mUnk44[2];  // +0x44
    int mUnk5C;                                          // +0x5C, index of the active motion set (0 or 1)
    // +0x60..+0x74 are set together by 0x8011EE58; the constructor sets only +0x60.
    float mUnk60;                                        // +0x60
    float mUnk64;                                        // +0x64
    float mUnk68;                                        // +0x68
    float mUnk6C;                                        // +0x6C
    float mUnk70;                                        // +0x70
    float mUnk74;                                        // +0x74
    unsigned char mUnk78;                                // +0x78
    float mUnk7C;                                        // +0x7C
};

// File with an expression of a face, sizeof 0x1C (allocated in 0x80227D2C). Class and method names from LastWorld_tools.rso.
class CharaFaceData {
public:
    void LoadRequest(const char* name);  // 0x8011EEA0
    int IsLoading();                     // 0x8011EF14, also reads the file

    const atn::SimpleArray<CharaFaceControl::MotionPart>& GetMotionParts() const { return mMotionParts; }
    const atn::SimpleVector<atn::ModelNodeVariation>& GetNodeVariationList() const { return mNodeVariations; }

private:
    atn::LH_Binary mFile;                                             // +0x00
    atn::SimpleArray<CharaFaceControl::MotionPart> mMotionParts;      // +0x08
    atn::SimpleVector<atn::ModelNodeVariation> mNodeVariations;       // +0x10
};

#endif  // CHARAFACECONTROL_H
