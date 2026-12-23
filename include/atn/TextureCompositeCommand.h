#pragma once
#ifndef ATN_TEXTURECOMPOSITECOMMAND_H
#define ATN_TEXTURECOMPOSITECOMMAND_H

struct _GXTexObj;

namespace atn {
class TextureCompositeCommand {
public:
    virtual ~TextureCompositeCommand() {}
    virtual void Execute();
};

}  // namespace atn
#endif  // ATN_TEXTURECOMPOSITECOMMAND_H
