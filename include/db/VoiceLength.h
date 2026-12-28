#pragma once
#ifndef DB_VOICELENGTH_H
#define DB_VOICELENGTH_H

extern "C" {
void fn_8021F100();                 // reads /boot/voice_length_table_xx.csv
}

namespace db {
int GetVoiceLength(const char* name);  // 0x8021F3E8: -1 if there is none
}  // namespace db

#endif  // DB_VOICELENGTH_H
