#include "atn/Shader.h"

#include <stdio.h>

#include "MemoryTag.h"
#include "atn/Crc.h"
#include "atn/ErrorMessage.h"
#include "atn/MindowsFolder.h"
#include "std/algorithm_more.h"

extern "C" GXCompare fn_800D1C60(int func);  // 0x800D1C60: comparison of the exporter to the one of the GX

namespace atn {

Shader::Shader(LH_Model* model, const MaterialChunk* chunk) : mChunk(chunk) {
    mSlots.Create(mChunk->mTextureNameNum, MEMORY_TAG_6);
    mSlotNo.Create(mChunk->mTextureNameNum, MEMORY_TAG_6, "");
    for (unsigned int i = 0; i < mSlots.size(); i++) {
        const char* name = mChunk->mTextureNames[i];
        MaterialTexture::Type type = MaterialTexture::fn_8007B078(name);
        if (type == MaterialTexture::TYPE_NONE) {
            char text[256];
            sprintf(text, "Shader '%s' has invalid texture '%s'\n", mChunk->mName, name);
            text[255] = 0;
            ErrorMessage::instance_->AddError(text);
        }
        Slot slot;
        slot.mType = type;
        slot.mDefault = 0;
        slot.mMap = i;
        const char* file = Material::fn_80081C34(type);
        if (file != 0) {
            MaterialTexture* texture = new (MEMORY_TAG_6, "", "", 0) MaterialTexture(-1);
            slot.mDefault = texture;
            texture->fn_8007AB38(mChunk, i);
            texture->fn_8007C018(file, 1);
            texture->fn_8007B100();
        }
        mSlots[i] = slot;
    }
    std::sort(mSlots.GetData(), mSlots.GetData() + mSlots.size());
    for (unsigned int i = 0; i < mSlots.size(); i++) {
        mSlotNo[mSlots[i].mMap] = i;
    }
}

Shader::~Shader() {}

Material* Shader::fn_800C4A90() {
    Material* material = new (MEMORY_TAG_6, "", "", 0) Material(this);
    material->mNameCrc = crc32(mChunk->mName);
    material->mShaderCrc = crc32(mChunk->mName);
    material->mUnk18 = mChunk->mUnk014;
    material->mUnk20 = mChunk->mUnk01C;
    material->mUnk1C = mChunk->mUnk018;
    for (int i = 0; i < 3; i++) {
        material->mRegColor[i].r = mChunk->mRegColors[i].r;
        material->mRegColor[i].g = mChunk->mRegColors[i].g;
        material->mRegColor[i].b = mChunk->mRegColors[i].b;
        material->mRegColor[i].a = mChunk->mRegColors[i].a;
    }
    material->mState.mFog = mChunk->mUnk07C != -1;
    material->mState.mCullBack = mChunk->mUnk064 == 2;
    material->mLighting = -1;
    material->mTextureNum = mChunk->mTexMapNum;
    material->mTextures = new (MEMORY_TAG_6, "", "", 0) MaterialTexture[mChunk->mTexMapNum];
    for (int i = 0; i < material->mTextureNum; i++) {
        material->mTextures[i].fn_8007AB38(mChunk, i);
    }
    material->mMatSrc = mChunk->mChannels[0].mMatSrc;
    material->mSpecSrc = mChunk->mChannels[1].mMatSrc;
    material->mAmbSrc = mChunk->mChannels[0].mAmbSrc;
    material->mUnk51 = mChunk->mChannels[1].mAmbSrc;
    material->mChannel.r = mChunk->mSwapTables[3].r;
    material->mChannel.g = mChunk->mSwapTables[3].g;
    material->mChannel.b = mChunk->mSwapTables[3].b;
    material->mChannel.a = mChunk->mSwapTables[3].a;
    material->mReflectivity = mChunk->mUnk054.r / 255.0f;
    material->mState.mBlend = mChunk->mBlendMode == 1;
    material->mState.mAlphaTest = fn_800D1C60(mChunk->mAlphaFunc) != GX_ALWAYS;
    material->mState.mAlphaRef = mChunk->mAlphaRef;
    material->mState.mAlphaFunc = fn_800D1C60(mChunk->mAlphaFunc);
    material->mState.mDepthTest = mChunk->mDepthTest;
    material->mState.mDepthFunc = fn_800D1C60(mChunk->mDepthFunc);
    material->mState.mDepthWrite = mChunk->mDepthWrite;
    material->fn_80081D00();
    return material;
}

ShaderLod::ShaderLod() : mRefCount(0) {}

ShaderLod::~ShaderLod() {}

void ShaderLod::fn_800C4ECC(Shader* shader, float distance) {
    std::vector<Entry>::iterator it = mShaders.begin();
    std::vector<Entry>::iterator end = mShaders.end();
    for (; it != end; ++it) {
        if (distance < it->mDistance) {
            break;
        }
    }
    Entry entry;
    entry.mShader = shader;
    entry.mDistance = distance;
    mShaders.insert(it, entry);
}

void ShaderLod::fn_800C4F38(Material** material) const {
    *material = mShaders[0].mShader->fn_800C4A90();
}

void ShaderLod::fn_800C4F70(MindowsFolder* parent) {
    MindowsFolder* folder = parent->AddFolder(mShaders[0].mShader->mChunk->mName);
    folder->AddInt("RefCount", &mRefCount, 0, 10000000, 0, 0, 0);
    for (unsigned int i = 0; i < mShaders.size(); i++) {
        folder->AddFloat(mShaders[i].mShader->mChunk->mName, &mShaders[i].mDistance, 0.0f, 10000.0f, 1.0f, 0, 0);
    }
    // Not used, but the game creates and destroys a vector of structs here (0x800C5030).
    std::vector<Entry> shaders;
}

}  // namespace atn
