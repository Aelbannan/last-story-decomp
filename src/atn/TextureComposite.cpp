#include "atn/TextureComposite.h"
#include "atn/EffectManager.h"

extern "C" void fn_800BDB58(atn::EffectManagerDebugGlobal*, atn::TextureComposite*, float, int);
extern "C" atn::EffectManagerDebugGlobal* lbl_8087EFB4;
extern "C" const float lbl_80881208;
namespace atn {

TextureComposite* TextureComposite::Destroy(int flag) {
    if (this != 0) {
        TextureCompositeSlot* slot = &mSlot14;
        if (slot != 0) {
            if (slot != 0) {
                if (slot != 0) {
                    if (slot != 0) {
                        if (slot->mEntry != 0) {
                            int value = slot->mField;
                            slot->mField = value - (int)value;
                            ::operator delete(slot->mEntry);
                        }
                    }
                }
            }
        }
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

void TextureComposite::Setup(int arg2, int arg3) {
    mField08 = arg3;
    mField0C = arg2;
    mField04 = 0;
    fn_800BDB58(lbl_8087EFB4, this, lbl_80881208, 1);
}

int TextureComposite::GetTreeType() {
    return 1;
}

void TextureComposite::Update() {}

}  // namespace atn
