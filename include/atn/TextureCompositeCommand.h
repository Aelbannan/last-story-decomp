#pragma once
#ifndef ATN_TEXTURECOMPOSITECOMMAND_H
#define ATN_TEXTURECOMPOSITECOMMAND_H

namespace atn {
struct TextureObject;
class TextureCompositeCommand {
public:
    virtual ~TextureCompositeCommand() {}
    virtual void Execute();
};

}  // namespace atn
#endif  // ATN_TEXTURECOMPOSITECOMMAND_H
