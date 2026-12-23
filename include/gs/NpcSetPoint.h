#pragma once
#ifndef GS_NPCSETPOINT_H
#define GS_NPCSETPOINT_H

#include "atn/SimpleArray.h"
#include "atn/Vector3.h"

namespace gs {

// One character placement of a map. sizeof 0x148 (element copy at 0x803C7A24).
//
// LastWorld_tools.rso has atn::SimpleArray<gs::NpcSetPoint>, which is returned by
// GameScene::GetEnemySetPointList(). That this record is the element of that array is inferred: the
// enemies are created from it (0x803C0C2C, 0x805A5378) and keep the pointer.
struct NpcSetPoint {
    int mUnk00;                      // +0x00, number of the point
    atn::Vector3 mPosition;          // +0x04
    int mUnk10;                      // +0x10
    float mRotationY;                // +0x14
    int mUnk18;                      // +0x18
    int mUnk1C;                      // +0x1C
    int mCharaId;                    // +0x20, last constructor argument of the character
    int mUnk24;                      // +0x24
    int mUnk28;                      // +0x28
    char mUserData[0x100];           // +0x2C, comma-separated text with entries such as "db_name=" (0x805A3D6C)
    int mFlags;                      // +0x12C, bit flags
    int mUnk130;                     // +0x130
    int mUnk134;                     // +0x134
    int mUnk138;                     // +0x138
    int mUnk13C;                     // +0x13C, condition bits
    atn::SimpleArray<int> mUnk140;   // +0x140, 4-byte elements
};

}  // namespace gs

#endif  // GS_NPCSETPOINT_H
