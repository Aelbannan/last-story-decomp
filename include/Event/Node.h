#pragma once
#ifndef EVENT_NODE_H
#define EVENT_NODE_H

// Frees a heap block (0x80084C24). The class in the symbol is not the real owner of the function.
extern "C" void ReleaseExtra__Q25Event14PoseExtraOwnerFv(char* ptr);

namespace Event {

class NodeOwnedPtr {
public:
    NodeOwnedPtr() : mPtr(0) {}
    ~NodeOwnedPtr() {
        if (mPtr != 0) {
            ReleaseExtra__Q25Event14PoseExtraOwnerFv(mPtr);
            mPtr = 0;
        }
    }

private:
    char* mPtr;
};

// Common base of Sequence, Cut, Channel, Section, Label and Action, sizeof 0x8 (destructor 0x80537784).
class Node {
public:
    Node() {}
    virtual ~Node() {}

private:
    NodeOwnedPtr mUnk04;  // +0x04
};

}  // namespace Event

#endif  // EVENT_NODE_H
