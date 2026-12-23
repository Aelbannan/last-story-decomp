#pragma once
#ifndef EVENT_NODE_H
#define EVENT_NODE_H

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

    const char* GetUnk04() const { return mUnk04.GetText(); }  // name of a Sequence (0x8036BAA0)

private:
    NodeOwnedPtr mUnk04;  // +0x04
};

}  // namespace Event

#endif  // EVENT_NODE_H
