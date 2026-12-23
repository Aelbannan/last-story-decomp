#pragma once
#ifndef CHARAAIDATA_H
#define CHARAAIDATA_H

#include "CharaPointMove.h"

class CharaTask;

// sizeof 0x2BC (CharaTask +0xC58 up to +0xF14), constructor 0x8011BD14.
// The class name is in LastWorld_tools.rso with CharaTask::GetAIData(). The area
// and radius names are the debug labels the menu code gives these fields.
class CharaAIData {
public:
    CharaAIData();

    // 0x802E974C, 0x802EE07C; the name is descriptive.
    bool HasTarget() const {
        bool result = true;
        if (mUnkC0 == 0 || mTarget == 0) {
            result = false;
        }
        return result;
    }

    int mUnk00;                  // +0x00
    int mUnk04;                  // +0x04
    int mUnk08;                  // +0x08
    CharaPointMove mPointMove;   // +0x0C
    int mUnkB4;                  // +0xB4
    int mUnkB8;                  // +0xB8
    int mUnkBC;                  // +0xBC, timer
    int mUnkC0;                  // +0xC0
    CharaTask* mTarget;          // +0xC4
    CharaTask* mPrevTarget;      // +0xC8, previous mTarget
    CharaTask* mUnkCC;           // +0xCC, its position is read
    int mUnkD0;                  // +0xD0, pointer or int; +0x00 of it is read
    int mUnkD4;                  // +0xD4
    int mUnkD8;                  // +0xD8
    int mUnkDC;                  // +0xDC
    unsigned short mUnkE0;       // +0xE0, bit flags
    short mUnkE2;                // +0xE2
    short mUnkE4;                // +0xE4, previous mUnkE2
    short mUnkE6;                // +0xE6
    int mUnkE8;                  // +0xE8
    int mUnkEC;                  // +0xEC
    int mUnkF0[2];               // +0xF0, zeroed as one 8-byte block; element type unknown
    float mUnkF8;                // +0xF8
    float mUnkFC;                // +0xFC
    float mUnk100;               // +0x100
    int mUnk104;                 // +0x104, never written by the constructor; type unknown
    float mUnk108;               // +0x108
    int mUnk10C;                 // +0x10C
    int mUnk110;                 // +0x110
    int mUnk114;                 // +0x114
    int mUnk118;                 // +0x118
    signed char mUnk11C;         // +0x11C
    signed char mUnk11D;         // +0x11D
    short mUnk11E;               // +0x11E
    short mUnk120;               // +0x120
    short mUnk122;               // +0x122
    int mWarpPointId;            // +0x124
    int mSafeAreaId;             // +0x128
    int mUnsafeAreaId;           // +0x12C
    float mDetectRadius;         // +0x130
    float mWarnRadius;           // +0x134
    float mSightRadius;          // +0x138
    int mUnk13C;                 // +0x13C
    float mUnk140[24];           // +0x140, zeroed as one 0x60-byte block, indexed floats
    int mUnk1A0[4];              // +0x1A0
    int mUnk1B0[64];             // +0x1B0, zeroed as one 0x100-byte block; element type unknown
    int mUnk2B0;                 // +0x2B0, counter
    int mUnk2B4;                 // +0x2B4, timer
    int mUnk2B8;                 // +0x2B8, timer
};

#endif  // CHARAAIDATA_H
