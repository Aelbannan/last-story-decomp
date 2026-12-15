#pragma once
#ifndef ATN_TEXTURECOMPOSITECOPYALPHA_H
#define ATN_TEXTURECOMPOSITECOPYALPHA_H
#include "atn/TextureCompositeCommand.h"

namespace atn {
class TextureCompositeCopyAlpha : public TextureCompositeCommand {
public:
    virtual ~TextureCompositeCopyAlpha();
    virtual void Execute();
private:
    TextureObject* mTexture;
    float mColorR;
    float mColorG;
    float mColorB;
    float mColorA;
};

}  // namespace atn
#endif  // ATN_TEXTURECOMPOSITECOPYALPHA_H
