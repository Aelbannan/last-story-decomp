#pragma once
#ifndef GAMEMESSAGE_H
#define GAMEMESSAGE_H

#include "atn/LH_Binary.h"
#include "atn/SimpleArray.h"

// Text of a message table, sizeof 0x38. The name is descriptive.
struct GameMessage {
    ~GameMessage() {}  // 0x80366364

    int mId;                     // +0x00: number of the text
    int mUnk04;                  // +0x04
    const wchar_t* mText;        // +0x08 (0x802C2B40)
    unsigned char mUnk0C[0x2C];  // +0x0C, unknown
};

// Texts of a sequence, of a scene (GameScene +0x11C) and of the game (GameTask +0x54F4, preload/game_start_dg.pk).
// sizeof 0x18, constructor 0x8053E4B0, destructor 0x803663A4, loaded by 0x803B3C10. The name is descriptive.
class GameMessageTable {
public:
    GameMessage* Find(int id);  // 0x803B3B38: text with the number, or 0

    int mUnk00;                               // +0x00, with the next word an array that is freed with delete[]
    int mUnk04;                               // +0x04
    atn::SimpleArray<GameMessage> mMessages;  // +0x08
    atn::LH_Binary mFile;                     // +0x10
};

#endif  // GAMEMESSAGE_H
