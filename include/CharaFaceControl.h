#pragma once
#ifndef CHARAFACECONTROL_H
#define CHARAFACECONTROL_H

#include "atn/SimpleArray.h"
#include "atn/SimpleVector.h"

namespace atn {
class Model;
struct ModelNodeVariation;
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

#endif  // CHARAFACECONTROL_H
