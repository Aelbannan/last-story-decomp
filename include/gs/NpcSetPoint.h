#pragma once
#ifndef GS_NPCSETPOINT_H
#define GS_NPCSETPOINT_H

#include "atn/SimpleArray.h"
#include "atn/Vector3.h"
#include "gs/BaseLocation.h"

namespace gs {

// One character placement of a map. sizeof 0x148 (element copy at 0x803C7A24).
//
// LastWorld_tools.rso has atn::SimpleArray<gs::NpcSetPoint>, which is returned by
// GameScene::GetEnemySetPointList(): GameScene +0x88, from which 0x803C0C2C makes the enemies.
struct NpcSetPoint : public BaseLocation {
    int mUnk10;                      // +0x10, number in the file
    float mRotationY;                // +0x14
    int mUnk18;                      // +0x18
    int mUnk1C;                      // +0x1C
    int mCharaId;                    // +0x20, last constructor argument of the character
    int mUnk24;                      // +0x24
    int mUnk28;                      // +0x28
    char mUserData[0x100];           // +0x2C, comma-separated text with entries such as "db_name=" (0x805A3D6C)
    int mFlags;                      // +0x12C, bit flags
    int mUnk130[3];                  // +0x130, read in a loop (0x803C78AC)
    int mPageMode;                   // +0x13C, condition bits (0x803C0714), see EventBox
    atn::SimpleArray<int> mPages;    // +0x140, numbers of the event pages
};

}  // namespace gs

#endif  // GS_NPCSETPOINT_H
