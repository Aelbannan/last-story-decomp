#pragma once
#ifndef ATN_TEXTURECOMPOSITECOPY_H
#define ATN_TEXTURECOMPOSITECOPY_H
#include "atn/TextureCompositeCommand.h"

namespace atn {
class TextureCompositeCopy : public TextureCompositeCommand {
public:
    virtual ~TextureCompositeCopy();
    virtual void Execute();
private:
    TextureObject* mTexture;
    float mColorR;
    float mColorG;
    float mColorB;
    float mColorA;
};

}  // namespace atn
#endif  // ATN_TEXTURECOMPOSITECOPY_H
