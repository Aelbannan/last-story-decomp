#pragma once
#ifndef DB_VOICELENGTH_H
#define DB_VOICELENGTH_H

extern "C" {
void fn_8021F100();                 // reads /boot/voice_length_table_xx.csv
int fn_8021F3E8(const char* name);  // -1 if there is none, probably db::GetVoiceLength
}

#endif  // DB_VOICELENGTH_H
