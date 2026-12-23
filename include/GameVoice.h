#pragma once
#ifndef GAMEVOICE_H
#define GAMEVOICE_H

#include "atn/Task.h"

class CharaTask;

// Character voices, sizeof 0x1F98. Primary vtable 0x8078C698. No member is known yet.
class GameVoice : public atn::Task {
public:
    virtual ~GameVoice();        // slot 0 0x803E8948
    virtual bool Query();        // slot 1 0x803E8A24
    virtual void LoopExecute();  // slot 2 0x803E8A50
    virtual void Draw();         // slot 3 0x80043128

    // Plays a voice of a character. The name is unknown.
    void fn_803EA77C(CharaTask* chara, int voice, int arg2, float arg3, float arg4);  // 0x803EA77C
    void fn_803EAA7C(CharaTask* chara, int voice, float arg2);                        // 0x803EAA7C: another table of voices
    CharaTask* fn_803EAC20();  // 0x803EAC20: the character that speaks a voice of fn_803EAA7C

    void fn_803EAC3C(CharaTask* chara);  // 0x803EAC3C, called when a TownTpcLoader deletes the character

    void fn_803EBBCC(CharaTask* chara);  // 0x803EBBCC, called when the character is destroyed

    void fn_803EB4A8(int arg1, int arg2);  // 0x803EB4A8: stops the voices

    void fn_803EBAC8(int fadeFrames, int a);  // 0x803EBAC8: stops a voice

    // The numbers after the voice are the same in all calls.
    atn::SoundHandle fn_803E9608(const char* name, int a, int b, float volume);  // 0x803E9608
    atn::SoundHandle fn_803E9B7C(int id, int a, int b, float volume);            // 0x803E9B7C
    bool fn_803EBA54();                    // 0x803EBA54: can a voice be played

    static GameVoice* instance_;  // 0x8087F498

    unsigned char mUnk48[0xC4];  // +0x48, unknown
    int mUnk10C;                 // +0x10C, 2 in towns, 3 in the multiplayer (0x804D123C), else 1 (0x803BF774)
};

#endif  // GAMEVOICE_H
