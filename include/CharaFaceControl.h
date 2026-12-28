#pragma once
#ifndef CHARAFACECONTROL_H
#define CHARAFACECONTROL_H

#include "atn/LH_Binary.h"
#include "atn/ModelNodeVariation.h"
#include "atn/SimpleArray.h"
#include "atn/SimpleVector.h"

namespace atn {
class Model;
class MotionBuffer;
}  // namespace atn

// sizeof 0x80, constructor 0x8011D24C. Class and nested type names from LastWorld_tools.rso.
class CharaFaceControl {
public:
    // sizeof 0x10 (constructor 0x8011EAF8, destructor 0x8011D320).
    struct MotionPart {
        MotionPart() : mUnk00(-1), mUnk04(0.0f) {}  // 0x8011EAF8

        int mUnk00;                    // +0x00, motion id
        float mUnk04;                  // +0x04, weight, multiplied with the blend rate
        atn::SimpleArray<unsigned int> mUnk08;  // +0x08, CRCs of the node names that it moves, empty for all
    };

    // sizeof 0x20 (constructor 0x8011D2E0, destructor 0x8011D394).
    struct MotionSet {
        MotionSet()
            : mUnk00(0.0f), mUnk04(1.0f), mUnk08(0.0f), mUnk0C(0.1f), mUnk10(1.0f), mUnk1C(false), mUnk1D(true),
              mUnk1E(true) {}

        // Inlined in 0x8011D844 and four other functions; the name is descriptive.
        bool IsPlaying() const { return mParts.size() != 0 && mUnk1C; }

        float mUnk00;                         // +0x00, frame of the motions
        float mUnk04;                         // +0x04, added to mUnk00 on update
        float mUnk08;                         // +0x08, blend rate, limited by mUnk10
        float mUnk0C;                         // +0x0C, added to mUnk08 on update
        float mUnk10;                         // +0x10
        atn::SimpleArray<MotionPart> mParts;  // +0x14
        bool mUnk1C;                          // +0x1C, cleared once mUnk08 is 0
        bool mUnk1D;                          // +0x1D, moves the nodes eye_L and eye_R
        bool mUnk1E;                          // +0x1E, moves the nodes neck and head
        bool mUnk1F;                          // +0x1F, moves the hair; not set by the constructor
    };

    CharaFaceControl();
    ~CharaFaceControl() {}

    void Initialize(atn::Model* model);                         // 0x8011D424, sets mModel and its motion callback
    void fn_8011D844(atn::MotionBuffer* buffers, int count);    // 0x8011D844, motion callback
    // 0x8011E200, a rate below 0 takes the one of the motion set. The second parameter is not used.
    void fn_8011E200(MotionSet& set, const atn::SimpleVector<atn::ModelNodeVariation>& variations, float rate);
    void fn_8011EDE0(int fade);                                 // 0x8011EDE0, ends the motion, at once if fade is 0

    // The names are in LastWorld_tools.rso, the parameter types too.
    void SetMotion(int motionNo, bool eyes, bool neck, bool hair, float maxBlend, float blend);          // 0x8011E81C
    void SetMotionParts(const atn::SimpleArray<MotionPart>& parts, bool eyes, bool neck, float maxBlend, float blend);  // 0x8011EB18
    void StartBlink(float a, float b, float frames, float fadeIn, float fadeOut);                        // 0x8011EE58
    void SetNodeVariationList(const atn::SimpleVector<atn::ModelNodeVariation>& list) { mNodeVariationList[mUnk5C] = list; }

    atn::Model* mModel;                                  // +0x00
    MotionSet mMotionSets[2];                            // +0x04
    atn::SimpleVector<atn::ModelNodeVariation> mNodeVariationList[2];  // +0x44
    int mUnk5C;                                          // +0x5C, index of the active motion set (0 or 1)
    // The time of a blink, set by 0x8011EE58; the constructor sets only +0x60.
    float mUnk60;                                        // +0x60, runs down from mUnk6C, below 0 if there is none
    float mUnk64;                                        // +0x64
    float mUnk68;                                        // +0x68
    float mUnk6C;                                        // +0x6C
    float mUnk70;                                        // +0x70
    float mUnk74;                                        // +0x74
    unsigned char mUnk78;                                // +0x78
    float mUnk7C;                                        // +0x7C, weight of the nodes neck and head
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
