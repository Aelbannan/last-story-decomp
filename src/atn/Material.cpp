#include "atn/Material.h"

#include "atn/Shader.h"

#include <algorithm>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "atn/Color.h"
#include "atn/Crc.h"
#include "atn/ErrorMessage.h"
#include "atn/File.h"
#include "atn/RenderConfig.h"
#include "atn/SimpleVector.h"
#include "atn/StringUtil.h"
#include "std/algorithm_more.h"

extern "C" GXCompare fn_800D1C60(int func);        // 0x800D1C60: comparison of the exporter to the one of the GX
extern "C" GXBlendFactor fn_800D1CD4(int factor);  // 0x800D1CD4: the same for a blend factor

extern "C" const char* fn_8007A994(const char* text, const char* delimiters, int* length) {
    int count = 0;
    const char* start = text;
    while (*start != 0 && strchr(delimiters, *start) != 0) {
        start++;
    }
    const char* end = start;
    while (*end != 0 && strchr(delimiters, *end) == 0) {
        end++;
        count++;
    }
    *length = count;
    if (count == 0) {
        return 0;
    }
    return start;
}

namespace atn {

// Words of the text file. The names of the tables are descriptive.
static const char* const PARAM_NAMES[] = {
    "Name",      "Shader",   "MatColor", "AmbColor",   "MatSrc",    "SpecSrc",   "AmbSrc",    "SpecColor",
    "SpecPower", "Fog",      "Culling",  "ShadowGen",  "ShadowRe",  "PE",        "Lighting",  "Brightness",
    "RegColor1", "RegColor2", "RegColor3", "Animation", "Shadow",   "SortPriority", 0,
};

static const char* const COLOR_SOURCE_NAMES[] = {"VtxColor", "Material"};

static const char* MODE_NAMES[] = {
    "Custom",      "Opacity",             "OpacityNoZ", "Semi",     "SemiZPrePass", "SemiZ",
    "SemiPickOut", "SemiPickOutZPrePass", "PickOut",    "Multiply", "Screen",       "Subtract",
    "Subtract2",   "Add",                 0,
};

static const char* const TEXTURE_PARAM_NAMES[] = {
    "\t\tname",    "\t\tscale",    "\t\trot",    "\t\ttrans",    "\t\twrapU",    "\t\twrapV", "\t\tmirrorU",
    "\t\tmirrorV", "\t\tindScale", "\t\tindRot", "\t\tintTrans", "\t\tindTrans", "\t\tuvset", "\t\treflectivity",
    "\t\tchannel",
};

static const char* TEXTURE_NAMES[] = {
    "TexColor1",       "TexColor2",       "TexColor3",         "TexAlpha1",         "TexAlpha2",     "TexSpec1",
    "TexSpecProj1",    "TexDiffuseProj1", "TexEmboss1",        "TexEmboss2",        "TexAmbientMap1", "TexLightMap1",
    "TexEnvironment1", "TexLightSurround1", "TexLightSurround2", "TexWaterProj1",   "TexWaterProj2", "TexWaterEmboss1",
    "TexWaterEmboss2", "TexSlimeEdge1",   "TexReflect1",       "TexFrameBuffer1",   "TexOutlineMask1", 0,
};

static const char* const SPACES = " \n\r";
static const char* const SEPARATORS = " ,=\n\r";

const float MaterialTexture::SCALE_X = 1.0f;
const float MaterialTexture::SCALE_Y = 1.0f;
const float MaterialTexture::ROTATE = 0.0f;
const float MaterialTexture::TRANS_X = 0.0f;
const float MaterialTexture::TRANS_Y = 0.0f;

// Index of a word in a table that ends with a null pointer, or -1.
static inline int FindName(const char* const* names, const char* text, int length) {
    for (int i = 0; names[i] != 0; i++) {
        int nameLength = strlen(names[i]);
        if (nameLength == length && strncmp(text, names[i], length) == 0) {
            return i;
        }
    }
    return -1;
}

// Number of a color channel from its letter.
static inline int GetChannelNo(char letter) {
    switch (letter) {
        case 'R':
        case 'r':
            return 0;
        case 'G':
        case 'g':
            return 1;
        case 'B':
        case 'b':
            return 2;
        case 'A':
        case 'a':
            return 3;
    }
    return 0;
}

MaterialTexture::MaterialTexture(int type)
    : mTexture(0), mMatrix(0), mIndMatrix(0), mType(type), mOwnsTexture(0), mWrapS(0), mWrapT(0), mMinFilter(1),
      mMagFilter(1) {}

MaterialTexture::~MaterialTexture() {
    DeleteMatrices();
    DeleteTexture();
}

void MaterialTexture::CopyMatrices(const MaterialTexture& other) {
    DeleteMatrices();
    if (other.mMatrix != 0) {
        mMatrix = new (MEMORY_TAG_6, "", "", 0) Matrix(*other.mMatrix);
    }
    if (other.mIndMatrix != 0) {
        mIndMatrix = new (MEMORY_TAG_6, "", "", 0) Matrix(*other.mIndMatrix);
    }
}

MaterialTexture& MaterialTexture::operator=(const MaterialTexture& other) {
    mMagFilter = other.mMagFilter;
    mMinFilter = other.mMinFilter;
    mName = other.mName;
    mOwnsTexture = other.mOwnsTexture;
    mTexture = other.mTexture;
    mType = other.mType;
    mWrapS = other.mWrapS;
    mWrapT = other.mWrapT;
    CopyMatrices(other);
    return *this;
}

void MaterialTexture::fn_8007AB38(const MaterialChunk* chunk, int index) {
    mType = fn_8007B078(chunk->mTextureNames[index]);
    SetScaleX(chunk->mTexMatrices[index]->mScaleX);
    SetScaleY(chunk->mTexMatrices[index]->mScaleY);
    SetRotate(chunk->mTexMatrices[index]->mRotate);
    SetTransX(chunk->mTexMatrices[index]->mTransX);
    SetTransY(chunk->mTexMatrices[index]->mTransY);
    for (int i = 0; i < chunk->mIndCount; i++) {
        if (index == chunk->mIndStages[i].mTexture) {
            SetIndScaleX(chunk->mIndMatrices[i].mScaleX);
            SetIndScaleY(chunk->mIndMatrices[i].mScaleY);
            SetIndRotate(chunk->mIndMatrices[i].mRotate);
            SetIndTransX(chunk->mIndMatrices[i].mTransX);
            SetIndTransY(chunk->mIndMatrices[i].mTransY);
        }
    }
    mWrapS = chunk->mSamplers[index]->mWrapS;
    mWrapT = chunk->mSamplers[index]->mWrapT;
    mMinFilter = chunk->mSamplers[index]->mMinFilter;
    mMagFilter = chunk->mSamplers[index]->mMagFilter;
}

MaterialTexture::Type MaterialTexture::fn_8007B078(const char* name) {
    return (Type)FindName(TEXTURE_NAMES, name, strlen(name));
}

void MaterialTexture::fn_8007B100() {
    if (mTexture != 0 && mTexture->IsValid()) {
        int minFilter;
        GXTexObj* object = &mTexture->mTexObj;
        GXInitTexObjWrapMode(object, (GXTexWrapMode)mWrapS, (GXTexWrapMode)mWrapT);
        minFilter = mMinFilter;
        int magFilter = mMagFilter;
        int maxLod = mTexture->GetNumMipLevels() - 1;
        if (maxLod > 0) {
            switch (minFilter) {
                case GX_NEAR:
                    minFilter = GX_NEAR_MIP_LIN;
                    break;
                case GX_LINEAR:
                    minFilter = GX_LIN_MIP_LIN;
                    break;
            }
        }
        int anisotropy = 0;
        int edgeLod = 0;
        if (maxLod > 0) {
            anisotropy = RenderConfig::instance_->mTexAnisotropy;
            if (anisotropy != 0) {
                edgeLod = RenderConfig::instance_->mTexEdgeLod;
            }
        }
        float lodBias = RenderConfig::instance_->mTexLodBias;
        GXInitTexObjLOD(object, (GXTexFilter)minFilter, (GXTexFilter)magFilter, 0.0f, maxLod,
                        lodBias, GX_FALSE, edgeLod, (GXAnisotropy)anisotropy);
    }
}

const char* MaterialTexture::fn_8007B260(const char* file, Material* material, const char* text) {
    int length = 0;
    int wrapU = 0;
    int wrapV = 0;
    int mirrorU = 0;
    int mirrorV = 0;
    text = fn_8007A994(text, SEPARATORS, &length);
    while (text[0] == '\t' && text[1] == '\t') {
        if (text[2] == 'M' && text[3] == 'B' && text[4] == '_') {
            text += length;
            text = fn_8007A994(text, SEPARATORS, &length);
        } else {
            switch (FindName(TEXTURE_PARAM_NAMES, text, length)) {
                case 0:
                    if (text[length + 1] == '\n' || text[length + 1] == '\r') {
                        mName.Set("");
                    } else {
                        text += length;
                        text = fn_8007A994(text, SEPARATORS, &length);
                        mName.Set(text, length);
                        std::string extension = FileGetExtension(mName.c_str());
                        if (extension.compare("") != 0) {
                            mName.Set(text, length - (extension.length() + 1));
                        }
                    }
                    break;
                case 1:
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    SetScaleX(atof(text));
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    SetScaleY(atof(text));
                    break;
                case 2:
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    SetRotate(atof(text));
                    break;
                case 3:
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    SetTransX(atof(text));
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    SetTransY(atof(text));
                    break;
                case 4:
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    wrapU = atoi(text) == 1;
                    break;
                case 5:
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    wrapV = atoi(text) == 1;
                    break;
                case 6:
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    mirrorU = atoi(text) == 1;
                    break;
                case 7:
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    mirrorV = atoi(text) == 1;
                    break;
                case 8:
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    SetIndScaleX(atof(text));
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    SetIndScaleY(atof(text));
                    break;
                case 9:
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    SetIndRotate(atof(text));
                    break;
                case 10:
                case 11:
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    SetIndTransX(atof(text));
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    SetIndTransY(atof(text));
                    break;
                case 12:
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    break;
                case 13:
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    material->mReflectivity = 255.0f * atof(text);
                    break;
                case 14: {
                    text += length;
                    text = fn_8007A994(text, SEPARATORS, &length);
                    MaterialChannel channel;
                    channel = material->GetChannel();
                    if (length == 1) {
                        int no = GetChannelNo(text[0]);
                        if (mType == 3) {
                            channel.a = no;
                        } else {
                            channel.r = channel.g = channel.b = no;
                        }
                    } else if (length == 3) {
                        channel.r = GetChannelNo(text[0]);
                        channel.g = GetChannelNo(text[1]);
                        channel.b = GetChannelNo(text[2]);
                    } else if (length == 4) {
                        channel.r = GetChannelNo(text[0]);
                        channel.g = GetChannelNo(text[1]);
                        channel.b = GetChannelNo(text[2]);
                        channel.a = GetChannelNo(text[3]);
                    }
                    material->SetChannel(channel);
                    break;
                }
            }
        }
        text += length;
        text = fn_8007A994(text, SEPARATORS, &length);
    }

    mWrapS = 0;
    if (wrapU != 0) {
        mWrapS = 1;
    } else if (mirrorU != 0) {
        mWrapS = 2;
    }
    mWrapT = 0;
    if (wrapV != 0) {
        mWrapT = 1;
    } else if (mirrorV != 0) {
        mWrapT = 2;
    }
    return text;
}

void MaterialTexture::fn_8007C018(const char* name, int arg1) {
    DeleteTexture();
    mOwnsTexture = 1;
    mTexture = new (MEMORY_TAG_6, "", "", 0) Texture;
    if (arg1 != 0) {
        mTexture->fn_800D594C(name);
    } else {
        mTexture->LoadRequest(name);
    }
}

void MaterialTexture::fn_8007C0D4(MindowsListener* listener, int** value) {
    ((MaterialTexture*)listener)->fn_8007B100();
}

void MaterialTexture::AddMindows(MindowsFolder* parent) {
    char name[256];
    sprintf(name, "%s", TEXTURE_NAMES[mType]);
    MindowsFolder* folder = parent->AddFolder(name);
    folder->AddFloat("ScaleX", &mMatrix->mScaleX, -1000.0f, 1000.0f, 0.01f, fn_8007C0D4, (MindowsListener*)this);
    folder->AddFloat("ScaleY", &mMatrix->mScaleY, -1000.0f, 1000.0f, 0.01f, fn_8007C0D4, (MindowsListener*)this);
    folder->AddFloat("Rot", &mMatrix->mRotate, -1000.0f, 1000.0f, 0.01f, fn_8007C0D4, (MindowsListener*)this);
    folder->AddFloat("TranxX", &mMatrix->mTransX, -1000.0f, 1000.0f, 0.01f, fn_8007C0D4, (MindowsListener*)this);
    folder->AddFloat("TransY", &mMatrix->mTransY, -1000.0f, 1000.0f, 0.01f, fn_8007C0D4, (MindowsListener*)this);
    folder->AddFloat("IndScaleX", &mIndMatrix->mScaleX, -1000.0f, 1000.0f, 0.01f, fn_8007C0D4, (MindowsListener*)this);
    folder->AddFloat("IndScaleY", &mIndMatrix->mScaleY, -1000.0f, 1000.0f, 0.01f, fn_8007C0D4, (MindowsListener*)this);
    folder->AddFloat("IndRot", &mIndMatrix->mRotate, -1000.0f, 1000.0f, 0.01f, fn_8007C0D4, (MindowsListener*)this);
    folder->AddFloat("IndTranxX", &mIndMatrix->mTransX, -1000.0f, 1000.0f, 0.01f, fn_8007C0D4, (MindowsListener*)this);
    folder->AddFloat("IndTransY", &mIndMatrix->mTransY, -1000.0f, 1000.0f, 0.01f, fn_8007C0D4, (MindowsListener*)this);
    // The game gives the address of a byte to these two, too.
    folder->AddInt("WrapU", (int*)&mWrapS, 0, 2, 1, fn_8007C0D4, (MindowsListener*)this);
    folder->AddInt("WrapV", (int*)&mWrapT, 0, 2, 1, fn_8007C0D4, (MindowsListener*)this);
}

MaterialAnimation::MaterialAnimation()
    : mType(-1), mTexture(0), mScaleX(0.0f), mScaleY(0.0f), mRotate(0.0f), mTransX(0.0f), mTransY(0.0f),
      mIndScaleX(0.0f), mIndScaleY(0.0f), mIndRotate(0.0f), mIndTransX(0.0f), mIndTransY(0.0f),
      mWaveX(0.0f, 0.0f, 0.0f), mWaveY(0.0f, 0.0f, 0.0f), mTimeX(0.0f), mTimeY(0.0f), mHasInd(0), mHasWave(0) {}

Material::Material(Shader* shader)
    : mNameCrc(0), mShaderCrc(0), mShader(shader), mTextures(0), mAnimations(0),
      mUnk18(ToGXColor(Color(1.0f, 1.0f, 1.0f, 1.0f))), mUnk1C(ToGXColor(Color(1.0f, 1.0f, 1.0f, 1.0f))),
      mUnk20(ToGXColor(Color(1.0f, 1.0f, 1.0f, 1.0f))), mSpecPower(0.0f), mBrightness(0),
      mReflectivity(0), mUnk40(0), mSortPriority(0), mUnk48(0), mPass(0), mTextureNum(0), mAnimationNum(0),
      mLighting(-1), mMode(0), mMatSrc(0), mSpecSrc(0), mAmbSrc(0), mUnk51(0) {
    for (int i = 0; i < 3; i++) {
        mRegColor[i].r = mUnk18.r;
        mRegColor[i].g = mUnk18.g;
        mRegColor[i].b = mUnk18.b;
        mRegColor[i].a = 0;
    }
    mState.mAlphaTest = 0;
    mState.mAlphaFunc = GX_ALWAYS;
    mState.mAlphaRef = 0;
    SetBlend(GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    mState.mCullBack = 1;
    mState.mFog = 0;
    SetDepth(1, 2, 1);
    mState.mUpdate = 3;
    fn_80081D00();
}

Material::~Material() {
    delete[] mTextures;
    delete[] mAnimations;
}

const char* Material::fn_8007C46C(const char* file, const char* text, int size) {
    char name[256];
    char shader[256];
    int length = 0;
    SimpleVector<MaterialTexture> textures;
    SimpleVector<MaterialAnimation> animations;

    const char* p = fn_8007A994(text, SPACES, &length);
    p += length;
    p = fn_8007A994(p, SEPARATORS, &length);
    while (p != 0 && p - text < size && *p == '\t') {
        if (p[1] == 'M' && p[2] == 'B' && p[3] == '_') {
            while (p[length] != '\n') {
                length++;
            }
            while (p[length] == '\n' || p[length] == '\r') {
                length++;
            }
            p += length;
            length = 0;
        } else {
            int param = FindName(PARAM_NAMES, p + 1, length - 1);
            if (param == -1) {
                MaterialTexture texture(FindName(TEXTURE_NAMES, p + 1, length - 1));
                p += length;
                p = texture.fn_8007B260(file, this, p);
                length = 0;
                textures.push_back(texture);
            } else {
                switch (param) {
                    case 0:
                        if (p[length + 1] == '\n' || p[length + 1] == '\r') {
                            strcpy(name, "");
                        } else {
                            p += length;
                            p = fn_8007A994(p, SEPARATORS, &length);
                            memcpy(name, p, length);
                            name[length] = 0;
                            mNameCrc = crc32(name);
                        }
                        break;
                    case 1:
                        if (p[length + 1] == '\n' || p[length + 1] == '\r') {
                            strcpy(shader, "");
                        } else {
                            p += length;
                            p = fn_8007A994(p, SEPARATORS, &length);
                            memcpy(shader, p, length);
                            shader[length] = 0;
                            mShaderCrc = crc32(shader);
                        }
                        break;
                    case 4: {
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        int source = FindName(COLOR_SOURCE_NAMES, p, length);
                        if (source == 0) {
                            mMatSrc = 1;
                        } else if (source == 1) {
                            mMatSrc = 0;
                        }
                        break;
                    }
                    case 5: {
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        int source = FindName(COLOR_SOURCE_NAMES, p, length);
                        if (source == 0) {
                            mSpecSrc = 1;
                        } else if (source == 1) {
                            mSpecSrc = 0;
                        }
                        break;
                    }
                    case 6: {
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        int source = FindName(COLOR_SOURCE_NAMES, p, length);
                        if (source == 0) {
                            mAmbSrc = 1;
                            mUnk51 = 1;
                        } else if (source == 1) {
                            mAmbSrc = 0;
                            mUnk51 = 0;
                        }
                        break;
                    }
                    case 2:
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mUnk18.r = 255.0f * atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mUnk18.g = 255.0f * atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mUnk18.b = 255.0f * atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mUnk18.a = 255.0f * atof(p);
                        break;
                    case 3:
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mUnk1C.r = 255.0f * atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mUnk1C.g = 255.0f * atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mUnk1C.b = 255.0f * atof(p);
                        break;
                    case 7:
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mUnk20.r = 255.0f * atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mUnk20.g = 255.0f * atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mUnk20.b = 255.0f * atof(p);
                        break;
                    case 16:
                    case 17:
                    case 18: {
                        int index = param - 16;
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mRegColor[index].r = 255.0f * atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mRegColor[index].g = 255.0f * atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mRegColor[index].b = 255.0f * atof(p);
                        break;
                    }
                    case 19: {
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        MaterialAnimation animation;
                        animation.mType = FindName(TEXTURE_NAMES, p, length);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        animation.mScaleX = atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        animation.mScaleY = atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        animation.mRotate = atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        animation.mTransX = atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        animation.mTransY = atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        animation.mIndScaleX = atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        animation.mIndScaleY = atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        animation.mIndRotate = atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        animation.mIndTransX = atof(p);
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        animation.mIndTransY = atof(p);
                        animation.mHasInd = 0.0f != animation.mIndScaleX || 0.0f != animation.mIndScaleY ||
                                            0.0f != animation.mIndRotate || 0.0f != animation.mIndTransX ||
                                            0.0f != animation.mIndTransY;
                        if (p[length] == ',') {
                            p += length;
                            p = fn_8007A994(p, SEPARATORS, &length);
                            animation.mWaveX.x = atof(p);
                            p += length;
                            p = fn_8007A994(p, SEPARATORS, &length);
                            animation.mWaveX.y = atof(p);
                            p += length;
                            p = fn_8007A994(p, SEPARATORS, &length);
                            animation.mWaveX.z = atof(p);
                            p += length;
                            p = fn_8007A994(p, SEPARATORS, &length);
                            animation.mWaveY.x = atof(p);
                            p += length;
                            p = fn_8007A994(p, SEPARATORS, &length);
                            animation.mWaveY.y = atof(p);
                            p += length;
                            p = fn_8007A994(p, SEPARATORS, &length);
                            animation.mWaveY.z = atof(p);
                            animation.mHasWave = 0.0f != animation.mWaveX.x || 0.0f != animation.mWaveX.y ||
                                                 0.0f != animation.mWaveX.z || 0.0f != animation.mWaveY.x ||
                                                 0.0f != animation.mWaveY.y || 0.0f != animation.mWaveY.z;
                        }
                        animations.push_back(animation);
                        break;
                    }
                    case 8:
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mSpecPower = atof(p);
                        break;
                    case 15: {
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        float brightness = atof(p);
                        mBrightness = 0;
                        if (brightness < 1.0f) {
                            mBrightness = 3;
                        } else if (brightness > 1.0f) {
                            if (brightness < 4.0f) {
                                mBrightness = 1;
                            } else {
                                mBrightness = 2;
                            }
                        }
                        break;
                    }
                    case 9:
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mState.mFog = std::string("ON") == std::string(p, length);
                        break;
                    case 10:
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        SetCullBack(std::string("front") == std::string(p, length));
                        break;
                    case 11:
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        break;
                    case 12:
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        break;
                    case 13: {
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        int mode = FindName(MODE_NAMES, p, length);
                        if (mode == 4 || mode == 7) {
                            mUnk48 |= 2;
                        }
                        if (mode == -1) {
                            char modeName[256];
                            char message[256];
                            mode = 1;
                            memcpy(modeName, p, length);
                            sprintf(message, "Unknown PE mode '%s' in '%s'\n", modeName, file);
                            message[255] = 0;
                            ErrorMessage::instance_->AddError(message);
                        }
                        mMode = mode;
                        fn_8007FAF0(mMode);
                        break;
                    }
                    case 14: {
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        std::string lighting(p, length);
                        mLighting = lighting == "OFF" ? 0 : lighting == "ON" ? 3 : 2;
                        break;
                    }
                    case 20:
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        if (std::string("Project") == std::string(p, length)) {
                            mUnk48 |= 1;
                        }
                        break;
                    case 21:
                        p += length;
                        p = fn_8007A994(p, SEPARATORS, &length);
                        mSortPriority = atoi(p);
                        break;
                }
            }
        }
        p += length;
        p = fn_8007A994(p, SEPARATORS, &length);
    }

    std::sort(textures.begin(), textures.end());
    mTextureNum = textures.size();
    mTextures = mTextureNum == 0 ? 0 : new (MEMORY_TAG_6, "", "", 0) MaterialTexture[mTextureNum];
    for (int i = 0; i < mTextureNum; i++) {
        mTextures[i] = textures[i];
    }
    mAnimationNum = animations.size();
    mAnimations = mAnimationNum == 0 ? 0 : new (MEMORY_TAG_6, "", "", 0) MaterialAnimation[mAnimationNum];
    for (int i = 0; i < mAnimationNum; i++) {
        mAnimations[i] = animations[i];
        int type = mAnimations[i].mType;
        mAnimations[i].mTexture = FindTexture(type);
    }
    fn_80081080(shader);
    fn_80081D00();
    return p;
}

void Material::fn_8007FAF0(int mode) {
    switch (mode) {
        case 0:
            break;
        case 1:
            mState.mAlphaTest = 0;
            mState.mBlend = 0;
            SetDepth(1, 2, 1);
            break;
        case 2:
            mState.mAlphaTest = 0;
            mState.mBlend = 0;
            SetDepth(1, 2, 0);
            break;
        case 3:
            mState.mAlphaTest = 0;
            SetBlend(GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
            SetDepth(1, 2, 0);
            break;
        case 4:
            mState.mAlphaTest = 0;
            SetBlend(GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
            SetDepth(1, 3, 0);
            break;
        case 5:
            mState.mAlphaTest = 0;
            SetBlend(GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
            SetDepth(1, 2, 1);
            break;
        case 6:
            SetAlphaTest(GX_GREATER, 0);
            SetBlend(GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
            SetDepth(1, 2, 0);
            break;
        case 7:
            SetAlphaTest(GX_GREATER, 0);
            SetBlend(GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
            SetDepth(1, 3, 0);
            break;
        case 8:
            mState.mBlend = 0;
            SetAlphaTest(GX_GREATER, 128);
            SetDepth(1, 2, 1);
            break;
        case 13:
            mState.mAlphaTest = 0;
            SetBlend(GX_BL_SRCALPHA, GX_BL_ONE);
            SetDepth(1, 2, 0);
            break;
        case 9:
            mState.mAlphaTest = 0;
            SetBlend(GX_BL_ZERO, GX_BL_SRCCLR);
            SetDepth(1, 2, 0);
            break;
        case 10:
            mState.mAlphaTest = 0;
            SetBlend(9, GX_BL_ONE);  // 9 does not fit into the field, 1 (GX_BL_ONE) is left
            SetDepth(1, 2, 0);
            break;
        case 11:
            mState.mAlphaTest = 0;
            SetBlend(GX_BL_ZERO, GX_BL_INVSRCALPHA);
            SetDepth(1, 2, 0);
            break;
        case 12:
            mState.mAlphaTest = 0;
            SetBlend(GX_BL_ZERO, GX_BL_INVSRCCLR);
            SetDepth(1, 2, 0);
            break;
    }
    mMode = mode;
    fn_80081D00();
}

void Material::fn_8007FE5C(const MaterialChunk* chunk) {
    int func = fn_800D1C60(chunk->mDepthFunc);
    mState.mDepthTest = chunk->mDepthTest;
    mState.mDepthFunc = func;
    mState.mDepthWrite = chunk->mDepthWrite;
    int src = fn_800D1CD4(chunk->mBlendSrc);
    int dst = fn_800D1CD4(chunk->mBlendDst);
    if (chunk->mUnk074 != 0 || chunk->mBlendMode == 1) {
        SetBlend(src, dst);
    } else {
        mState.mBlend = 0;
    }
    int alphaFunc = GX_ALWAYS;
    switch (chunk->mAlphaFunc) {
        case 0:
            alphaFunc = GX_NEVER;
            break;
        case 1:
            alphaFunc = GX_LESS;
            break;
        case 2:
            alphaFunc = GX_LEQUAL;
            break;
        case 3:
            alphaFunc = GX_EQUAL;
            break;
        case 4:
            alphaFunc = GX_GREATER;
            break;
        case 5:
            alphaFunc = GX_GEQUAL;
            break;
        case 6:
            alphaFunc = GX_NEQUAL;
            break;
        case 7:
            alphaFunc = GX_ALWAYS;
            break;
    }
    SetAlphaTest(alphaFunc, chunk->mAlphaRef);
    fn_80081D00();
}

void Material::fn_80080048(float time) {
    MaterialTexture* texture;
    float x, y, width, height;
    for (int i = 0; i < mAnimationNum; i++) {
        MaterialAnimation& animation = mAnimations[i];
        texture = animation.mTexture;
        if (texture == 0) {
            continue;
        }
        x = texture->GetTransX() + animation.mTransX * RenderConfig::GetInstance()->GetFrameStep();
        width = texture->GetScaleX();
        if (animation.mHasWave) {
            animation.mTimeX = fmodf(animation.mTimeX + time, 6.2831855f / animation.mWaveX.y);
            float wave = animation.mWaveX.x * (float)sin(animation.mWaveX.y * animation.mTimeX + animation.mWaveX.z);
            x += wave;
        }
        if (x < 0.0f) {
            x += width;
        }
        if (x > width) {
            x -= width;
        }
        texture->SetTransX(x);

        y = texture->GetTransY() + animation.mTransY * RenderConfig::GetInstance()->GetFrameStep();
        height = texture->GetScaleY();
        if (animation.mHasWave) {
            animation.mTimeY = fmodf(animation.mTimeY + time, 6.2831855f / animation.mWaveY.y);
            float wave = animation.mWaveY.x * (float)sin(animation.mWaveY.y * animation.mTimeY + animation.mWaveY.z);
            y += wave;
        }
        if (y < 0.0f) {
            y += height;
        }
        if (y > height) {
            y -= height;
        }
        texture->SetTransY(y);

        if (animation.mHasInd) {
            x = texture->GetIndTransX() + animation.mIndTransX * RenderConfig::GetInstance()->GetFrameStep();
            if (x < 0.0f) {
                x += texture->GetIndScaleX();
            }
            if (x > texture->GetIndScaleX()) {
                x -= texture->GetIndScaleX();
            }
            texture->SetIndTransX(x);

            y = texture->GetIndTransY() + animation.mIndTransY * RenderConfig::GetInstance()->GetFrameStep();
            if (y < 0.0f) {
                y += texture->GetIndScaleY();
            }
            if (y > texture->GetIndScaleY()) {
                y -= texture->GetIndScaleY();
            }
            texture->SetIndTransY(y);
        }
    }
}

int Material::fn_800804D0(int type) const {
    for (int i = 0; i < mTextureNum; i++) {
        int textureType = mTextures[i].mType;
        if (textureType == type) {
            return i;
        }
        if (textureType > type) {
            return -1;
        }
    }
    return -1;
}

MaterialTexture* Material::fn_80080528(int type) const {
    for (int i = 0; i < mTextureNum; i++) {
        int textureType = mTextures[i].mType;
        if (textureType == type) {
            return &mTextures[i];
        }
        if (textureType > type) {
            return 0;
        }
    }
    return 0;
}

void Material::fn_80080584(const Material* other) {
    mNameCrc = other->mNameCrc;
    mMatSrc = other->mMatSrc;
    mSpecSrc = other->mSpecSrc;
    mAmbSrc = other->mAmbSrc;
    mUnk51 = other->mUnk51;
    mUnk18 = other->mUnk18;
    mUnk1C = other->mUnk1C;
    mUnk20 = other->mUnk20;
    mRegColor[0] = other->mRegColor[0];
    mRegColor[1] = other->mRegColor[1];
    mRegColor[2] = other->mRegColor[2];
    mMode = other->mMode;
    mSpecPower = other->mSpecPower;
    mBrightness = other->mBrightness;
    mLighting = other->mLighting;
    mTextureNum = other->mTextureNum;
    mTextures = new (MEMORY_TAG_6, "", "", 0) MaterialTexture[mTextureNum];
    for (int i = 0; i < mTextureNum; i++) {
        const MaterialTexture& from = other->mTextures[i];
        MaterialTexture& to = mTextures[i];
        to.mName = from.mName;
        to.mType = from.mType;
        to.CopyMatrices(from);
        to.mWrapS = from.mWrapS;
        to.mWrapT = from.mWrapT;
        to.mMinFilter = from.mMinFilter;
        to.mMagFilter = from.mMagFilter;
    }
    mAnimationNum = other->mAnimationNum;
    mAnimations = mAnimationNum == 0 ? 0 : new (MEMORY_TAG_6, "", "", 0) MaterialAnimation[mAnimationNum];
    for (int i = 0; i < mAnimationNum; i++) {
        mAnimations[i] = other->mAnimations[i];
        int type = mAnimations[i].mType;
        mAnimations[i].mTexture = FindTexture(type);
    }
    mReflectivity = other->mReflectivity;
    mChannel = other->mChannel;
    mState = other->mState;
    mUnk48 = other->mUnk48;
    mPass = other->mPass;
    mSortPriority = other->mSortPriority;
    if (mMode == 0) {
        fn_8007FE5C(mShader->mChunk);
    }
}

void Material::fn_80080B34(const MaterialChunk* chunk) {
    for (int i = 0; i < mTextureNum; i++) {
        mTextures[i].mName.Set(chunk->mTextureNames[i]);
    }
}

void Material::fn_80080C20(const std::string& path, const boost::function<Texture*(const std::string&)>& find) {
    for (int i = 0; i < mTextureNum; i++) {
        std::string name(mTextures[i].mName.c_str());
        Texture* texture = 0;
        if (!find.empty()) {
            texture = find(name);
        }
        if (texture != 0) {
            mTextures[i].SetTexture(texture);
        } else if (name != "") {
            char file[256];
            if (name == "bake_tex") {
                sprintf(file, "data/texture/sys_gray.texture");
            } else {
                sprintf(file, "%s/textures/%s.texture", path.c_str(), name.c_str());
            }
            mTextures[i].fn_8007C018(file, 0);
        }
    }
}

void Material::fn_80081080(char* shader) {
    if (FindTexture(5) != 0) {
        strcat(shader, "_Spec");
    }
    if (FindTexture(1) != 0) {
        strcat(shader, "_MT");
    }
    if (FindTexture(10) != 0) {
        strcat(shader, "_AMB");
    }
    if (FindTexture(3) != 0) {
        strcat(shader, "_Alpha");
    }
    if (FindTexture(11) != 0) {
        strcat(shader, "_LM");
    }
    if (FindTexture(12) != 0) {
        strcat(shader, "_RF");
    }
    if (FindTexture(13) != 0) {
        strcat(shader, "_LS");
    }
    if (FindTexture(20) != 0) {
        strcat(shader, "_RFX");
    }
    if (FindTexture(21) != 0) {
        strcat(shader, "_FB");
    }
    if (lbl_8087EFE0->fn_800C5F5C(shader) == 0) {
        char message[256];
        sprintf(message, "WARNING Shader was not found '%s'\n", shader);
        message[255] = 0;
        ErrorMessage::instance_->AddError(message);
    }
    mShaderCrc = crc32(shader);
    if (RenderConfig::instance_->mUnk050 != 0) {
        if (FindTexture(0) != 0) {
            mShaderCrc = crc32("default");
        } else {
            mShaderCrc = crc32("color");
        }
    }
}

void Material::fn_80081514(float x, float y) {
    for (int i = 0; i < mTextureNum; i++) {
        mTextures[i].SetTransX(x);
        mTextures[i].SetTransY(y);
    }
}

unsigned int Material::fn_800816A8() const {
    return mState.mBlend;
}

void Material::fn_800816B4(MindowsFolder* parent, const char* name) {
    char title[256];
    if (name != 0) {
        sprintf(title, "%s", name);
    } else {
        sprintf(title, "%s:%08x", mShader->mChunk->mName, mNameCrc);
    }
    title[31] = 0;
    MindowsFolder* folder = parent->AddFolder(title);
    MindowsListener* listener = (MindowsListener*)this;
    folder->AddUInt("Mat Color", (unsigned int*)&mUnk18, 0, 0xFFFFFFFF, 1, fn_80081BCC, listener);
    folder->AddUInt("Spec Color", (unsigned int*)&mUnk20, 0, 0xFFFFFFFF, 1, fn_80081BCC, listener);
    folder->AddUInt("Amb Color", (unsigned int*)&mUnk1C, 0, 0xFFFFFFFF, 1, fn_80081BCC, listener);
    folder->AddUInt("Reg0 Color", (unsigned int*)&mRegColor[0], 0, 0xFFFFFFFF, 1, fn_80081BCC, listener);
    folder->AddUInt("Reg1 Color", (unsigned int*)&mRegColor[1], 0, 0xFFFFFFFF, 1, fn_80081BCC, listener);
    folder->AddUInt("Reg2 Color", (unsigned int*)&mRegColor[2], 0, 0xFFFFFFFF, 1, fn_80081BCC, listener);
    folder->AddInt("Brightness", &mBrightness, 0, 3, 1, fn_80081BCC, listener);
    folder->AddInt("Reflectivity", &mReflectivity, 0, 255, 1, fn_80081BCC, listener);
    for (int i = 0; i < mTextureNum; i++) {
        mTextures[i].AddMindows(folder);
    }
    if (mAnimationNum != 0) {
        MindowsFolder* animationsFolder = folder->AddFolder("Animations");
        for (int i = 0; i < mAnimationNum; i++) {
            char animationName[256];
            sprintf(animationName, "%s", TEXTURE_NAMES[mAnimations[i].mType]);
            MindowsFolder* animationFolder = animationsFolder->AddFolder(animationName);
            animationFolder->AddFloat("TransX", &mAnimations[i].mTransX, -100.0f, 100.0f, 0.01f, 0, 0);
            animationFolder->AddFloat("TransY", &mAnimations[i].mTransY, -100.0f, 100.0f, 0.01f, 0, 0);
            animationFolder->AddFloat("IndTransX", &mAnimations[i].mIndTransX, -100.0f, 100.0f, 0.01f, 0, 0);
            animationFolder->AddFloat("IndTransY", &mAnimations[i].mIndTransY, -100.0f, 100.0f, 0.01f, 0, 0);
        }
    }
}

void Material::fn_80081BCC(MindowsListener* listener, int** value) {}

void Material::fn_80081BD0() {
    for (int i = 0; i < mTextureNum; i++) {
        mTextures[i].fn_8007B100();
    }
}

const char* Material::fn_80081C34(int type) {
    switch (type) {
        case 6:
            return "data/texture/specular.texture";
        case 7:
            return "data/texture/diffuse.texture";
        case 10:
            return "data/texture/sys_white.texture";
        case 12:
            return "data/texture/sys_white.texture";
        case 13:
            return "data/texture/lightsurround.texture";
        case 14:
            return "data/texture/lightsurround2.texture";
        case 15:
        case 16:
            return "data/texture/waterproj.texture";
        case 8:
        case 9:
        case 17:
        case 18:
            return "data/texture/wateremboss.texture";
        case 19:
            return "data/texture/slime_edge.texture";
        case 20:
        case 21:
        case 22:
            return "data/texture/sys_white.texture";
    }
    return 0;
}

void Material::fn_80081D00() {
    int pass = 0;
    if (mState.mBlend) {
        pass |= 2;
    } else {
        pass |= 1;
    }
    if (FindTexture(21) != 0) {
        pass |= 4;
    }
    if (FindTexture(20) != 0) {
        pass |= 8;
    }
    mPass = pass;
}

}  // namespace atn
