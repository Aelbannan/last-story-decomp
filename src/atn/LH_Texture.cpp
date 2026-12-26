#include "atn/LH_Texture.h"

#include "atn/ChunkFile.h"
#include "atn/LoadTexture.h"
#include "atn/Loader.h"
#include "atn/TextureChunk.h"

namespace atn {

LoadTexture::~LoadTexture() {}

void LoadTexture::VFunc01() {
    if (mState == 2) {
        SetState(3);
        ChunkFile file;
        file.fn_804714B0(mBuffer, mBufferSize, ChunkFile::Callback(), 0);
        DCFlushRange(mBuffer, mBufferSize);
    }
}

void LH_Texture::fn_80478158(GXTexObj* object, GXTexWrapMode wrapS, GXTexWrapMode wrapT) const {
    if (mCore != 0) {
        const TextureChunk* chunk = GetFirstChunk<TextureChunk>(mCore->mBuffer);
        GXInitTexObj(object, chunk->mImage, chunk->mWidth, chunk->mHeight, chunk->mFormat, wrapS, wrapT, GX_FALSE);
    }
}

unsigned int LH_Texture::GetNumMipLevels() const {
    return mCore != 0 ? GetFirstChunk<TextureChunk>(mCore->mBuffer)->mMipLevelNum : 0;
}

void LH_Texture::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadTexture>(name, 1);
}

} // namespace atn
