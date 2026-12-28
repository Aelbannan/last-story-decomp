#pragma once
#ifndef DB_VOICETABLE_H
#define DB_VOICETABLE_H

#include "atn/ptr_string.h"

namespace db {

// Voices of one character (/boot/voice_table.csv, parser 0x8021F47C). sizeof 0x17C. A character keeps its
// record at +0x7C. LastWorld_tools.rso has the class name with its namespace.
struct VoiceTable {
    enum { VOICE_NUM = 43, UNK_NUM = 8 };

    // 0x8021FD7C, name descriptive: file of a voice, 0 if none; chooses at random among variants
    const char* GetVoiceName(int voice) const;
    int GetMessageId(int index) const;  // 0x8021FFB0, name descriptive

    int mId;                                           // +0x000, number in the name of the character
    atn::ptr_string_base<char, 0> mVoices[VOICE_NUM];  // +0x004
    int mMessageIds[UNK_NUM];                          // +0x15C
};

}  // namespace db

void LoadVoiceTable();  // 0x8021F47C, name descriptive: reads /boot/voice_table.csv
// 0x8021FC00, name descriptive: by the number in the name, 0 if there is none
const db::VoiceTable* GetVoiceTable(const char* name);

#endif  // DB_VOICETABLE_H
