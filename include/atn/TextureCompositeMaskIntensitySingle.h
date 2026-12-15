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
    TextureObject* mTexture;
    TextureObject* mMaskTexture;
    TextureObject* mIntensityTexture;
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
