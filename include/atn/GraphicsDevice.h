#pragma once
#ifndef ATN_GRAPHICSDEVICE_H
#define ATN_GRAPHICSDEVICE_H

struct _GXTexObj;

namespace atn {

// First argument of SetRenderState. The type name is in LastWorld_tools.rso; the enumerators are not known.
enum StateType {
    STATE_TYPE_6 = 6,
    STATE_TYPE_MAX = 0x7FFFFFFF
};

// Sizeof 0x8E8. No member is known yet.
class GraphicsDevice {
public:
    void SetRenderState(StateType type, int value);  // 0x80076760
    // Sets the viewport and the scissor box to the whole screen. The name is unknown.
    void fn_80075DEC();                              // 0x80075DEC
    // Loads a texture unless it is already in that map. The name is unknown.
    void fn_800763FC(_GXTexObj* texture, int map);   // 0x800763FC

    static GraphicsDevice* instance_;  // 0x8087EEE0
};

}  // namespace atn

#endif  // ATN_GRAPHICSDEVICE_H
