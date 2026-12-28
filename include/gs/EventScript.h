#pragma once
#ifndef GS_EVENTSCRIPT_H
#define GS_EVENTSCRIPT_H

namespace gs {

// One command of an event script. Every command starts with these two words, its own arguments follow. The size of a
// command depends only on its number (table at 0x8074ED24). The names of the commands are in the table at 0x8074EB18.
// The name of the type is in LastWorld_tools.rso (std::vector<gs::Command*>), assigned by its use.
struct Command {
    enum { FLAG_SKIP = 1 };  // the command is not executed (0x8039D0B4)

    bool IsSkipped() const { return (mFlags & FLAG_SKIP) == FLAG_SKIP; }

    unsigned int mId;     // +0x00
    unsigned int mFlags;  // +0x04
};

// Test of a flag that starts a page, sizeof 0x14 (0x80398648). The name is in LastWorld_tools.rso, assigned by
// elimination.
struct EventBootCondition {
    int mType;       // +0x00, 0 local flag, 1 global flag, below 0: the page was not run yet
    int mIndex;      // +0x04
    int mValueType;  // +0x08, 1 local flag, 2 global flag, 3 random number, else mValue itself
    int mValue;      // +0x0C
    int mOperator;   // +0x10, index in the table at 0x8074ECF4
};

// Page of an event script, sizeof 0xD0; its commands follow behind it. The class name is in LastWorld_tools.rso, that it
// belongs to this record is inferred.
// The names of the members are descriptive, unless a comment says something else.
struct EventScript {
    // What starts a page.
    enum {
        TRIGGER_KEY = 0,    // the key of the action (0x80399358)
        TRIGGER_ENTER = 1,  // a character enters the area
        TRIGGER_AUTO = 2,
        TRIGGER_LOOK = 3,       // the camera points at it (0x803AFEFC)
        TRIGGER_LOOK_MARK = 4,  // the same, with a mark on the screen
        TRIGGER_OUTSIDE = 6,
        TRIGGER_LOOK_LONG = 7,  // the camera points at it for some time
        TRIGGER_LEAVE = 8
    };

    // The names of the three functions are descriptive.
    bool IsForAllScenes() const { return mSceneMin == 0 && mSceneMax == 0; }
    bool IsInScenes(int no) const { return no >= mSceneMin && no <= mSceneMax; }
    bool IsForScene(int no) const { return IsForAllScenes() || IsInScenes(no); }

    // The number of the commands; the name is descriptive.
    unsigned int GetCommandCount() const { return mCommandCount; }
    const Command* GetCommands() const { return (const Command*)((const char*)this + sizeof(EventScript)); }

    int mId;                         // +0x00
    int mSceneMin;                   // +0x04, first and last number of the chapter the page is for, 0 and 0 for all
    int mSceneMax;                   // +0x08
    int mTrigger;                    // +0x0C
    EventBootCondition mConditions[8];  // +0x10
    int mConditionCount;             // +0xB0
    int mUnkB4;                      // +0xB4, never used
    int mFlags;                      // +0xB8
    int mUnkBC;                      // +0xBC, never used
    int mWarpPointId;                // +0xC0, id of the WarpPoint at which the character starts
    int mKeyHelpKind;                // +0xC4, kind of the button help (0x80399388)
    int mMarkType;                   // +0xC8, kind of the mark over the place or the character
    unsigned int mCommandCount;      // +0xCC
};

}  // namespace gs

#endif  // GS_EVENTSCRIPT_H
