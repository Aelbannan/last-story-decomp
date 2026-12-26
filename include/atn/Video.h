#pragma once
#ifndef ATN_VIDEO_H
#define ATN_VIDEO_H

#include "atn/IRender.h"
#include "atn/Vector2.h"

namespace atn {

// Base of the movie players; the name is that of the type information 0x80779948. Its vtable is not in the game, only
// VideoTHP is derived from it, so the split of the members follows from the constructor 0x800DCA70: these are set
// before the vtable of VideoTHP.
class Video : public IRender {
public:
    // Values of mUnk08; the names are descriptive.
    enum State {
        STATE_CLOSED = 0,
        STATE_STOP = 1,   // stops in the next Render
        STATE_READY = 2,  // open, nothing is drawn
        STATE_START = 3,  // starts in the next Render
        STATE_PLAY = 4,
        STATE_PAUSE = 5,  // the current frame is drawn
    };

    // Values of mUnk04: how the picture is placed (0x800DCE20); the names are descriptive.
    enum Layout {
        LAYOUT_LETTERBOX = 0,  // over the whole width, with bars above and below
        LAYOUT_CENTER = 1,     // in its own size around mPosition
        LAYOUT_FIT = 2,        // 32 lines smaller on each side unless the screen is wide
        LAYOUT_FULL = 3,       // the full height
    };

    Video() : mUnk04(0), mUnk08(0), mUnk0C(0), mUnk10(0.0f), mPosition(0.0f, 0.0f), mUnk1C(0) {}

    virtual void VFunc06() = 0;                         // opens the movie
    virtual void VFunc07() = 0;                         // closes it
    virtual void VFunc08() = 0;                         // queues it for drawing
    virtual float VFunc09() = 0;                        // frames per second
    virtual int VFunc10() = 0;                          // current frame
    virtual int VFunc11() = 0;                          // number of frames
    virtual int VFunc12() = 0;                          // volume
    virtual void VFunc13(int frame, float volume) = 0;  // sets the volume over that many frames

    int mUnk04;         // +0x04: Layout
    int mUnk08;         // +0x08: State
    int mUnk0C;         // +0x0C: 1 to loop
    float mUnk10;       // +0x10: depth
    Vector2 mPosition;  // +0x14: center on the screen (0x805BA938), name descriptive
    int mUnk1C;         // +0x1C: 1 once the last frame was reached
};

}  // namespace atn

#endif  // ATN_VIDEO_H
