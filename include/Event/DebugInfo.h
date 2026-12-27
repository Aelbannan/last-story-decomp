#pragma once
#ifndef EVENT_DEBUGINFO_H
#define EVENT_DEBUGINFO_H

#include "std/basic_string.h"
#include "std/vector.h"

namespace Event {

class Action;

// Table that is drawn as text; new lines are put at the top. sizeof 0x18. The names in this file are descriptive.
struct DebugTable {
    struct Column {
        std::string mName;  // +0x00
        float mWidth;       // +0x0C
    };

    // sizeof 0x14. Constructor 0x80223DDC, destructor 0x8022144C, copy constructor 0x802212C4, assignment 0x80220660.
    struct Line {
        Line() : mId(0), mColor(0xFFFFFFFF) {}

        unsigned int mId;                 // +0x00
        std::vector<std::string> mCells;  // +0x04
        unsigned int mColor;              // +0x10
    };

    DebugTable() : mColumns(0), mColumnNum(0), mMaxLineNum(0) {}

    void Init(const Column* columns, int columnNum, int maxLineNum);  // 0x80220168
    int Add(const Line& line);                                        // 0x8022051C: 0 if the number of cells is wrong
    int Replace(const Line& line);                                    // 0x802214F8: the line with the same id
    void Draw(int firstRow, float x, float y, float size) const;      // 0x802219CC
    bool Contains(unsigned int id) const {                            // 0x80221CBC
        for (int i = 0; i < (int)mLines.size(); i++) {
            if (id == mLines[i].mId) {
                return true;
            }
        }
        return false;
    }
    bool IsFull() const { return (int)mLines.size() >= mMaxLineNum - 1; }  // 0x80220620
    void Clear() { mLines.clear(); }                                       // 0x8022492C

    const Column* mColumns;     // +0x00
    int mColumnNum;             // +0x04
    std::vector<Line> mLines;   // +0x08
    int mMaxLineNum;            // +0x14
};

// The pages of text that the debug menu shows for an event, sizeof 0x78. Part of the Manager.
class DebugInfo {
public:
    DebugInfo();  // 0x80221E08

    void Draw(int page);  // 0x80221F54

private:
    void Init();

    static void DrawFrame(DebugInfo* info);         // 0x80221FA4
    static void DrawSequence(DebugInfo* info);      // 0x80222AD0
    static void DrawCuts(DebugInfo* info);          // 0x8022354C
    static void DrawActions(DebugInfo* info);       // 0x80223A10
    static void DrawMotions(DebugInfo* info);       // 0x80224184
    static void DrawCharaMotions(DebugInfo* info);  // 0x80224638

    bool IsNewAction(const Action* action, unsigned int id, int page) const;  // 0x802238D0
    // 0x80223F50
    void AddMotion(Action* action, int motionNo, float speed, int startFrame, int isLoop, int isUpper);

    int mPage;                          // +0x00
    float mX;                           // +0x04
    float mY;                           // +0x08
    float mSize;                        // +0x0C: of a letter
    int mCutId;                         // +0x10: of the last lines, -1 at the start
    DebugTable mActions;                // +0x14
    DebugTable mMotions;                // +0x2C
    DebugTable mCharaMotions;           // +0x44
    void (*mDraw[6])(DebugInfo* info);  // +0x5C
    int mUnk74;                         // +0x74
};

}  // namespace Event

#endif  // EVENT_DEBUGINFO_H
