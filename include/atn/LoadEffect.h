#ifndef ATN_LOADEFFECT_H
#define ATN_LOADEFFECT_H

#include "atn/LoadCore.h"
#include "atn/Texture.h"

#include <string.h>

namespace atn {

class ModelBase;

// Element of the effect file, sizeof 0x138.
struct EffectEntry {
    char mName[0x80];            // +0x00: model or texture file
    char mName80[0x84];          // +0x80: second file: material of the model or second texture
    unsigned int mType104;       // +0x104: 1 model, 2 two textures, otherwise one texture
    unsigned char mUnk108[0x30]; // +0x108
};

// Resource of an effect of type 2, sizeof 0x60 (allocated at 0x80473634).
struct EffectTexturePair {
    Texture mTexture0;  // +0x00
    Texture mTexture1;  // +0x30
};

// What 0x804732DC creates for each element; the type is in the element.
union EffectResource {
    ModelBase* mModel;
    EffectTexturePair* mTextures;
    Texture* mTexture;
};

// Contents of the file, sizeof 0x44: cleared with memset by the constructor of LoadEffect. The name is descriptive.
struct EffectSub {
    unsigned int mUnk00[2];      // +0x00
    unsigned int mCount;         // +0x08
    EffectEntry* mEntries;       // +0x0C
    unsigned char mUnk10[0x24];  // +0x10
    EffectResource* mResults;    // +0x34
    unsigned char mUnk38[0xC];   // +0x38
};

class LoadEffect : public LoadCore {
public:
    explicit LoadEffect(const char* name) : LoadCore(name), mUnkA0(0) { memset(&mSub, 0, sizeof(mSub)); }
    virtual ~LoadEffect();
    virtual void VFunc01();

    EffectSub mSub;  // +0x5C
    int mUnkA0;      // +0xA0
};

} // namespace atn

#endif // ATN_LOADEFFECT_H
