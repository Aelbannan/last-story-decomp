#include "Em006DarkMaster.h"

#include <stdio.h>

#include "gs/NpcSetPoint.h"

Em006DarkMaster::Em006DarkMaster(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point), mUnk14D4(0) {
    mUnk54C |= 0x2000000;
    char name[0x100];
    char path[0x100];
    if (fn_805A3D6C(name, point->mUserData)) {
        sprintf(path, "/database/chara/special/%s", name);
    } else {
        sprintf(path, "/database/chara/special/db_em006_00_00.csv");
    }
    mUnk14B4.VFunc01(path);
}

Em006DarkMaster::~Em006DarkMaster() {}
