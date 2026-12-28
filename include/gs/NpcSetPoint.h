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
// The names of the members are descriptive, unless a comment says something else.
struct NpcSetPoint : public BaseLocation {
    int mNumber;                     // +0x10, number in the file
    float mRotationY;                // +0x14
    int mUnk18;                      // +0x18, never read
    int mAiNo;                       // +0x1C, number for the AI of an enemy without event pages
    int mCharaId;                    // +0x20, last constructor argument of the character
    int mPageAiNo;                   // +0x24, number for the AI while an event page is active
    int mWaitMotionNo;               // +0x28, number of the waiting motion, minus 213
    char mUserData[0x100];           // +0x2C, comma-separated text with entries such as "db_name=" (0x805A3D6C)
    int mFlags;                      // +0x12C, bit flags
    int mUnk130[3];                  // +0x130, read in a loop (0x803C78AC), never read
    int mPageMode;                   // +0x13C, condition bits (0x803C0714), see EventBox
    atn::SimpleArray<int> mPages;    // +0x140, numbers of the event pages
};

}  // namespace gs

#endif  // GS_NPCSETPOINT_H
