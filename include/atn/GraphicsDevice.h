#pragma once
#ifndef ATN_GRAPHICSDEVICE_H
#define ATN_GRAPHICSDEVICE_H

struct _GXTexObj;

namespace atn {

class Texture;

// First argument of SetRenderState. The type name is in LastWorld_tools.rso; the enumerators are not known.
enum StateType {
    STATE_TYPE_3 = 3,
    STATE_TYPE_6 = 6,
    STATE_TYPE_11 = 11,
    STATE_TYPE_MAX = 0x7FFFFFFF
};

// Sizeof 0x8E8. Only the members used so far are listed.
class GraphicsDevice {
public:
    void SetRenderState(StateType type, int value);  // 0x80076760
    // Sets the viewport and the scissor box to the whole screen. The name is unknown.
    void fn_80075DEC();                              // 0x80075DEC
    // Loads a texture unless it is already in that map. The name is unknown.
    void fn_800763FC(_GXTexObj* texture, int map);   // 0x800763FC

    void fn_800761A8();                              // 0x800761A8: applies the states that have changed
    void fn_80076A28(const unsigned int& zMode);     // 0x80076A28: sets the states 8 to 10 at once
    void fn_8007192C();                              // 0x8007192C: begins a frame, clears it with mClearColor
    void fn_80071D80(Texture* texture);              // 0x80071D80: copies the frame buffer to a texture
    void fn_80071AFC();                              // 0x80071AFC: ends a frame

    // Weak functions in the game: small functions inline them, large ones call them. The names are descriptive.
    static GraphicsDevice* GetInstance() { return instance_; }            // 0x803D71C4
    int GetWidth() const { return mWidth; }                               // 0x804A9E84
    int GetHeight() const { return mHeight; }                             // 0x804A9E8C
    int fn_803D71BC() const { return mWidth; }                            // 0x803D71BC, the same again
    int fn_803D71CC() const { return mHeight; }                           // 0x803D71CC, the same again
    void fn_804ABF28(int value) { SetRenderState(STATE_TYPE_3, value); }  // 0x804ABF28

    static GraphicsDevice* instance_;  // 0x8087EEE0

    unsigned char mUnk00[0x3C];  // +0x00: unknown

    int mWidth;                  // +0x3C: size of the frame buffer (0x8049D974)
    int mHeight;                 // +0x40
    int mIsWide;                 // +0x44: 16:9 picture (0x800BE0A0, 0x804A5E40), the name is descriptive
    unsigned int mClearColor;    // +0x48: 0xAARRGGBB (0x800BE3E0)
    unsigned char mUnk4C[0x84];  // +0x4C: unknown
    unsigned int mZMode;         // +0xD0: render states 8 to 10 (0x800BFCB4)
};

}  // namespace atn

#endif  // ATN_GRAPHICSDEVICE_H
