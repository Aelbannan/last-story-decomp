#pragma once
#ifndef CHARAPOINTMOVE_H
#define CHARAPOINTMOVE_H

#include "atn/Vector3.h"

class CharaTask;

// sizeof 0xA8, constructor 0x80125320, which calls the reset at 0x8012539C.
// CharaTask holds one at +0x1030 and CharaAIData one at +0x0C.
// 0x80126214 and the other methods get its address in r3 (0x801399B8).
// The class name is in LastWorld_tools.rso; it is matched to this layout by the
// "invalid pointmove" messages of the CharaTask functions that drive it (0x8016F824).
class CharaPointMove {
public:
    // Straight piece of the way, between two points of GameScene::mMovePointList (0x80129670). sizeof 0x20.
    struct Section {
        atn::Vector3 mPosition;   // +0x00, start
        atn::Vector3 mDirection;  // +0x0C, from the start to the end, not normalized
        float mStartRadius;       // +0x18
        float mEndRadius;         // +0x1C
    };

    CharaPointMove();

    void Reset();                       // 0x8012539C, name descriptive: back to no destination
    bool IsValid() const;               // 0x80125474, name descriptive: is the destination usable
    int Start();                        // 0x801255C8, name descriptive: starts the way to the destination that was set
    void Update();                      // 0x80126214, name descriptive: per-frame update
    void Stop(int keepHide, int keepGuard, int c);  // 0x80127D8C, name descriptive: stops; the arguments go to CharaTask::fn_8016EB48
    float GetDistance() const;          // 0x801279E8, name descriptive: distance to the destination
    bool StopUnlessKept();              // 0x80127EF4, name descriptive: stops unless bit 0 of mUnk48 is set
    void Restart();                     // 0x80128090, name descriptive: sets the same destination again
    // Each sets a destination. position is the present position, flags goes to mUnk48.
    void SetPoint(int no, const atn::Vector3& position, int flags);              // 0x80128508, name descriptive: point of GameScene::mMovePointList, from 1
    void StartHidePoint(int no, const atn::Vector3& position, int flags);        // 0x801286F0, name descriptive: point of GameScene::mHidePointList, from 1
    void SetWarpPoint(int id, const atn::Vector3& position, int flags);          // 0x80128818, name descriptive: gs::WarpPoint by id
    void SetTarget(CharaTask* target, const atn::Vector3& position, int flags);  // 0x80128930, name descriptive
    void SetPosition(const atn::Vector3& target, const atn::Vector3& position, float rotationY, int flags);  // 0x80128A30, name descriptive
    void fn_80128B20(CharaTask* target, const atn::Vector3& position, float distance, int flags);
    void fn_80128C08(CharaTask* target, const atn::Vector3& position, float rotationY, int flags);
    bool CanGoStraight() const;         // 0x80128CF8, name descriptive: can the owner walk to the destination in a straight line
    void GoToDestination();             // 0x80129144, name descriptive: leaves the points and goes to the destination itself
    Section FindSection(int start, int end);  // 0x80129670, name descriptive: between two points, from 1

    // Position of the point no for the owner. Inlined at every use; the name is descriptive.
    atn::Vector3 GetPointPosition(int no) const;

    // Inlined at every use, like CharaTask::CheckFlag; the name is descriptive.
    bool HasFlag(unsigned int mask) const { return (mUnk48 & mask) == mask; }

    // Weak functions in the game, names unknown.
    int GetUnk2C() const { return mUnk2C; }                       // 0x8013C3F4
    int GetUnk94() const { return mUnk94; }                       // 0x8013C424
    const atn::Vector3& GetUnk58() const { return mUnk58; }       // 0x80139F58
    const Section& GetUnk70() const { return mUnk70; }            // 0x8013C3FC
    int GetUnkA0() const { return mMovePointType; }  // inlined in 0x801B0ED0, name is descriptive
    void SetUnkA0(int type) { mMovePointType = type; }  // 0x800EC24C, value of "movePointType="

    int mNow;                 // +0x00
    int mNext;                // +0x04
    int mDest;                // +0x08
    int mHide;                // +0x0C
    atn::Vector3 mUnk10;      // +0x10
    int mUnk1C;               // +0x1C
    int mUnk20;               // +0x20
    CharaTask* mTarget;       // +0x24, its position is read
    float mUnk28;             // +0x28
    int mUnk2C;               // +0x2C, initially 1
    atn::Vector3 mUnk30;      // +0x30
    float mUnk3C;             // +0x3C
    int mUnk40;               // +0x40
    int mUnk44;               // +0x44, previous mUnk40
    unsigned int mUnk48;      // +0x48, bit flags
    atn::Vector3 mUnk4C;      // +0x4C, copied from the owner's or target's position
    atn::Vector3 mUnk58;      // +0x58
    atn::Vector3 mUnk64;      // +0x64
    Section mUnk70;           // +0x70, present piece of the way, initially with the direction (0, 0, 1)
    int mUnk90;               // +0x90
    int mUnk94;               // +0x94
    int mUnk98;               // +0x98
    float mUnk9C;             // +0x9C
    int mMovePointType;       // +0xA0
    CharaTask* mOwner;        // +0xA4
};

#endif  // CHARAPOINTMOVE_H
