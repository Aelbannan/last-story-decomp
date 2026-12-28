#pragma once
#ifndef DB_COLLIATTRTABLE_H
#define DB_COLLIATTRTABLE_H

// Record of colli_attr_table.csv, sizeof 0x80. Parser 0x8020AFF4. The name is descriptive.
struct ColliAttrTable {
    enum { SE_NUM = 3, EFF_NUM = 1, NUM = 33 };

    char mSeNames[SE_NUM][0x20];    // +0x00, for the types of sSeTypes
    char mEffNames[EFF_NUM][0x20];  // +0x60, for the types of GetEffTypeIndex
};

void LoadColliAttrTable();                   // 0x8020AFF4, name descriptive: reads /boot/colli_attr_table.csv
const ColliAttrTable* GetColliAttrTable(int id);  // 0x8020B1E0, name descriptive: 0 if there is none
int GetSeTypeIndex(const char* seType);      // 0x8020B208, name descriptive: index of ColliAttrTable::mSeNames
int GetEffTypeIndex(const char* effType);    // 0x8020B27C, name descriptive: always 0

#endif  // DB_COLLIATTRTABLE_H
