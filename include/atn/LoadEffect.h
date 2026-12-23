#ifndef ATN_LOADEFFECT_H
#define ATN_LOADEFFECT_H

#include "atn/LoadCore.h"
#include "atn/Texture.h"

namespace atn {

class ModelBase;

struct EffectSub {
    unsigned int mField00; // +0x00
};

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

class LoadEffect : public LoadCore {
public:
    virtual ~LoadEffect();
    virtual void VFunc01();

    EffectSub mSub;                  // +0x5C
    unsigned int mPad60;             // +0x60
    unsigned int mCount;             // +0x64
    EffectEntry* mEntries;           // +0x68
    unsigned char mPad6C[0x24];      // +0x6C..+0x8F
    EffectResource* mResults;        // +0x90
};

} // namespace atn

#endif // ATN_LOADEFFECT_H
