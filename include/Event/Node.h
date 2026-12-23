#pragma once
#ifndef EVENT_NODE_H
#define EVENT_NODE_H

#include "MemoryTag.h"

#include <string.h>

// Empty text for a pointer that is not set. The name is unknown; 0x80220168 uses it too.
extern "C" char lbl_8087EF00[1];

namespace Event {

class NodeOwnedPtr {
public:
    NodeOwnedPtr() : mPtr(0) {}
    ~NodeOwnedPtr() {
        if (mPtr != 0) {
            delete[] mPtr;
            mPtr = 0;
        }
    }

    // Inlined at 0x80576B08.
    void Set(const char* text) {
        int length = text != 0 ? strlen(text) : 0;
        if (text != 0 && length != 0) {
            char* copy = new (MEMORY_TAG_1, "", "", 0) char[length + 1];
            memcpy(copy, text, length);
            copy[length] = 0;
            Clear();
            mPtr = copy;
        } else {
            Clear();
        }
    }
    void Clear() {
        if (mPtr != 0) {
            delete[] mPtr;
            mPtr = 0;
        }
    }

    // Inlined in 0x8036BAA0; the name is descriptive.
    const char* GetText() const { return mPtr != 0 ? mPtr : lbl_8087EF00; }

private:
    char* mPtr;
};

// Common base of Sequence, Cut, Channel, Section, Label and Action, sizeof 0x8 (destructor 0x80537784).
class Node {
public:
    Node() {}
    virtual ~Node() {}

    void SetName(const char* name) { mName.Set(name); }
    const char* GetName() const { return mName.GetText(); }  // 0x8036BAA0

private:
    NodeOwnedPtr mName;  // +0x04
};

}  // namespace Event

#endif  // EVENT_NODE_H
