#pragma once
#ifndef DB_MOTIONTABLE_H
#define DB_MOTIONTABLE_H

// db::GetMotionIdFromMotionName is in db/MapTable.h.
extern "C" {
void fn_80217E18();                                       // prepares the tables, reads /boot/hair_back_control.csv
const char* fn_8021823C(int no);                          // name of a gimmick motion, 0 if there is none
int fn_80218260(int no);                                  // motion for a mouth shape, for atn::LipSyncControl
void fn_80218268(int mapType, int mapNo, int subNo);      // selects the motions that a map uses
const unsigned char* fn_802185F4();                       // whether each motion is used
int fn_802185FC(const char* name);                        // 1 if the back hair of a model has to be controlled (not proven)
}

namespace db {
const char* GetMotionNameFromMotionId(int no);  // 0x80218218: name of a motion, 0 if there is none
}  // namespace db

#endif  // DB_MOTIONTABLE_H
