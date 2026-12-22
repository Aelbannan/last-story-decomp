#pragma once
#ifndef ATN_POSTFXMOTIONBLUR_H
#define ATN_POSTFXMOTIONBLUR_H

namespace atn {

class PostFxMotionBlur {
public:
    virtual ~PostFxMotionBlur();
    virtual int GetObjectType();
    virtual void Render();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();
};

}  // namespace atn

#endif  // ATN_POSTFXMOTIONBLUR_H
