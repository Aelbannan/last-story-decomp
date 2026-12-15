#pragma once
#ifndef ATN_TEXTURECOMPOSITE_H
#define ATN_TEXTURECOMPOSITE_H

namespace atn {

struct TextureCompositeEntry {
    char mPad[4];
};

struct TextureCompositeSlot {
    TextureCompositeEntry* mEntry;
    volatile int mField;
};

class TextureComposite {
public:
    virtual TextureComposite* Destroy(int flag);
    virtual int GetObjectType();
    virtual void Render();
    virtual int GetTreeType();
    virtual void Update();
    virtual void EmptySlot5();
    void Setup(int arg2, int arg3);

private:
    char mPad00[0x0];
    int mField04;
    int mField08;
    int mField0C;
    char mPad10[0x4];
    TextureCompositeSlot mSlot14;
};

}  // namespace atn

#endif  // ATN_TEXTURECOMPOSITE_H
