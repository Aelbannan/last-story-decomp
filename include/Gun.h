#pragma once
#ifndef GUN_H
#define GUN_H

#include "Arms.h"

// Crossbow, sizeof 0x2AC. Vtable 0x8078F228.
// The names of the members are descriptive, unless a comment says something else.
class Gun : public Arms {
public:
    Gun(int category, int number, int c, CharaTask* owner, int unused);  // 0x8043F028

    virtual ~Gun();          // slot 0, 0x8043F0F4
    virtual int IsLoading();  // slot 1, 0x8043F178
    virtual void DrawRegister();  // slot 3, 0x8043F24C: draws the bolt of the selected kind, too
    virtual void VFunc04(const atn::Vector3& a, const atn::Vector3& b, int c, int skillId);  // slot 4, 0x8043F244

    boost::scoped_ptr<atn::ModelBase> mArrowModel;  // +0x2A8, "it090_00.model"; only for the player and character 1
};

#endif  // GUN_H
