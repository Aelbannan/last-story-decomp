#pragma once
#ifndef DB_DATABASE_H
#define DB_DATABASE_H

// All records and lookups of the parameter tables. The function and type names are in
// LastWorld_tools.rso; the names of the original headers are unknown.
#include "db/CharaParam.h"
#include "db/EquipParam.h"
#include "db/EventTable.h"
#include "db/Growth.h"
#include "db/Item.h"
#include "db/MapTable.h"
#include "db/Skill.h"
#include "db/TreasureBoxParam.h"
#include "db/VoiceTable.h"

void LoadChaseParam();  // 0x8020A90C, name descriptive: reads the parameters of the chases, defined in db/ChaseParam.cpp

namespace db {
void Create();  // reads all tables
}  // namespace db

#endif  // DB_DATABASE_H
