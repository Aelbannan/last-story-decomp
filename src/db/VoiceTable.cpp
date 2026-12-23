#include "db/VoiceTable.h"

#include <stdlib.h>
#include <string.h>

// Reads /boot/voice_table.csv (0x8021F47C). The file name is descriptive.

int VoiceTable::fn_8021FFB0(int index) const {
    if (index < 0 || UNK_NUM <= index) {
        return 0;
    }
    return mUnk15C[index];
}

// Voices that follow each other are variants of one line.
const char* VoiceTable::fn_8021FD7C(int voice) const {
    if (voice < 0 || VOICE_NUM <= voice) {
        return 0;
    }
    switch (voice) {
    case 0:
    case 1:
        voice = rand() % 2;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        voice = rand() % 4 + 2;
        break;
    case 6:
    case 7:
        voice = rand() % 2 + 6;
        break;
    case 8:
    case 9:
        voice = rand() % 2 + 8;
        break;
    case 10:
    case 11:
        voice = rand() % 2 + 10;
        break;
    case 12:
    case 13:
        voice = rand() % 2 + 12;
        break;
    case 19:
    case 20:
        voice = rand() % 2 + 19;
        break;
    case 21:
    case 22:
    case 23:
    case 24:
        voice = rand() % 4 + 21;
        break;
    case 25:
    case 26:
        voice = rand() % 2 + 25;
        break;
    case 28:
    case 29:
        voice = rand() % 2 + 28;
        break;
    case 30:
    case 31:
        voice = rand() % 2 + 30;
        break;
    case 32:
    case 33:
    case 34:
    case 35:
        voice = rand() % 4 + 32;
        break;
    case 38:
    case 39:
        voice = rand() % 2 + 38;
        break;
    case 40:
    case 41:
        voice = rand() % 2 + 40;
        break;
    }
    if (strlen(mVoices[voice].c_str()) == 0) {
        return 0;
    }
    return mVoices[voice].c_str();
}
