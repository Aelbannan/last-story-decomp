#pragma once
#ifndef SETCONFIG_H
#define SETCONFIG_H

// Settings of the "SetConfig" debug folder, sizeof 0xAC. Partial layout.
class SetConfig {
public:
    // Settings of the GameCamera, the type name is unknown.
    struct Unk40 {
        // Inlined in 0x8037F9AC; the name is descriptive.
        bool IsFlag(unsigned int flag) const { return (mUnk10 & flag) == flag; }

        float mUnk00;  // +0x00, speed of the camera that turns behind the player in some actions (0x8038F52C)
        float mUnk04;  // +0x04, the same in general (0x8037EF48)
        float mUnk08;  // +0x08, speed of the camera that follows a turn of the player (0x8037F9AC)
        float mUnk0C;  // +0x0C, speed of the camera while the player aims (0x80384188)
        // +0x10, flags: 1 and 2 invert the camera stick, 4 and 8 the same while the player aims (0x80384188), 0x10
        // lets the camera swing (0x803918EC)
        unsigned int mUnk10;
        float mUnk14;  // +0x14, frames until the camera follows the player, times 10 (0x8037F9AC)
    };

    const Unk40& GetUnk40() const { return mUnk40; }  // 0x801156D8
    static SetConfig* GetInstance() { return instance_; }  // 0x801156C4, name descriptive
    static SetConfig* instance_;  // 0x8087F9C0

    unsigned char mPad00[0x8];
    int mUnk08;  // +0x08, selects the button shown for the view of the battlefield (0x8036C010)
    unsigned char mPad0C[4];
    int mUnk10;  // +0x10, the script asks for a save (0x803A3CA8)
    unsigned char mPad14[4];
    int mUnk18;  // +0x18, shows the lines of the hate (0x801055A8)
    unsigned char mPad1C[4];
    int mUnk20;  // +0x20, 0..2: button that ends a charge (0x801A37DC)
    unsigned char mPad24[4];
    int mUnk28;  // +0x28, no protection from damage in mode 6, 5 (0x801533C8)
    unsigned char mPad2C[0x14];
    Unk40 mUnk40;  // +0x40
    int mUnk58;  // +0x58, 1 to 3: which lines are shown (0x801055A8)
    unsigned char mPad5C[4];
    int mUnk60;  // +0x60, shows the numbers of the damage of the own side (0x80108C10)
    int mUnk64;  // +0x64, shows the numbers of the damage of the enemies (0x80108C10)
    unsigned char mPad68[0x14];
    int mUnk7C;  // +0x7C, shows the tutorials (0x80370914)
    int mUnk80;  // +0x80, 2: an event can be skipped at once (0x8036AB18)
    unsigned char mPad84[0x28];
};

#endif  // SETCONFIG_H
