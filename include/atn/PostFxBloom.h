#pragma once
#ifndef ATN_POSTFXBLOOM_H
#define ATN_POSTFXBLOOM_H

namespace atn {

class PostFxBloom {
public:
    virtual PostFxBloom* Destroy(int flag);
    virtual int GetObjectType();
    virtual void Render();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();
};

}  // namespace atn

#endif  // ATN_POSTFXBLOOM_H
