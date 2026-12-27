#pragma once
#ifndef DB_COLLIATTRTABLE_H
#define DB_COLLIATTRTABLE_H

// Record of colli_attr_table.csv, sizeof 0x80. Parser 0x8020AFF4. The name is descriptive.
struct ColliAttrTable {
    enum { SE_NUM = 3, EFF_NUM = 1, NUM = 33 };

    char mSeNames[SE_NUM][0x20];    // +0x00, for the types of sSeTypes
    char mEffNames[EFF_NUM][0x20];  // +0x60, for the types of 0x8020B27C
};

extern "C" {
void fn_8020AFF4();                          // reads /boot/colli_attr_table.csv
const ColliAttrTable* fn_8020B1E0(int id);   // 0 if there is none
int fn_8020B208(const char* seType);         // index of ColliAttrTable::mSeNames
int fn_8020B27C(const char* effType);        // always 0
}

#endif  // DB_COLLIATTRTABLE_H
