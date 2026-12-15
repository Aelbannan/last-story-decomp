#pragma once
#ifndef ATN_POSTFXCOLORMATRIX_H
#define ATN_POSTFXCOLORMATRIX_H

namespace atn {

class PostFxColorMatrix {
public:
    virtual PostFxColorMatrix* Destroy(int flag);
    virtual int GetObjectType();
    virtual void Render();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();
};

}  // namespace atn

#endif  // ATN_POSTFXCOLORMATRIX_H
