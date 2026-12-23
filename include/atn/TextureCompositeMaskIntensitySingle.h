#pragma once
#ifndef ATN_TEXTURECOMPOSITEMASKINTENSITYSINGLE_H
#define ATN_TEXTURECOMPOSITEMASKINTENSITYSINGLE_H
#include "atn/TextureCompositeCommand.h"

namespace atn {
class TextureCompositeMaskIntensitySingle : public TextureCompositeCommand {
public:
    virtual ~TextureCompositeMaskIntensitySingle();
    virtual void Execute();
private:
    _GXTexObj* mTexture;
    _GXTexObj* mMaskTexture;
    _GXTexObj* mIntensityTexture;
    float mMaskColorR;
    float mMaskColorG;
    float mMaskColorB;
    float mMaskColorA;
    float mIntensityColorR;
    float mIntensityColorG;
    float mIntensityColorB;
    float mIntensityColorA;
};

}  // namespace atn
#endif  // ATN_TEXTURECOMPOSITEMASKINTENSITYSINGLE_H
