#pragma once
#ifndef ATN_POSTFXDAMAGE_H
#define ATN_POSTFXDAMAGE_H

namespace atn {

class PostFxDamage {
public:
    virtual PostFxDamage* Destroy(int flag);
    virtual int GetObjectType();
    virtual void Render();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();
};

}  // namespace atn

#endif  // ATN_POSTFXDAMAGE_H
