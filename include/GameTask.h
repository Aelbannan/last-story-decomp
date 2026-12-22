#pragma once
#ifndef GAMETASK_H
#define GAMETASK_H

#include "atn/SimpleArray.h"
#include "atn/Task.h"
#include "atn/Vector3.h"

class CharaTask;

// Vtable 0x8078A3D8, constructor 0x803658B8, sizeof 0x5778 (0x80365708), instance pointer 0x8087F430 (cleared by the destructor 0x80366454).
// Only the members that are used so far are listed.
class GameTask : public atn::Task {
public:
    // sizeof 0x28.
    struct Unk10D8Point {
        int mId;                   // +0x00
        atn::Vector3 mPosition;    // +0x04
        unsigned char mUnk10[24];  // +0x10, unknown
    };

    // Object behind mUnk10D8. Its type name is unknown.
    struct Unk10D8 {
        const Unk10D8Point* FindPoint(int id) const {
            for (unsigned int i = 0; i < mPoints.size(); i++) {
                if (id == mPoints[i].mId) {
                    return &mPoints[i];
                }
            }
            return 0;
        }

        unsigned char mUnk00[0x78];              // +0x00, unknown
        atn::SimpleArray<Unk10D8Point> mPoints;  // +0x78
    };

    // Inlined in 0x80183618. The name is descriptive.
    const Unk10D8Point* FindPoint(int id) { return mUnk10D8->FindPoint(id); }

    void SetUnk8A0(CharaTask* chara) { mUnk8A0 = chara; }

    virtual ~GameTask();         // 0x80366454
    virtual bool Query();        // 0x80366E54
    virtual void LoopExecute();  // 0x80368280
    virtual void Draw();         // 0x8036B7F4

    unsigned char mUnk48[0x858];     // +0x48, unknown
    CharaTask* mUnk8A0;              // +0x8A0, the player found by a guard (0x801829B4)
    unsigned char mUnk8A4[0x834];    // +0x8A4, unknown
    Unk10D8* mUnk10D8;               // +0x10D8
    unsigned char mUnk10DC[0x4408];  // +0x10DC, unknown
    int mUnk54E4;                    // +0x54E4, the chase direction is not drawn while this is set
    unsigned char mUnk54E8[0x178];   // +0x54E8, unknown
    int mUnk5660;                    // +0x5660, set when a guard finds a player (0x80182788)
};

#endif  // GAMETASK_H
