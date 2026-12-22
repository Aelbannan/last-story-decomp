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

    class Unk5590;  // argument of 0x80570A78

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

    // Inlined in gmk::ShakeCamera; the name is descriptive.
    void SetShake(int frame, float x, float y) {
        mUnk96C %= 2;
        mShakeFrame = frame;
        mShakeX = x;
        mShakeY = y;
    }

    void SetUnk8A0(CharaTask* chara) { mUnk8A0 = chara; }

    // Flags saved with the game. Out-of-range indexes are reported by name (strings in the four functions).
    int GetGlobalFlag(int index) const;                    // 0x80370174
    void SetGlobalFlag(int index, int value, int arg2);    // 0x80370320
    int GetLocalFlag(int index) const;                     // 0x80370A78
    void SetLocalFlag(int index, int value);               // 0x80370AE4

    static GameTask* instance_;  // 0x8087F430

    virtual ~GameTask();         // 0x80366454
    virtual bool Query();        // 0x80366E54
    virtual void LoopExecute();  // 0x80368280
    virtual void Draw();         // 0x8036B7F4

    unsigned char mUnk48[0x858];     // +0x48, unknown
    CharaTask* mUnk8A0;              // +0x8A0, the player found by a guard (0x801829B4)
    unsigned char mUnk8A4[0xC8];     // +0x8A4, unknown
    int mUnk96C;                     // +0x96C
    int mShakeFrame;                 // +0x970, set by SetShake; the names are descriptive
    float mShakeX;                   // +0x974
    float mShakeY;                   // +0x978
    unsigned char mUnk97C[0x48];     // +0x97C, unknown
    float mUnk9C4;                   // +0x9C4, set to 1.0 by chr::ControlThrustForCocoon (0x80196548)
    unsigned char mUnk9C8[0x710];    // +0x9C8, unknown
    Unk10D8* mUnk10D8;               // +0x10D8
    unsigned char mUnk10DC[0x4408];  // +0x10DC, unknown
    int mUnk54E4;                    // +0x54E4, the chase direction is not drawn while this is set
    unsigned char mUnk54E8[0xA8];    // +0x54E8, unknown
    Unk5590* mUnk5590;               // +0x5590
    unsigned char mUnk5594[0xCC];    // +0x5594, unknown
    int mUnk5660;                    // +0x5660, set when a guard finds a player (0x80182788)
    unsigned char mUnk5664[0xE0];    // +0x5664, unknown
    unsigned int mUnk5744;           // +0x5744, counter that times the sounds of MarketTask
    unsigned char mUnk5748[0x30];    // +0x5748, unknown
};

#endif  // GAMETASK_H
