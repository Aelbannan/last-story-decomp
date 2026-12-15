#pragma once
#ifndef ATN_POSTFXDOF_H
#define ATN_POSTFXDOF_H

namespace atn {

class PostFxDof {
public:
    virtual PostFxDof* Destroy(int flag);
    virtual int GetObjectType();
    virtual void Render();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();
};

}  // namespace atn

#endif  // ATN_POSTFXDOF_H
