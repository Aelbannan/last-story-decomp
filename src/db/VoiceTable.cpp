#include "db/VoiceTable.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "MemoryTag.h"
#include "atn/Crc.h"
#include "atn/Csv.h"
#include "atn/Loader.h"
#include "atn/SimpleVector.h"
#include "std/basic_string.h"
#include "std/map.h"

// Reads /boot/voice_table.csv. The file name is descriptive.

static const char* const sFileName = "/boot/voice_table.csv";

static db::VoiceTable* sVoiceTables;
static int sVoiceTableNum;
static char* sVoiceBuffer;

// Number in the name of a character: all digits without the "_". Inlined in 0x8021F47C and 0x8021FC00, the name is
// descriptive.
static inline int GetNumber(const char* name) {
    if (name == 0 || strlen(name) <= 2) {
        return -1;
    }
    std::string text(name + 2);
    while (true) {
        std::string::size_type position = text.find("_");
        if (position == std::string::npos) {
            break;
        }
        text.erase(position, 1);
    }
    return atoi(text.c_str());
}

void LoadVoiceTable() {
    int offset;
    char* text;
    char* voice;
    int textSize = 0;
    atn::Csv csv;
    if (sVoiceTables != 0) {
        return;
    }
    int size;
    char* data = atn::Loader::sInstance->ReadFile(sFileName, &size, 0x20);
    atn::SimpleVector<unsigned int> crcs;
    std::map<unsigned int, char*> texts;
    csv.SetData(data, size);
    while (csv.NextLine()) {
        char* cell = csv.GetNextCell();
        if (cell[0] != ';' && cell[0] != '#' && strcmp(cell, "") == 0) {
            if (strcmp(csv.GetNextCell(), "") != 0) {
                for (int i = 0; i < db::VoiceTable::VOICE_NUM; i++) {
                    text = csv.GetNextCell();
                    bool found = false;
                    for (unsigned int j = 0; j < crcs.size(); j++) {
                        if (crcs[j] == atn::crc32(text)) {
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        textSize += strlen(text) + 1;
                    }
                }
                sVoiceTableNum++;
            }
        }
    }

    sVoiceTables = new (MEMORY_TAG_1, "", "", 0) db::VoiceTable[sVoiceTableNum];
    sVoiceBuffer = new (MEMORY_TAG_1, "", "", 0) char[textSize];

    offset = 0;
    csv.SetData(data, size);
    int index = 0;
    while (csv.NextLine()) {
        char* cell = csv.GetNextCell();
        if (cell[0] == ';' || cell[0] == '#' || strcmp(cell, "") != 0) {
            continue;
        }
        char* name = csv.GetNextCell();
        if (strcmp(name, "") == 0) {
            continue;
        }
        db::VoiceTable* table = &sVoiceTables[index];
        table->mId = GetNumber(name);
        csv.GetNextCell();
        for (int i = 0; i < db::VoiceTable::VOICE_NUM; i++) {
            voice = csv.GetNextCell();
            unsigned int crc = atn::crc32(voice);
            std::map<unsigned int, char*>::iterator it = texts.find(crc);
            if (it == texts.end()) {
                sprintf(&sVoiceBuffer[offset], "%s\0", voice);
                table->mVoices[i].mText = &sVoiceBuffer[offset];
                it = texts.insert(std::pair<const unsigned int, char*>(crc, &sVoiceBuffer[offset])).first;
                offset += strlen(voice) + 1;
            } else {
                table->mVoices[i].mText = it->second;
            }
        }
        for (int i = 0; i < db::VoiceTable::UNK_NUM; i++) {
            table->mMessageIds[i] = atoi(csv.GetNextCell());
        }
        index++;
    }
    atn::Loader::sInstance->FreeFile(data);
}

const db::VoiceTable* GetVoiceTable(const char* name) {
    int number = GetNumber(name);
    for (int i = 0; i < sVoiceTableNum; i++) {
        if (number == sVoiceTables[i].mId) {
            return &sVoiceTables[i];
        }
    }
    return 0;
}

// Voices that follow each other are variants of one line.
const char* db::VoiceTable::GetVoiceName(int voice) const {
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

int db::VoiceTable::GetMessageId(int index) const {
    if (index < 0 || UNK_NUM <= index) {
        return 0;
    }
    return mMessageIds[index];
}
