#pragma once
#ifndef ATN_AABBTREE_H
#define ATN_AABBTREE_H

namespace atn {

class AABBTree {
public:
    virtual void Destroy(int flag);
    virtual int GetObjectType();
    virtual void EmptySlot2();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();
};

}  // namespace atn

#endif  // ATN_AABBTREE_H
