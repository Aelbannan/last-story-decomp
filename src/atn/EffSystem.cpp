#include "atn/EffSystem.h"

#include "atn/EffectManager.h"
#include "atn/Frustum.h"
#include "atn/MatrixUtil.h"
#include "atn/ModelInstance.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/Sphere.h"

#include <math.h>
#include <stdlib.h>

// Lists of the effects, in the next source file. A list is the pointer to its first element.
extern "C" {
// Puts num elements of the given size into the second list and clears the first.
void fn_8023793C(atn::eff::NB_LINK** used, atn::eff::NB_LINK** free, atn::eff::NB_LINK* items, int size, int num);
// Moves the first free element to the end of the first list. With steal it takes the oldest used one if none is free.
atn::eff::NB_LINK* fn_80237B8C(atn::eff::NB_LINK** used, atn::eff::NB_LINK** free, int steal);
// Moves an element from one list to the front of another.
void fn_80237C88(atn::eff::NB_LINK** from, atn::eff::NB_LINK** to, atn::eff::NB_LINK* node);
}

int fn_8004FF58(const atn::Frustum* frustum, const atn::Sphere& sphere);

#define EFF_MIN(a, b) ((a) < (b) ? (a) : (b))
// The larger one of two values. The game computes the arguments again for the result.
#define EFF_MAX(a, b) ((a) > (b) ? (a) : (b))

namespace atn {
namespace eff {

// Corner of a rectangle or of a trail, sizeof 0x14. The name is descriptive.
struct Vertex {
    Vector3 mPosition;  // +0x00
    float mU;           // +0x0C
    float mV;           // +0x10
};

}  // namespace eff
}  // namespace atn

// Drawing lists of the effects, in the next source file.
extern "C" {
// Reserves vertices, 0 if there are not enough left.
atn::eff::Vertex* fn_80234C84(int num);
// Adds a strip of vertices.
void fn_80236B84(int num, const atn::eff::Vertex* vertices, atn::Texture* texture, atn::Texture* texture2,
                 const atn::Color* color,
                 unsigned int flags, float arg6, int billboard, const atn::Matrix3x4* view, const atn::Scene* scene);
// Adds a model.
void fn_80236FFC(const atn::Matrix3x4* matrix, atn::ModelBase* model, const atn::Color* color, unsigned int flags,
                 const float* arg4, const atn::Matrix3x4* view, const atn::Scene* scene);
}

namespace atn {
namespace eff {

// Values for the effects that are started next.
static const EffFile* sFile;      // 0x8087F360
static const void* sKey;          // 0x8087F364
static int sSkipSteps;            // 0x8087F368, steps that a new emitter does at once
static int sSkipStepsBase;        // 0x8087F36C
static unsigned int sUnk2C;       // 0x8087F370, for Emitter::mUnk2C

static float sStep = 1.0f;        // 0x8087DBE0, frames of the current step
static int sFullStep = 1;         // 0x8087DBE4, 0 while the step does not complete a frame
static int sGroup = -1;           // 0x8087DBE8
static unsigned int sLastId = 1;  // 0x8087DBEC, number of the last effect

static Matrix3x4 sMatrix;                                         // 0x807C8290
static Locator sLocator(Locator::TYPE_MATRIX, &sMatrix, 0, 0);  // 0x807C82C0

enum CurveKind {
    CURVE_SIZE = 0,
    CURVE_COLOR = 3,
    CURVE_ALPHA = 6,
    CURVE_VELOCITY = 7,
    CURVE_10 = 10,
    CURVE_POSITION = 12,
    CURVE_ROTATION = 15,
    CURVE_18 = 18,
    CURVE_19 = 19
};

// Bits of EffectSub::mCurveFlags.
enum CurveFlag {
    CURVE_FLAG_POSITION = 1,
    CURVE_FLAG_ROTATION = 2,
    CURVE_FLAG_SIZE = 4,
    CURVE_FLAG_VELOCITY = 8,
    CURVE_FLAG_COLOR = 0x10,
    CURVE_FLAG_ALPHA = 0x20,
    CURVE_FLAG_40 = 0x40,
    CURVE_FLAG_80 = 0x80,
    CURVE_FLAG_100 = 0x100
};

// Random value between two others.
inline float Random(float min, float max) {
    return (max - min) * (rand() % 1001 / 1000.0f) + min;
}
// Random value with the given largest absolute value.
inline float Random(const float& range) {
    if (0.0f != range) {
        return Random(-range, range);
    }
    return 0.0f;
}

inline Vector3 Multiply(const Vector3& a, const Vector3& b) {
    return Vector3(a.x * b.x, a.y * b.y, a.z * b.z);
}

inline void SetMatrix(Matrix3x4& matrix, const Vector3& position, const Vector3& rotation) {
    Matrix3x4 result;
    PSMTXConcat(TransMatrix(position).m, EulerMatrixYXZ(rotation).m, result.m);
    matrix = result;
}

// Limits all parts of a color to 0 to 1.
inline void ClampColor(Color& color) {
    if (color.r < 0.0f) {
        color.r = 0.0f;
    } else if (color.r > 1.0f) {
        color.r = 1.0f;
    }
    if (color.g < 0.0f) {
        color.g = 0.0f;
    } else if (color.g > 1.0f) {
        color.g = 1.0f;
    }
    if (color.b < 0.0f) {
        color.b = 0.0f;
    } else if (color.b > 1.0f) {
        color.b = 1.0f;
    }
    if (color.a < 0.0f) {
        color.a = 0.0f;
    } else if (color.a > 1.0f) {
        color.a = 1.0f;
    }
}

// Largest absolute value of the three parts.
inline float GetMaxAbs(const Vector3& v) {
    return EFF_MAX((float)__fabs(v.x), EFF_MAX((float)__fabs(v.y), (float)__fabs(v.z)));
}

inline int GetIndex(const EffectSub* sub, const EffectParam* param) {
    return param - sub->mParams;
}

inline bool HasCurve(const EffectSub* sub, int index, unsigned int flag) {
    return (sub->mCurveFlags[index] & flag) == flag;
}
// Which parts of the color have curves: 0 none, 1 one half, 2 the color and the alpha.
inline int GetColorCurves(unsigned int flags) {
    return (flags >> 4 & 1) + (flags >> 5 & 1);
}

inline bool IsGroup(const EfpInstance* efp, const void* key, int group) {
    return efp->mKey == key && (efp->mGroup == group || group == -2);
}

int fn_8022D328(const Emitter* emitter, int arg1);
int fn_8022D790(Vector4* rect, const EffectEntry* entry, int time, int life, int* randomFrame, int frame);
void fn_8022C9C8(const Locator* locator, const Matrix3x4* local, Matrix3x4* matrix, Vector3* position,
                 unsigned int flags);
void fn_8022DD1C(Emitter* emitter, NB_PTCL* particle, const Matrix3x4* view, const Matrix3x4* inverseView,
                 const Scene* scene);
int fn_80230780(const EffectSub* sub, Emitter* emitter, const EffectParam* param, NB_PTCL* particle, float time);
void fn_80230F3C(Emitter* emitter, NB_PTCL* particle);
void fn_80231508(NB_PTCL* particle);
void fn_80231754(Emitter* emitter, NB_PTCL* particle, const Matrix3x4* matrix);
int fn_8023193C(Emitter* emitter, const EffectParam* param, NB_PTCL* particle, const Vector3* oldPosition,
                const Matrix3x4* matrix, int isNew);
float fn_8023329C(int kind, int index, const EffectSub* sub, float time, float value, int multiply);
void fn_80233348(Vector3* position, NB_PTCL* particle, int index, const Emitter* emitter);
void fn_802334E0(Vector3* rotation, NB_PTCL* particle, int index, const Emitter* emitter);
void fn_80233678(Vector3* size, NB_PTCL* particle, int index, const Emitter* emitter);
void fn_80233810(Vector3* value, NB_PTCL* particle, int index, const Emitter* emitter);
void fn_802339A8(Vector3* velocity, NB_PTCL* particle, int index, const Emitter* emitter);
void fn_80233B40(Color* color, NB_PTCL* particle, int index, const Emitter* emitter);
void fn_80233D74(NB_PTCL* particle, const EffectParam* param);

// 0x8022B850
void NB_EFF_DIRECTOR::fn_8022B850(int emitterNum, int particleNum, int efpNum) {
    mEmitterNum = emitterNum;
    mEmitters = new (MEMORY_TAG_7, "", "", 0) Emitter[emitterNum];
    mParticleNum = particleNum;
    mParticles = new (MEMORY_TAG_7, "", "", 0) NB_PTCL[particleNum];
    mEfpNum = efpNum;
    mEfps = new (MEMORY_TAG_7, "", "", 0) EfpInstance[efpNum];
    mTrails.Create(64, 288);
    fn_8023793C(&mUsedEmitters, &mFreeEmitters, mEmitters, sizeof(Emitter), mEmitterNum);
    for (int i = 0; i < mParticleNum; i++) {
        FreeTrail(&mParticles[i]);
        mParticles[i].mTexture = 0;
    }
    fn_8023793C(&mUnk1C, &mFreeParticles, mParticles, sizeof(NB_PTCL), mParticleNum);
}

// 0x8022BEAC
void NB_EFF_DIRECTOR::fn_8022BEAC(unsigned int num) {
    mTrails.Create(64, num);
}

// 0x8022C2A0
void NB_EFF_DIRECTOR::fn_8022C2A0() {
    if (mEmitters != 0) {
        delete[] mEmitters;
        mEmitters = 0;
        mEmitterNum = 0;
    }
    mFreeEmitters = 0;
    mUsedEmitters = 0;
    if (mParticles != 0) {
        for (int i = 0; i < mParticleNum; i++) {
            FreeTrail(&mParticles[i]);
            mParticles[i].mTexture = 0;
        }
        delete[] mParticles;
        mParticles = 0;
        mParticleNum = 0;
    }
    mFreeParticles = 0;
    mUnk1C = 0;
    if (mEfps != 0) {
        delete[] mEfps;
        mEfps = 0;
        mEfpNum = 0;
    }
}

// 0x8022C3F0: removes what has ended and counts what is left for drawing.
extern "C" void fn_8022C3F0(NB_EFF_DIRECTOR* director) {
    director->mUsedEmitterNum = 0;
    director->mUsedParticleNum = 0;
    director->mTrailNum = 0;
    director->mVertexNum = 0;
    director->mModelNum = 0;
    director->mUnk64 = 0;
    Emitter* emitter = director->GetFirstEmitter();
    while (emitter != 0) {
        Emitter* next = static_cast<Emitter*>(emitter->mNext);
        if (emitter->mDelete != 0) {
            NB_PTCL* particle = static_cast<NB_PTCL*>(emitter->mParticles);
            while (particle != 0) {
                NB_PTCL* nextParticle = static_cast<NB_PTCL*>(particle->mNext);
                director->FreeTrail(particle);
                particle->mTexture = 0;
                particle->mFlags = 0;
                fn_80237C88(&emitter->mParticles, &director->mFreeParticles, particle);
                director->mUsedParticleNum++;
                particle = nextParticle;
            }
            emitter->mFlags &= ~(Emitter::FLAG_8000 | 1);
            fn_80237C88(&director->mUsedEmitters, &director->mFreeEmitters, emitter);
            director->mUsedEmitterNum++;
        } else {
            NB_PTCL* particle = static_cast<NB_PTCL*>(emitter->mParticles);
            while (particle != 0) {
                NB_PTCL* nextParticle = static_cast<NB_PTCL*>(particle->mNext);
                if ((particle->mFlags & NB_PTCL::FLAG_DEAD) == NB_PTCL::FLAG_DEAD) {
                    director->FreeTrail(particle);
                    particle->mTexture = 0;
                    particle->mFlags = 0;
                    fn_80237C88(&emitter->mParticles, &director->mFreeParticles, particle);
                    director->mUsedParticleNum++;
                } else {
                    if ((particle->mFlags & NB_PTCL::FLAG_8) == NB_PTCL::FLAG_8 &&
                        (emitter->mParam->mFlags & 0x20000) != 0 && sFullStep != 0) {
                        if (particle->mTrail.mPoints != 0) {
                            particle->mTrail.PushBack(particle->mPoint);
                        }
                        while (particle->mTrail.mCount > (particle->mScale.y > 0.0f ? particle->mScale.y : 0.0f)) {
                            particle->mTrail.PopFront();
                        }
                    }
                    particle->mFlags = (particle->mFlags | NB_PTCL::FLAG_2) & ~NB_PTCL::FLAG_8;
                    director->mUsedParticleNum++;
                    if ((emitter->mParam->mFlags & 0x20000) != 0) {
                        director->mTrailNum++;
                        int division = EFF_MAX((int)emitter->mParam->mSize.z, 1);
                        director->mVertexNum += division * particle->mTrail.mCount * 2;
                    } else if (emitter->mSub->mEntries[emitter->mParam->mEntry].mType104 == 1) {
                        director->mModelNum++;
                    } else {
                        director->mVertexNum += 4;
                    }
                }
                particle = nextParticle;
            }
            emitter->mUnkCC = emitter->mUnkC8;
            emitter->mFlags |= Emitter::FLAG_8000;
            emitter->mFlags &= ~Emitter::FLAG_4000;
            switch (emitter->mParam->mFlags & 0x30000000) {
                case 0x10000000:
                    director->mUnk64 |= 1;
                    break;
                case 0x20000000:
                    director->mUnk64 |= 2;
                    break;
                case 0x30000000:
                    director->mUnk64 |= 4;
                    break;
            }
            if ((emitter->mFlags & Emitter::FLAG_8) == Emitter::FLAG_8) {
                director->mUnk64 |= 8;
            }
            director->mUsedEmitterNum++;
        }
        emitter = next;
    }
    // Keeps 128 particles free: every third one of the effects that may lose some is taken away.
    if (director->mUsedParticleNum >= director->mParticleNum - 128) {
        int freed = 0;
        Emitter* emitter = director->GetFirstEmitter();
        while (emitter != 0) {
            if ((emitter->mFlags & 0x40) == 0x40) {
                NB_PTCL* particle = static_cast<NB_PTCL*>(emitter->mParticles);
                int i = 0;
                while (particle != 0) {
                    NB_PTCL* nextParticle = static_cast<NB_PTCL*>(particle->mNext);
                    if (0.0f != particle->mLife && i % 3 == 0) {
                        director->FreeTrail(particle);
                        particle->mTexture = 0;
                        particle->mFlags = 0;
                        fn_80237C88(&emitter->mParticles, &director->mFreeParticles, particle);
                        freed++;
                    }
                    particle = nextParticle;
                    i++;
                    if (director->mUsedParticleNum - freed < director->mParticleNum - 128) {
                        break;
                    }
                }
            }
            emitter = static_cast<Emitter*>(emitter->mNext);
            if (director->mUsedParticleNum - freed < director->mParticleNum - 128) {
                break;
            }
        }
    }
}

// 0x8022C9C8: places a matrix with a locator; flag 0x40 takes over the largest scale of a matrix.
void fn_8022C9C8(const Locator* locator, const Matrix3x4* local, Matrix3x4* matrix, Vector3* position,
                 unsigned int flags) {
    Matrix3x4 unused;
    Matrix3x4 identity;
    if (local == 0) {
        SetIdentity(identity);
        local = &identity;
    }
    if (matrix == 0) {
        matrix = &unused;
    }
    switch (locator->mType) {
        case Locator::TYPE_CAMERA: {
            Matrix3x4 base;
            const Camera& camera = RenderManager::instance_->mCamera;
            if ((locator->mFlags & 1) != 0) {
                base = TransMatrix(camera.mPosition);
            } else {
                SetMatrix(base, camera.mPosition, camera.mUnk2C);
            }
            *matrix = base * *local;
            break;
        }
        case Locator::TYPE_NODE: {
            if ((locator->mFlags & 1) != 0) {
                *matrix =
                    TransMatrix(GetTranslation(static_cast<const LocatorNode*>(locator->mSource)->mMatrix)) * *local;
            } else {
                *matrix = static_cast<const LocatorNode*>(locator->mSource)->mMatrix * *local;
            }
            break;
        }
        case Locator::TYPE_KEEP:
            break;
        case Locator::TYPE_MATRIX: {
            if ((locator->mFlags & 1) != 0) {
                Matrix3x4 base = TransMatrix(GetTranslation(*static_cast<const Matrix3x4*>(locator->mSource)));
                if ((flags & 0x40) != 0) {
                    Vector3 scale = GetScale(*static_cast<const Matrix3x4*>(locator->mSource));
                    float maxScale = EFF_MAX(scale.x, EFF_MAX(scale.y, scale.z));
                    base = base * ScaleMatrix(Vector3(maxScale, maxScale, maxScale));
                }
                *matrix = base * *local;
            } else {
                *matrix = *static_cast<const Matrix3x4*>(locator->mSource) * *local;
            }
            break;
        }
        case Locator::TYPE_POSITION: {
            *matrix = TransMatrix(*static_cast<const Vector3*>(locator->mSource)) * *local;
            break;
        }
        default:
            *matrix = *local;
            break;
    }
    if (position != 0) {
        *position = GetTranslation(*matrix);
    }
}

// 0x8022D078
void NB_EFF_DIRECTOR::fn_8022D078(float step) {
    float rest = step * RenderConfig::instance_->mFrameStep;
    sStep = 1.0f;
    sFullStep = 1;
    while (rest > 0.0f) {
        mUnk68++;
        if (rest < 1.0f) {
            sStep = rest;
            mTime += rest;
            if (mTime < 1.0f) {
                sFullStep = 0;
            }
            mTime = fmod(mTime, 1.0);
            rest = 0.0f;
        } else {
            rest -= 1.0f;
        }
        float currentStep = sStep;
        Emitter* emitter = GetFirstEmitter();
        while (emitter != 0) {
            sStep = currentStep * emitter->mStepScale;
            if ((emitter->mFlags & Emitter::FLAG_2) == Emitter::FLAG_2 || emitter->mDelete != 0 ||
                ((emitter->mFlags & Emitter::FLAG_80) == Emitter::FLAG_80 &&
                 (emitter->mFlags & Emitter::FLAG_4000) != Emitter::FLAG_4000)) {
                emitter = static_cast<Emitter*>(emitter->mNext);
                continue;
            }
            Vector3 position = emitter->mPosition;
            fn_8022C9C8(&emitter->mLocator, &emitter->mMatrix, &sMatrix, &emitter->mPosition, emitter->mParam->mFlags);
            position = position - emitter->mPosition;
            fn_802301EC(emitter, emitter->mParam, &sMatrix);
            fn_80231754(emitter, static_cast<NB_PTCL*>(emitter->mParticles), &sMatrix);
            Emitter* next = static_cast<Emitter*>(emitter->mNext);
            if ((emitter->mUnk1A & 0x7F) == 0 && emitter->mParticles == 0) {
                Emitter::Kill(emitter);
            } else {
                emitter->mTime += sStep;
                if (emitter->mTime >= emitter->mLocator.mLife && emitter->mLocator.mLife >= 0) {
                    emitter->mLocator.mType = Locator::TYPE_NONE;
                    emitter->mMatrix = sMatrix;
                    emitter->mLocator.mLife = -1;
                }
            }
            emitter = next;
        }
    }
}

// 0x8022D328: is it drawn in the current layer.
int fn_8022D328(const Emitter* emitter, int arg1) {
    if ((emitter->mFlags & Emitter::FLAG_4) == Emitter::FLAG_4 ||
        (emitter->mFlags & Emitter::FLAG_8000) != Emitter::FLAG_8000) {
        return 0;
    }
    if (emitter->mUnk38 != arg1) {
        return 0;
    }
    unsigned int flags = emitter->mParam->mFlags;
    unsigned int layer = flags & 0x30000000;
    switch (RenderManager::instance_->mKind) {
        case 4:
            if ((emitter->mFlags & Emitter::FLAG_8) != Emitter::FLAG_8) {
                return 0;
            }
            if ((flags & 0xC0000000) == 0x40000000 || (flags & 0xC0000000) == 0x80000000) {
                return 0;
            }
            break;
        case 6:
            if ((emitter->mFlags & Emitter::FLAG_10) == Emitter::FLAG_10) {
                return 0;
            }
            if (layer != 0x10000000) {
                return 0;
            }
            break;
        case 18:
            if ((emitter->mFlags & Emitter::FLAG_10) == Emitter::FLAG_10) {
                return 0;
            }
            if (layer != 0x20000000) {
                return 0;
            }
            break;
        case 19:
            if ((emitter->mFlags & Emitter::FLAG_10) == Emitter::FLAG_10) {
                return 0;
            }
            if (layer != 0x30000000) {
                return 0;
            }
            break;
        default:
            if ((emitter->mFlags & Emitter::FLAG_10) == Emitter::FLAG_10) {
                return 0;
            }
            if (layer != 0) {
                return 0;
            }
            break;
    }
    return 1;
}

// 0x8022D478
void NB_EFF_DIRECTOR::fn_8022D478(int arg1) {
    RenderManager* manager = RenderManager::instance_;
    Emitter* emitter = GetFirstEmitter();
    while (mBusy != 0) {
    }
    mBusy = 1;
    Matrix3x4 view = manager->mCamera.mViewMtx;
    Matrix3x4 inverseView = manager->mCamera.mInverseViewMtx;
    for (; emitter != 0; emitter = static_cast<Emitter*>(emitter->mNext)) {
        if (emitter->mParticles == 0 || !fn_8022D328(emitter, arg1)) {
            continue;
        }
        Sphere sphere;
        sphere.mCenter = emitter->mPosition;
        sphere.mRadius = emitter->mUnkCC;
        const Scene* scene = RenderManager::instance_->mScene;
        Sphere sceneSphere;
        if (RenderManager::instance_->mKind == 4) {
            scene = RenderManager::instance_->fn_800C122C(sceneSphere);
            if (scene == 0) {
                scene = RenderManager::instance_->mScene;
            }
            sceneSphere = sphere;
            PSMTXMultVec(scene->mUnk124.m, (const Vec*)&sphere.mCenter, (Vec*)&sphere.mCenter);
        }
        if (!fn_8004FF58(&manager->mCamera.mFrustum, sphere)) {
            continue;
        }
        if (RenderManager::instance_->mKind == 4) {
            view = manager->mCamera.mViewMtx * scene->mUnk124;
            inverseView = GetInverse(view);
        } else if ((emitter->mParam->mFlags & 4) == 4) {
            scene = RenderManager::instance_->fn_800C122C(sceneSphere);
            if (scene == 0) {
                scene = RenderManager::instance_->mScene;
            }
        }
        emitter->mFlags |= Emitter::FLAG_4000;
        for (NB_PTCL* particle = static_cast<NB_PTCL*>(emitter->mParticles); particle != 0;
             particle = static_cast<NB_PTCL*>(particle->mNext)) {
            if ((particle->mFlags & NB_PTCL::FLAG_2) == NB_PTCL::FLAG_2) {
                fn_8022DD1C(emitter, particle, &view, &inverseView, scene);
            }
        }
    }
    mBusy = 0;
}

// 0x8022D754
extern "C" void fn_8022D754(EffectEntry* entry) {
    entry->mUnk10C = entry->mFrameNum * entry->mTexRect[2];
}

// 0x8022D790: the part of the texture that is shown at a time, returns the number of the frame.
int fn_8022D790(Vector4* rect, const EffectEntry* entry, int time, int life, int* randomFrame, int frame) {
    int num = entry->mFrameNum;
    rect->x = entry->mTexRect[0];
    rect->y = entry->mTexRect[1];
    rect->z = entry->mTexRect[2];
    rect->w = entry->mTexRect[3];
    if (num <= 1) {
        return 0;
    }
    int loop = time / num;
    int step = time - loop * num;
    if (entry->mUnk130 > 0.0f && loop >= entry->mUnk130) {
        step = num - 1;
    }
    float rate = (float)step / (float)num;
    int type = entry->mAnimeType == 5 ? 0 : entry->mAnimeType;
    switch (type) {
        case 2:
            rate *= 2.0f;
            rate = 1.0f - rate;
            rate = 1.0f - (rate < 0.0f ? -rate : rate);
            break;
        case 3:
            rate *= 2.0f;
            rate = 0.5f * (1.0f + (float)cos((float)M_PI * (1.0f + rate)));
            break;
        case 1:
            rate = 0.5f * (1.0f + (float)cos((float)M_PI * (1.0f + rate)));
            break;
        default:
            rate = 1.0f - rate;
            rate = 1.0f - (rate < 0.0f ? -rate : rate);
            break;
    }
    int current = (int)(entry->mFrameNum * rate);
    if (type == 6) {
        current = entry->mFrameNum - current;
    }
    if (entry->mFrameNum == current) {
        current = entry->mFrameNum - 1;
    }
    if (type == 4) {
        if (*randomFrame != step) {
            *randomFrame = current;
            step = rand() % entry->mFrameNum;
        }
    } else {
        step = (*randomFrame + current) % entry->mFrameNum;
    }
    rect->x += step * (entry->mUnk10C / entry->mFrameNum);
    if (rect->x >= 1.0f) {
        int row = (int)rect->x;
        rect->x -= row;
        rect->y += rect->w * row;
    }
    return step;
}

// 0x8022DA70: makes a new particle; time is its share of the particles made together, 0 to 1.
int NB_EFF_DIRECTOR::fn_8022DA70(const EffectSub* sub, Emitter* emitter, const EffectParam* param, float time) {
    NB_PTCL* particle = static_cast<NB_PTCL*>(fn_80237B8C(&emitter->mParticles, &mFreeParticles, 0));
    if (particle == 0) {
        return 0;
    }
    particle->mTime = 0.0f;
    particle->mFlags = 0;
    fn_8022C9C8(&sLocator, 0, &particle->mMatrix, &particle->mUnk74, param->mFlags);
    particle->mMatrix.fn_8010F668();
    particle->mUnk8C.Set(0.0f, 0.0f, 0.0f);
    particle->mUnk68.Set(0.0f, 0.0f, 0.0f);
    if (!fn_80230780(sub, emitter, param, particle, time)) {
        particle->mFlags |= NB_PTCL::FLAG_DEAD;
        return 0;
    }
    particle->mUnk74 += particle->mUnk68 * particle->mMatrix;
    particle->mPosition = particle->mUnk74 + particle->mUnk8C;
    fn_80231508(particle);
    if ((param->mFlags & 0x20000) != 0) {
        particle->mTrail.Init(mTrails.Alloc(), 64);
        particle->mPoint.Set(particle->mPosition, particle->mRotation.x, particle->mScale.x);
    } else {
        FreeTrail(particle);
    }
    particle->mFlags |= NB_PTCL::FLAG_8;
    return (int)particle;
}

// 0x8022DD1C: puts a particle into the drawing lists.
void fn_8022DD1C(Emitter* emitter, NB_PTCL* particle, const Matrix3x4* view, const Matrix3x4* inverseView,
                 const Scene* scene) {
    const EffectParam* param = emitter->mParam;
    if ((param->mUnk25C & 2) != 0) {
        Vector3 distance = GetTranslation(*inverseView) - particle->mPosition;
        if (distance.fn_8000D3A4() > param->mUnk260 + param->mUnk264) {
            return;
        }
    }
    if ((emitter->mFlags & 0x20) == 0x20) {
        particle->mUnk10 |= 0x400000;
    } else {
        particle->mUnk10 &= ~0x400000;
    }
    if ((emitter->mFlags & 0x100) == 0x100) {
        particle->mUnk10 |= 0x800000;
    } else {
        particle->mUnk10 &= ~0x800000;
    }
    const EffectEntry* entry = particle->mEntry;
    float centerX = entry->mCenter[0];
    float centerY = entry->mCenter[1];
    Vector4 rect;
    rect.x = particle->mTexRect.x;
    rect.y = particle->mTexRect.y;
    rect.z = particle->mTexRect.z;
    rect.w = particle->mTexRect.w;
    Color color(emitter->mColor.r * particle->mColor.r, emitter->mColor.g * particle->mColor.g,
                emitter->mColor.b * particle->mColor.b, emitter->mColor.a * particle->mColor.a);
    Vector3 position;
    if (0.0f != param->mUnk60) {
        Vector3 direction = GetTranslation(*inverseView) - particle->mPosition;
        direction.fn_800F7FF0();
        position = direction * param->mUnk60;
        position += particle->mPosition;
    } else {
        position = particle->mPosition;
    }
    int billboard = 0;
    if ((param->mFlags & 0x10) == 0) {
        rect.x += rect.z;
        rect.z = -rect.z;
    }
    if ((param->mFlags & 0x20) == 0) {
        rect.y += rect.w;
        rect.w = -rect.w;
    }
    Matrix3x4 matrix;
    if ((param->mFlags & 1) != 0) {
        Matrix3x4 rotation;
        if ((param->mFlags & 0x80000) != 0) {
            rotation = fn_8030CA38(particle->mRotation);
        } else if ((param->mFlags & 0x100000) != 0) {
            rotation = EulerMatrix(particle->mRotation);
        } else {
            rotation = EulerMatrixYXZ(particle->mRotation);
        }
        if ((param->mFlags & 0x800) != 0) {
            Vector3 direction = particle->mDirection;
            DirectionToRotation(direction);
            Matrix3x4 directionMatrix = EulerMatrixYXZ(direction);
            PSMTXConcat(directionMatrix.m, rotation.m, rotation.m);
        }
        if (param->mGround != 0) {
            Matrix3x4 roll;
            PSMTXRotAxisRad(roll.m, (const Vec*)&particle->mRollAxis, particle->mRollAngle);
            PSMTXConcat(roll.m, rotation.m, rotation.m);
        }
        matrix = particle->mMatrix * rotation;
        matrix.SetTranslation(position);
        centerX = 1.0f - centerX;
    } else if ((param->mFlags & 0x200) != 0) {
        matrix = EulerMatrixYXZ(
            Vector3(0.0f, RenderManager::instance_->mCamera.mUnk2C.y, -particle->mRotation.z));
        rect.x += rect.z;
        rect.z = -rect.z;
        matrix.SetTranslation(position);
        if ((param->mFlags & 0x40) != 0) {
            Vector3 scale = GetScale(particle->mMatrix);
            float maxScale = EFF_MAX(scale.x, EFF_MAX(scale.y, scale.z));
            matrix.Scale(maxScale, maxScale, maxScale);
        }
    } else if ((param->mFlags & 0x400) != 0) {
        Matrix3x4 rotation = EulerMatrixYXZ(
            Vector3(0.0f, RenderManager::instance_->mCamera.mUnk2C.y, -particle->mRotation.z));
        rect.x += rect.z;
        rect.z = -rect.z;
        matrix = particle->mMatrix * rotation;
        matrix.SetTranslation(position);
    } else if ((param->mFlags & 0x20000) == 0) {
        matrix = *inverseView;
        if ((param->mFlags & 0x40) != 0) {
            Vector3 scale = GetScale(particle->mMatrix);
            float maxScale = EFF_MAX(scale.x, EFF_MAX(scale.y, scale.z));
            matrix.Scale(maxScale, maxScale, maxScale);
        }
        matrix.SetTranslation(position);
        if (0.0f != particle->mRotation.z) {
            Matrix3x4 rotation;
            PSMTXRotRad(rotation.m, 'z', particle->mRotation.z);
            matrix = matrix * rotation;
        }
        centerX = 1.0f - centerX;
        billboard = 1;
    }
    if (entry->mType104 == 1) {
        matrix.fn_8010F668();
        matrix = matrix * ScaleMatrix(particle->mScale * entry->mRadius);
        matrix.SetTranslation(position);
        fn_80236FFC(&matrix, particle->mModel, &color, particle->mUnk10, &particle->mUnkDC, view, scene);
    } else if ((param->mFlags & 0x20000) == 0x20000) {
        if (particle->mTrail.mCount > 1) {
            int division = EFF_MAX((int)param->mSize.z, 1);
            Vertex* vertices = fn_80234C84(division * particle->mTrail.mCount * 2);
            if (vertices != 0) {
                int num = 0;
                float u = rect.x;
                float v = rect.y;
                float uStep = rect.z / (particle->mTrail.mCount - 1);
                float width = 1.0f;
                Vector3 side;
                Vector3 axis;
                if ((param->mFlags & 0x40) != 0) {
                    Vector3 scale = GetScale(particle->mMatrix);
                    width = EFF_MAX(scale.x, EFF_MAX(scale.y, scale.z));
                }
                for (unsigned int i = 0; i < particle->mTrail.mCount; i++) {
                    const EffTraceInfo* points[4];
                    points[0] = &particle->mTrail[EFF_MAX((int)i - 2, 0)];
                    points[1] = &particle->mTrail[EFF_MAX((int)i - 1, 0)];
                    points[2] = &particle->mTrail[i];
                    points[3] = &particle->mTrail[EFF_MIN(i + 1, particle->mTrail.mCount - 1)];
                    Vector3 oldPosition = points[1]->mPosition;
                    float oldSize = particle->mTrail[EFF_MAX((int)i - 1, 0)].mSize;
                    float newSize = particle->mTrail[i].mSize;
                    float oldAngle = particle->mTrail[EFF_MAX((int)i - 1, 0)].mAngle;
                    float newAngle = particle->mTrail[i].mAngle;
                    for (int j = 0; j < division; j++) {
                        float rate = (float)(j + 1) / (float)division;
                        if (i == 0) {
                            rate = 1.0f;
                        }
                        Vector3 center;
                        float size;
                        float angle;
                        if (1.0f == rate) {
                            center = points[2]->mPosition;
                            size = newSize;
                            angle = newAngle;
                        } else {
                            center = fn_8028AC70(points[0]->mPosition, points[1]->mPosition, points[2]->mPosition,
                                                 points[3]->mPosition, rate);
                            size = (newSize - oldSize) * rate + oldSize;
                            angle = (newAngle - oldAngle) * rate + oldAngle;
                        }
                        size *= width;
                        if (i == 0) {
                            side = points[3]->mPosition - center;
                        } else {
                            side = center - oldPosition;
                        }
                        oldPosition = center;
                        if ((param->mFlags & 1) != 0) {
                            axis = side;
                            side = side.fn_8013C394(Vector3(0.0f, 1.0f, 0.0f));
                            if (!axis.IsZero()) {
                                side.fn_80011410(RotMatrix(axis, angle));
                            }
                        } else {
                            axis = GetTranslation(*inverseView) - center;
                            side = axis.fn_8013C394(side);
                        }
                        if (side.GetSquareLength() > 0.0f) {
                            side.fn_800F7FF0();
                        }
                        vertices[num].mPosition.Set(size * side.x + center.x, size * side.y + center.y,
                                                    size * side.z + center.z);
                        vertices[num + 1].mPosition.Set(-size * side.x + center.x, -size * side.y + center.y,
                                                        -size * side.z + center.z);
                        vertices[num].mU = u - uStep * (1.0f - rate);
                        vertices[num].mV = v + rect.w;
                        vertices[num + 1].mU = u - uStep * (1.0f - rate);
                        vertices[num + 1].mV = v;
                        num += 2;
                        if (i == 0) {
                            break;
                        }
                    }
                    u += uStep;
                }
                fn_80236B84(num, vertices, particle->mTexture, particle->mTexture2, &color, particle->mUnk10,
                            param->mUnk68, 1, view, scene);
            }
        }
    } else {
        Vertex* vertices = fn_80234C84(4);
        if (vertices != 0) {
            centerX *= entry->mRadius;
            centerY *= entry->mRadius;
            vertices[0].mPosition.Set(-particle->mScale.x * (entry->mRadius - centerX), particle->mScale.y * centerY,
                                      0.0f);
            vertices[1].mPosition.Set(-particle->mScale.x * (entry->mRadius - centerX),
                                      -particle->mScale.y * (entry->mRadius - centerY), 0.0f);
            vertices[2].mPosition.Set(particle->mScale.x * centerX, particle->mScale.y * centerY, 0.0f);
            vertices[3].mPosition.Set(particle->mScale.x * centerX,
                                      -particle->mScale.y * (entry->mRadius - centerY), 0.0f);
            vertices[0].mU = rect.x + rect.z;
            vertices[0].mV = rect.y + rect.w;
            vertices[1].mU = rect.x + rect.z;
            vertices[1].mV = rect.y;
            vertices[2].mU = rect.x;
            vertices[2].mV = rect.y + rect.w;
            vertices[3].mU = rect.x;
            vertices[3].mV = rect.y;
            vertices[0].mPosition.fn_80011410(matrix);
            vertices[1].mPosition.fn_80011410(matrix);
            vertices[2].mPosition.fn_80011410(matrix);
            vertices[3].mPosition.fn_80011410(matrix);
            fn_80236B84(4, vertices, particle->mTexture, particle->mTexture2, &color, particle->mUnk10, param->mUnk68,
                        billboard, view, scene);
        }
    }
}

// 0x8022FAC4
int NB_EFF_DIRECTOR::fn_8022FAC4(const EffectSub* sub, int index, unsigned int type, const void* source,
                        const Vector3* position, const Vector3* rotation, float scale, const Color* color,
                        unsigned int flags, int life) {
    if (sub == 0) {
        return 0;
    }
    Vector3 zero(0.0f, 0.0f, 0.0f);
    Color white(1.0f, 1.0f, 1.0f, 1.0f);
    if (position == 0) {
        position = &zero;
    }
    if (rotation == 0) {
        rotation = &zero;
    }
    if (color == 0) {
        color = &white;
    }
    int first;
    int last;
    if (index < 0) {
        first = 0;
        last = sub->mParamNum;
    } else {
        first = index;
        last = index + 1;
    }
    if (sub->mParamNum < last) {
        return 0;
    }
    sLastId++;
    if (sLastId > 100000) {
        sLastId = 1;
    }
    Emitter* firstEmitter = 0;
    for (int i = first; i < last; i++) {
        if (sub->mParamEnabled[i] == 0) {
            continue;
        }
        Emitter* emitter = static_cast<Emitter*>(fn_80237B8C(&mUsedEmitters, &mFreeEmitters, 0));
        if (emitter == 0) {
            continue;
        }
        if (firstEmitter == 0) {
            firstEmitter = emitter;
        }
        emitter->mFlags = 1;
        if (mUnk78 != 0) {
            emitter->mFlags |= 0x20;
        }
        if (mUnk7C != 0) {
            emitter->mFlags |= 0x100;
        }
        emitter->mTime = 0.0f;
        emitter->mSub = sub;
        emitter->mParam = &sub->mParams[i];
        emitter->mParticles = 0;
        emitter->mUnk1A = 1;
        emitter->mFile = sFile;
        emitter->mKey = sKey;
        emitter->mGroup = sGroup;
        emitter->mUnk2C = sUnk2C;
        emitter->mUnk30 = sLastId;
        emitter->mUnk34 = mUnk6C;
        emitter->mUnk38 = mUnk70;
        emitter->mScale = scale * emitter->mParam->mScale;
        emitter->mColor = *color;
        emitter->mLocator.mType = type;
        emitter->mLocator.mSource = source;
        emitter->mLocator.mFlags = flags;
        emitter->mLocator.mLife = life;
        SetMatrix(emitter->mMatrix, *position, *rotation);
        emitter->mStartMatrix = emitter->mMatrix;
        fn_8022C9C8(&emitter->mLocator, &emitter->mMatrix, 0, &emitter->mPosition, emitter->mParam->mFlags);
        emitter->mDelete = 0;
        emitter->mUnkC8 = 0.0f;
        emitter->mUnkCC = 0.0f;
        emitter->mSpeed = Vector3(0.0f, 0.0f, 0.0f);
        emitter->mStepScale = 1.0f;
        if (sSkipSteps > 0) {
            fn_802328EC(emitter, sSkipSteps);
        }
    }
    if (firstEmitter != 0) {
        for (unsigned int i = 0; i < sub->mEfpNum; i++) {
            if (sub->mEfpEnabled[i] == 0) {
                continue;
            }
            for (int j = 0; j < mEfpNum; j++) {
                if (mEfps[j].mSub == 0) {
                    mEfps[j].fn_802383D8(this, firstEmitter, i);
                    mEfps[j].mFile = sFile;
                    mEfps[j].SetKey(sKey, sGroup);
                    mEfps[j].mUnk30 = sUnk2C;
                    break;
                }
            }
        }
    }
    return firstEmitter != 0 ? sLastId : 0;
}

// 0x80230034
void NB_EFF_DIRECTOR::fn_80230034(const Emitter* emitter, const EffectParam* param, const Matrix3x4* matrix, int* time,
                         int* interval, int* num) {
    int newTime = *time;
    int newInterval = *interval;
    int newNum = *num;
    if ((param->mUnk25C & 1) != 0 && param->mUnk260 > 0.0f) {
        float rate = 1.0f;
        float distance = (RenderManager::instance_->mCamera.mPosition - GetTranslation(*matrix)).fn_8000D3A4();
        if (distance > param->mUnk260) {
            float value = (distance - param->mUnk260) / param->mUnk264;
            if (value > 1.0f) {
                value = 1.0f;
            }
            if (value < rate) {
                rate = value;
            }
        } else {
            rate = 0.0f;
        }
        if (rate > 0.0f) {
            float value = rate * (param->mUnk268 - 1.0f) + 1.0f;
            value *= newInterval;
            if (value > newNum) {
                value = value / newNum;
                newNum = 1;
            }
            newInterval = (int)value;
            newTime += emitter - mEmitters;
        }
    }
    *time = newTime;
    *interval = newInterval;
    *num = newNum;
}

// 0x802301EC: moves an effect and makes its new particles.
void NB_EFF_DIRECTOR::fn_802301EC(Emitter* emitter, const EffectParam* param, const Matrix3x4* matrix) {
    if ((emitter->mUnk1A & 0x7F) == 0) {
        return;
    }
    if (sFullStep == 0) {
        return;
    }
    if (!(emitter->mTime >= param->mDelay)) {
        return;
    }
    int time = (int)emitter->mTime - param->mDelay;
    if (param->mDuration > 0 && param->mDuration <= time) {
        emitter->mUnk1A &= 0x80;
    }
    if ((emitter->mUnk1A & 0x7F) == 0) {
        return;
    }
    int interval = param->mInterval >= 1 ? param->mInterval : 1;
    int num = param->mNum >= 1 ? param->mNum : 1;
    fn_80230034(emitter, param, matrix, &time, &interval, &num);
    int index = GetIndex(emitter->mSub, param);
    if ((emitter->mSub->mCurveFlags[index] & CURVE_FLAG_POSITION) == CURVE_FLAG_POSITION && param->mDuration > 0) {
        Matrix3x4 rotation = GetRotationMatrix(emitter->mStartMatrix);
        emitter->mMatrix = emitter->mStartMatrix;
        float rate = (emitter->mTime - param->mDelay) / param->mDuration;
        Vector3 move;
        move.x = fn_8023329C(CURVE_POSITION, index, emitter->mSub, rate, 0.0f, 0) -
                 fn_8023329C(CURVE_POSITION, index, emitter->mSub, 0.0f, 0.0f, 0);
        move.y = fn_8023329C(CURVE_POSITION + 1, index, emitter->mSub, rate, 0.0f, 0) -
                 fn_8023329C(CURVE_POSITION + 1, index, emitter->mSub, 0.0f, 0.0f, 0);
        move.z = fn_8023329C(CURVE_POSITION + 2, index, emitter->mSub, rate, 0.0f, 0) -
                 fn_8023329C(CURVE_POSITION + 2, index, emitter->mSub, 0.0f, 0.0f, 0);
        move *= emitter->mScale;
        move.fn_80011410(rotation);
        move += GetTranslation(emitter->mMatrix);
        emitter->mMatrix.SetTranslation(move.x, move.y, move.z);
    } else {
        Matrix3x4 rotation = emitter->mStartMatrix;
        Vector3 move = param->mEmitterSpeed;
        move *= emitter->mScale;
        rotation.fn_8010F668();
        move.fn_80011410(rotation);
        move = move * sStep;
        move += GetTranslation(emitter->mMatrix);
        emitter->mMatrix.SetTranslation(move.x, move.y, move.z);
        if (sFullStep != 0) {
            move = Multiply(GetTranslation(emitter->mMatrix), param->mEmitterSpeedScale);
            emitter->mMatrix.SetTranslation(move.x, move.y, move.z);
        }
    }
    Vector3 position = emitter->mSpeed * sStep;
    position += GetTranslation(emitter->mMatrix);
    emitter->mMatrix.SetTranslation(position.x, position.y, position.z);
    emitter->mUnkC8 = 0.0f;
    if (time % interval == 0) {
        for (int i = 0; i < num; i++) {
            fn_8022DA70(emitter->mSub, emitter, param, (float)i / (float)num);
        }
    }
}

// 0x80230780: gives a new particle its first values.
int fn_80230780(const EffectSub* sub, Emitter* emitter, const EffectParam* param, NB_PTCL* particle, float time) {
    const EffectEntry* entry = &sub->mEntries[param->mEntry];
    if (entry->mType104 == 1) {
        particle->mModel = sub->mResults[param->mEntry].mModel;
        particle->mLife = param->mLife;
        particle->mEntry = &sub->mEntries[param->mEntry];
    } else {
        particle->mEntry = entry;
        if (entry->mRandomFrame == 1) {
            particle->mUnk20 = entry->mFrameNum != 0 ? rand() % entry->mFrameNum : 0;
        } else {
            particle->mUnk20 = 0;
        }
        particle->mUnk24 = particle->mUnk20;
        if (sub->mEntries[param->mEntry].mType104 == 2) {
            particle->mTexture = &sub->mResults[param->mEntry].mTextures->mTexture0;
            particle->mTexture2 = &sub->mResults[param->mEntry].mTextures->mTexture1;
            if ((param->mFlags & 0xC0000000) == 0x80000000) {
                particle->mTexture = particle->mTexture2;
            }
        } else {
            particle->mTexture = sub->mResults[param->mEntry].mTexture;
            particle->mTexture2 = 0;
        }
        if (param->mLife == 0) {
            particle->mLife = particle->mEntry->mFrameNum * param->mAnimeSpeed;
        } else {
            particle->mLife = param->mLife;
        }
    }
    if (particle->mTexture == 0) {
        return 0;
    }
    fn_80233D74(particle, param);
    int index = GetIndex(emitter->mSub, param);
    Vector3 position;
    fn_80233348(&position, particle, index, emitter);
    position *= emitter->mScale;
    if (param->mPositionLock != 0) {
        position.y = particle->mPositionRatio[0] * position.x;
        position.z = particle->mPositionRatio[1] * position.x;
    }
    fn_802334E0(&particle->mRotation, particle, index, emitter);
    if ((param->mFlags & 1) != 0) {
        if (param->mRotationLock != 0) {
            particle->mRotation.y = particle->mRotationRatio[0] * particle->mRotation.x;
            particle->mRotation.z = particle->mRotationRatio[1] * particle->mRotation.x;
        }
    } else if ((emitter->mSub->mCurveFlags[index] & CURVE_FLAG_ROTATION) != CURVE_FLAG_ROTATION) {
        particle->mRotation.x = 0.0f;
        particle->mRotation.y = 0.0f;
        particle->mRotation.z = param->mRotation.z + particle->mRandomRotation.z;
    }
    fn_80233678(&particle->mScale, particle, index, emitter);
    particle->mScale.x *= emitter->mScale;
    particle->mScale.y *= emitter->mScale;
    particle->mScale.z *= emitter->mScale;
    if (param->mSizeLock != 0) {
        particle->mScale.y = particle->mScaleRatio[0] * particle->mScale.x;
        particle->mScale.z = particle->mScaleRatio[1] * particle->mScale.x;
    }
    if ((emitter->mSub->mCurveFlags[index] & CURVE_FLAG_40) == CURVE_FLAG_40) {
        particle->mUnkCC = fn_8023329C(CURVE_18, index, emitter->mSub, 0.0f, particle->mRandomCC, 0);
        particle->mUnkCC *= emitter->mScale;
    } else {
        particle->mUnkCC = param->mUnk1E4 + particle->mRandomCC;
        particle->mUnkCC *= emitter->mScale;
    }
    fn_80233810(&particle->mUnkD0, particle, index, emitter);
    if (param->mUnkA0 != 0) {
        particle->mUnkD0.y = particle->mRatioD0[0] * particle->mUnkD0.x;
        particle->mUnkD0.z = particle->mRatioD0[1] * particle->mUnkD0.x;
    }
    fn_802339A8(&particle->mVelocity, particle, index, emitter);
    particle->mVelocity.x *= emitter->mScale;
    particle->mVelocity.y *= emitter->mScale;
    particle->mVelocity.z *= emitter->mScale;
    if (param->mVelocityLock != 0) {
        particle->mVelocity.y = particle->mVelocityRatio[0] * particle->mVelocity.x;
        particle->mVelocity.z = particle->mVelocityRatio[1] * particle->mVelocity.x;
    }
    fn_80233B40(&particle->mColor, particle, index, emitter);
    if (param->mColorLock != 0) {
        particle->mColor.g = particle->mColorRatio[0] * particle->mColor.r;
        particle->mColor.b = particle->mColorRatio[1] * particle->mColor.r;
    }
    if ((param->mFlags & 2) == 0) {
        ClampColor(particle->mColor);
    }
    const EffectSub* curves = emitter->mSub;
    if ((curves->mCurveFlags[index] & CURVE_FLAG_100) == CURVE_FLAG_100) {
        particle->mUnkDC = fn_8023329C(CURVE_10, index, curves, 0.0f, 0.0f, 0);
        particle->mUnkE0 = fn_8023329C(CURVE_10 + 1, index, curves, 0.0f, 0.0f, 0);
    } else {
        particle->mUnkDC = 0.0f;
        particle->mUnkE0 = 0.0f;
    }
    if ((param->mFlags & 8) != 0) {
        particle->mUnk10 = 2;
    } else {
        particle->mUnk10 = 6;
    }
    if ((param->mFlags & 4) != 0) {
        particle->mUnk10 |= 0x10;
    }
    if ((param->mFlags & 0x02000000) == 0) {
        particle->mUnk10 |= 8;
    }
    if ((param->mFlags & 0x04000000) != 0) {
        particle->mUnk10 |= 0x10000;
    } else if ((param->mFlags & 0x08000000) != 0) {
        particle->mUnk10 |= 0x20000;
    }
    if ((param->mFlags & 0x100) != 0) {
        particle->mUnk10 |= 0x80;
    }
    particle->mUnk10 |= 1;
    switch (param->mFlags & 0xC0000000) {
        case 0x40000000:
            particle->mUnk10 |= 0x40000;
            break;
        case 0x80000000:
            particle->mUnk10 |= 0x80000;
            break;
    }
    switch (param->mBlendType) {
        case 1:
            particle->mUnk10 |= 0x100;
            break;
        case 2:
            particle->mUnk10 |= 0x400;
            break;
        case 3:
            particle->mUnk10 |= 0x200;
            break;
        case 4:
            particle->mUnk10 |= 0x800;
            break;
        case 5:
            particle->mUnk10 |= 0x1000;
            break;
    }
    if (sub->mEntries[param->mEntry].mType104 == 2) {
        particle->mUnk10 |= 0x200000;
    }
    particle->mUnk68 += position;
    particle->mTrail.mStart = 0;
    particle->mTrail.mCount = 0;
    particle->mDirection = Vector3(0.0f, 0.0f, 0.0f);
    particle->mRollAngle = 0.0f;
    particle->mRollAxis = Vector3(1.0f, 0.0f, 0.0f);
    return 1;
}

// 0x80230F3C: makes the radius of the effect large enough for a particle.
void fn_80230F3C(Emitter* emitter, NB_PTCL* particle) {
    const EffectEntry* entry = particle->mEntry;
    const EffectParam* param = emitter->mParam;
    float radius;
    if (entry->mType104 == 1) {
        const ModelBase* model = particle->mModel;
        float scale = GetMaxAbs(particle->mScale) * entry->mRadius;
        float size = scale * model->mBoundRadius;
        size += scale * model->mBoundCenter.fn_8000D3A4();
        switch (emitter->mLocator.mType) {
            case Locator::TYPE_NODE:
                if ((emitter->mLocator.mFlags & 1) != 1) {
                    const LocatorNode* node = static_cast<const LocatorNode*>(emitter->mLocator.mSource);
                    Vector3 nodeScale = GetScale(node->mMatrix);
                    size *= EFF_MAX(1.0f, GetMaxAbs(nodeScale));
                }
                break;
            case Locator::TYPE_MATRIX:
                if ((emitter->mLocator.mFlags & 1) != 1) {
                    const Matrix3x4* matrix = static_cast<const Matrix3x4*>(emitter->mLocator.mSource);
                    Vector3 matrixScale = GetScale(*matrix);
                    size *= EFF_MAX(1.0f, GetMaxAbs(matrixScale));
                }
                break;
        }
        radius = (particle->mPosition - emitter->mPosition).fn_8000D3A4() + fn_80011220(size);
    } else if ((param->mFlags & 0x20000) != 0) {
        radius = 0.0f;
        for (unsigned int i = 0; i < particle->mTrail.mCount; i++) {
            const EffTraceInfo& point = particle->mTrail[i];
            float size = point.mSize * particle->mEntry->mRadius;
            float distance = (point.mPosition - emitter->mPosition).fn_8000D3A4() + fn_80011220(size);
            if (distance > radius) {
                radius = distance;
            }
        }
    } else {
        float size = GetMaxAbs(particle->mScale) * entry->mRadius;
        radius = (particle->mPosition - emitter->mPosition).fn_8000D3A4() + fn_80011220(size);
    }
    radius = EFF_MAX(0.01f, radius);
    if (radius > emitter->mUnkC8) {
        emitter->mUnkC8 = radius;
    }
}

// 0x80231508: moves a particle away from the center of its rotation.
void fn_80231508(NB_PTCL* particle) {
    if (0.0f != particle->mUnkCC) {
        Matrix3x4 matrix;
        if (0.0f != particle->mUnkD0.x || 0.0f != particle->mUnkD0.y || 0.0f != particle->mUnkD0.z) {
            if (0.0f != particle->mUnkD0.x || 0.0f != particle->mUnkD0.y) {
                if (0.0f != particle->mUnkD0.x) {
                    Matrix3x4 rotationY = RotMatrix('y', particle->mUnkD0.y);
                    Matrix3x4 rotationX = RotMatrix('x', particle->mUnkD0.x);
                    matrix = rotationY * rotationX;
                } else {
                    matrix = RotMatrix('y', particle->mUnkD0.y);
                }
            } else {
                SetIdentity(matrix);
            }
            if (0.0f != particle->mUnkD0.z) {
                Matrix3x4 rotation;
                PSMTXRotRad(rotation.m, 'z', particle->mUnkD0.z);
                PSMTXConcat(rotation.m, matrix.m, matrix.m);
            }
            PSMTXConcat(particle->mMatrix.m, matrix.m, matrix.m);
        } else {
            matrix = particle->mMatrix;
        }
        particle->mPosition += Vector3(0.0f, 0.0f, particle->mUnkCC) * matrix;
    }
}

// 0x80231754: moves the particles of an effect.
void fn_80231754(Emitter* emitter, NB_PTCL* particle, const Matrix3x4* matrix) {
    const EffectParam* param = emitter->mParam;
    for (; particle != 0; particle = static_cast<NB_PTCL*>(particle->mNext)) {
        Vector3 oldPosition = particle->mPosition;
        if (param->mUnk238 < 0 || particle->mTime < param->mUnk238) {
            fn_8022C9C8(&sLocator, 0, &particle->mMatrix, &particle->mUnk74, param->mFlags);
            particle->mMatrix.fn_8010F668();
            particle->mUnk74 += particle->mUnk68 * particle->mMatrix;
            particle->mPosition = particle->mUnk74 + particle->mUnk8C;
            fn_80231508(particle);
        }
        if ((particle->mFlags & NB_PTCL::FLAG_DEAD) != NB_PTCL::FLAG_DEAD) {
            particle->mFlags |= NB_PTCL::FLAG_8;
            if (fn_8023193C(emitter, param, particle, &oldPosition, matrix, 0.0f == particle->mTime)) {
                particle->mFlags |= NB_PTCL::FLAG_DEAD;
            } else {
                particle->mTime += sStep;
                fn_80230F3C(emitter, particle);
            }
        }
    }
}

// 0x8023193C: one step of a particle. Returns 1 when it has ended.
int fn_8023193C(Emitter* emitter, const EffectParam* param, NB_PTCL* particle, const Vector3* oldPosition,
                const Matrix3x4* matrix, int isNew) {
    if (particle->mLife > 0.0f && particle->mLife <= particle->mTime && param->mLife != 0) {
        return 1;
    }
    if (particle->mColor.a < 1.0f / 255.0f ||
        (particle->mColor.r < 1.0f / 255.0f && particle->mColor.g < 1.0f / 255.0f &&
         particle->mColor.b < 1.0f / 255.0f)) {
        return 1;
    }
    if (particle->mEntry->mType104 != 1) {
        particle->mUnk24 = fn_8022D790(&particle->mTexRect, particle->mEntry,
                                       (int)(particle->mTime * param->mAnimeSpeed),
                                       (int)particle->mLife, &particle->mUnk20, particle->mUnk24);
    }
    if (isNew) {
        return 0;
    }
    const EffectSub* sub = emitter->mSub;
    float rate = particle->mTime / particle->mLife;
    int index = GetIndex(sub, param);

    if (sub->mFixedFlags == 0 || (sub->mFixedFlags[index] & CURVE_FLAG_ROTATION) != CURVE_FLAG_ROTATION) {
        if (HasCurve(sub, index, CURVE_FLAG_ROTATION)) {
            int multiply = param->mRotationMul & 1;
            particle->mRotation.x =
                fn_8023329C(CURVE_ROTATION, index, sub, rate, particle->mRandomRotation.x, multiply);
            particle->mRotation.y =
                fn_8023329C(CURVE_ROTATION + 1, index, sub, rate, particle->mRandomRotation.y, multiply);
            particle->mRotation.z =
                fn_8023329C(CURVE_ROTATION + 2, index, sub, rate, particle->mRandomRotation.z, multiply);
        } else if ((param->mFlags & 1) == 0) {
            particle->mRotation.z += sStep * param->mRotationAdd.z;
        } else {
            particle->mRotation.x += sStep * param->mRotationAdd.x;
            particle->mRotation.y += sStep * param->mRotationAdd.y;
            particle->mRotation.z += sStep * param->mRotationAdd.z;
        }
        if ((param->mFlags & 1) != 0 && param->mRotationLock != 0) {
            particle->mRotation.y = particle->mRotationRatio[0] * particle->mRotation.x;
            particle->mRotation.z = particle->mRotationRatio[1] * particle->mRotation.x;
        }
    }

    Vector3 move;
    if (0.0f != particle->mVelocity.x || 0.0f != particle->mVelocity.y || 0.0f != particle->mVelocity.z) {
        move = particle->mVelocity * particle->mMatrix;
    } else {
        move.z = move.y = move.x = 0.0f;
    }
    move += emitter->mSpeed;
    particle->mUnk8C += move * sStep;
    particle->mPosition = particle->mUnk74;
    particle->mPosition += particle->mUnk8C;
    fn_80231508(particle);

    if (sub->mFixedFlags == 0 || (sub->mFixedFlags[index] & 0x20) != 0x20) {
        if (HasCurve(sub, index, CURVE_FLAG_40)) {
            particle->mUnkCC = fn_8023329C(CURVE_18, index, sub, rate, particle->mRandomCC, 0);
            particle->mUnkCC *= emitter->mScale;
        } else {
            particle->mUnkCC += sStep * (param->mUnk1EC * emitter->mScale);
            if (sFullStep != 0) {
                particle->mUnkCC *= param->mUnk1F0;
            }
        }
    }

    if (sub->mFixedFlags == 0 || (sub->mFixedFlags[index] & 0x40) != 0x40) {
        if (HasCurve(sub, index, CURVE_FLAG_80)) {
            int multiply = param->mUnk9C & 1;
            particle->mUnkD0.x = fn_8023329C(CURVE_19, index, sub, rate, particle->mRandomD0.x, multiply);
            particle->mUnkD0.y = fn_8023329C(CURVE_19 + 1, index, sub, rate, particle->mRandomD0.y, multiply);
            particle->mUnkD0.z = fn_8023329C(CURVE_19 + 2, index, sub, rate, particle->mRandomD0.z, multiply);
        } else {
            particle->mUnkD0.x += sStep * param->mUnk210.x;
            particle->mUnkD0.y += sStep * param->mUnk210.y;
            particle->mUnkD0.z += sStep * param->mUnk210.z;
            if (sFullStep != 0) {
                particle->mUnkD0.x *= param->mUnk21C.x;
                particle->mUnkD0.y *= param->mUnk21C.y;
                particle->mUnkD0.z *= param->mUnk21C.z;
            }
        }
        if (param->mUnkA0 != 0) {
            particle->mUnkD0.y = particle->mRatioD0[0] * particle->mUnkD0.x;
            particle->mUnkD0.z = particle->mRatioD0[1] * particle->mUnkD0.x;
        }
    }

    if (sub->mFixedFlags == 0 || (sub->mFixedFlags[index] & 8) != 8) {
        if (HasCurve(sub, index, CURVE_FLAG_VELOCITY)) {
            int multiply = param->mVelocityMul & 1;
            particle->mVelocity.x =
                fn_8023329C(CURVE_VELOCITY, index, sub, rate, particle->mRandomVelocity.x, multiply);
            particle->mVelocity.y =
                fn_8023329C(CURVE_VELOCITY + 1, index, sub, rate, particle->mRandomVelocity.y, multiply);
            particle->mVelocity.z =
                fn_8023329C(CURVE_VELOCITY + 2, index, sub, rate, particle->mRandomVelocity.z, multiply);
            particle->mVelocity *= emitter->mScale;
        } else {
            float scale = emitter->mScale;
            particle->mVelocity.x += sStep * (param->mVelocityAdd.x * scale);
            particle->mVelocity.y += sStep * (param->mVelocityAdd.y * scale);
            particle->mVelocity.z += sStep * (param->mVelocityAdd.z * scale);
            if (sFullStep != 0) {
                particle->mVelocity.x *= param->mVelocityScale.x;
                particle->mVelocity.y *= param->mVelocityScale.y;
                particle->mVelocity.z *= param->mVelocityScale.z;
            }
        }
        if (param->mVelocityLock != 0) {
            particle->mVelocity.y = particle->mVelocityRatio[0] * particle->mVelocity.x;
            particle->mVelocity.z = particle->mVelocityRatio[1] * particle->mVelocity.x;
        }
        if (param->mGround != 0 && !HasCurve(sub, index, CURVE_FLAG_VELOCITY)) {
            // Bounces off the ground, slides and rolls over it.
            float radius = param->mGroundRadius * emitter->mScale;
            float gravity = param->mGravity * emitter->mScale;
            float bottom = sStep * particle->mVelocity.y + particle->mPosition.y - radius;
            float ground = param->mGroundHeight;
            if ((emitter->mLocator.mFlags & 2) == 2) {
                ground += GetTranslation(*matrix).y;
            }
            if (bottom <= ground) {
                float bounce;
                particle->mVelocity.y *= -param->mBounce;
                if (particle->mVelocity.y < sStep * gravity) {
                    Vector3 offset = particle->mPosition - (particle->mUnk74 + particle->mUnk8C);
                    bounce = 0.0f;
                    particle->mVelocity.y = 0.0f;
                    particle->mUnk8C.y = ground + (radius + bounce) - (particle->mUnk74.y + offset.y);
                } else {
                    particle->mVelocity.y -= sStep * gravity;
                    bounce = -param->mBounce * (bottom - ground);
                }
                particle->mPosition.y = ground + (radius + bounce);
                Vector3 direction(particle->mVelocity.x, 0.0f, particle->mVelocity.z);
                if (0.0f != direction.x && 0.0f != direction.y && 0.0f != direction.z) {
                    direction.fn_800F7FF0();
                }
                if (0.0f == bounce) {
                    particle->mVelocity.x -= sStep * (direction.x * param->mFriction);
                    particle->mVelocity.z -= sStep * (direction.z * param->mFriction);
                } else {
                    particle->mVelocity.x -= direction.x * param->mFriction;
                    particle->mVelocity.z -= direction.z * param->mFriction;
                }
                if ((particle->mVelocity.x > 0.0f && direction.x < 0.0f) ||
                    (particle->mVelocity.x < 0.0f && direction.x > 0.0f)) {
                    particle->mVelocity.x = 0.0f;
                }
                if ((particle->mVelocity.z > 0.0f && direction.z < 0.0f) ||
                    (particle->mVelocity.z < 0.0f && direction.z > 0.0f)) {
                    particle->mVelocity.z = 0.0f;
                }
            } else {
                particle->mVelocity.y -= sStep * gravity;
            }
            if (0.0f != particle->mVelocity.x || 0.0f != particle->mVelocity.z) {
                Vector3 roll(sStep * particle->mVelocity.x, 0.0f, sStep * particle->mVelocity.z);
                if (0.0f != roll.x || 0.0f != roll.z) {
                    float circumference = 2.0f * radius * (float)M_PI;
                    particle->mRollAngle +=
                        param->mRollSpeed * (2.0f * (float)M_PI * (roll.fn_8000D3A4() / circumference));
                    particle->mRollAxis = roll.fn_8013C394(Vector3(0.0f, -1.0f, 0.0f));
                    particle->mRollAxis.fn_800F7FF0();
                }
            }
        }
    }

    if (sub->mFixedFlags == 0 || (sub->mFixedFlags[index] & 4) != 4) {
        if (HasCurve(sub, index, CURVE_FLAG_SIZE)) {
            int multiply = param->mSizeMul & 1;
            particle->mScale.x = fn_8023329C(CURVE_SIZE, index, sub, rate, particle->mRandomScale.x, multiply);
            particle->mScale.y = fn_8023329C(CURVE_SIZE + 1, index, sub, rate, particle->mRandomScale.y, multiply);
            particle->mScale.z = fn_8023329C(CURVE_SIZE + 2, index, sub, rate, particle->mRandomScale.z, multiply);
            particle->mScale *= emitter->mScale;
        } else {
            float scale = emitter->mScale;
            particle->mScale.x += sStep * (param->mSizeAdd.x * scale);
            particle->mScale.y += sStep * (param->mSizeAdd.y * scale);
            particle->mScale.z += sStep * (param->mSizeAdd.z * scale);
            if (sFullStep != 0) {
                particle->mScale.x *= param->mSizeScale.x;
                particle->mScale.y *= param->mSizeScale.y;
                particle->mScale.z *= param->mSizeScale.z;
            }
        }
        if (param->mSizeLock != 0) {
            particle->mScale.y = particle->mScaleRatio[0] * particle->mScale.x;
            particle->mScale.z = particle->mScaleRatio[1] * particle->mScale.x;
        }
    }

    if (sub->mFixedFlags == 0 || (sub->mFixedFlags[index] & 0x10) != 0x10) {
        int multiply = param->mColorMul & 1;
        switch (GetColorCurves(sub->mCurveFlags[index])) {
            case 0:
                particle->mColor.r += sStep * param->mColorAdd.r;
                particle->mColor.g += sStep * param->mColorAdd.g;
                particle->mColor.b += sStep * param->mColorAdd.b;
                particle->mColor.a += sStep * param->mColorAdd.a;
                if (sFullStep != 0) {
                    particle->mColor.r *= param->mColorScale.r;
                    particle->mColor.g *= param->mColorScale.g;
                    particle->mColor.b *= param->mColorScale.b;
                    particle->mColor.a *= param->mColorScale.a;
                }
                break;
            case 1:
                particle->mColor.r += sStep * param->mColorAdd.r;
                particle->mColor.g += sStep * param->mColorAdd.g;
                particle->mColor.b += sStep * param->mColorAdd.b;
                if (sFullStep != 0) {
                    particle->mColor.r *= param->mColorScale.r;
                    particle->mColor.g *= param->mColorScale.g;
                    particle->mColor.b *= param->mColorScale.b;
                }
                particle->mColor.a = fn_8023329C(CURVE_ALPHA, index, sub, rate, particle->mRandomColor.a, multiply);
                break;
            case 2:
                particle->mColor.a = fn_8023329C(CURVE_ALPHA, index, sub, rate, particle->mRandomColor.a, multiply);
                particle->mColor.r = fn_8023329C(CURVE_COLOR, index, sub, rate, particle->mRandomColor.r, multiply);
                particle->mColor.g = fn_8023329C(CURVE_COLOR + 1, index, sub, rate, particle->mRandomColor.g, multiply);
                particle->mColor.b = fn_8023329C(CURVE_COLOR + 2, index, sub, rate, particle->mRandomColor.b, multiply);
                break;
        }
        if (param->mColorLock != 0) {
            particle->mColor.g = particle->mColorRatio[0] * particle->mColor.r;
            particle->mColor.b = particle->mColorRatio[1] * particle->mColor.r;
        }
        if ((param->mFlags & 2) == 0) {
            ClampColor(particle->mColor);
        }
    }

    if (HasCurve(sub, index, CURVE_FLAG_100)) {
        particle->mUnkDC = fn_8023329C(CURVE_10, index, sub, rate, 0.0f, 0);
        particle->mUnkE0 = fn_8023329C(CURVE_10 + 1, index, sub, rate, 0.0f, 0);
    }
    if ((param->mFlags & 0x20000) != 0) {
        particle->mPoint.Set(particle->mPosition, particle->mRotation.x, particle->mScale.x);
    }
    if ((param->mFlags & 0x800) != 0 && particle->mPosition != *oldPosition) {
        particle->mDirection = particle->mPosition - *oldPosition;
        particle->mDirection.fn_800F7FF0();
    }
    return 0;
}

// 0x802328DC
extern "C" void fn_802328DC(int steps) {
    sSkipSteps = sSkipStepsBase + steps;
}

// 0x802328EC: lets an effect run ahead.
void NB_EFF_DIRECTOR::fn_802328EC(Emitter* emitter, int num) {
    if (emitter == 0 || (emitter->mFlags & Emitter::FLAG_2) == Emitter::FLAG_2 || emitter->mDelete != 0) {
        return;
    }
    for (int i = 0; i < num; i++) {
        Vector3 position = emitter->mPosition;
        fn_8022C9C8(&emitter->mLocator, &emitter->mMatrix, &sMatrix, &emitter->mPosition, emitter->mParam->mFlags);
        position = position - emitter->mPosition;
        fn_802301EC(emitter, emitter->mParam, &sMatrix);
        fn_80231754(emitter, static_cast<NB_PTCL*>(emitter->mParticles), &sMatrix);
        if ((emitter->mUnk1A & 0x7F) == 0 && emitter->mParticles == 0) {
            Emitter::Kill(emitter);
            return;
        }
        emitter->mTime += sStep;
        if (emitter->mTime >= emitter->mLocator.mLife && emitter->mLocator.mLife >= 0) {
            emitter->mLocator.mType = Locator::TYPE_NONE;
            emitter->mMatrix = sMatrix;
            emitter->mLocator.mLife = -1;
        }
    }
}

// 0x80232AC4
extern "C" void fn_80232AC4(const EffFile* file) {
    sFile = file;
}

// 0x80232ACC
void NB_EFF_DIRECTOR::fn_80232ACC(const EffFile* file) {
    Emitter* emitter = GetFirstEmitter();
    while (emitter != 0) {
        Emitter* next = static_cast<Emitter*>(emitter->mNext);
        if (emitter->mFile == file) {
            Emitter::Kill(emitter);
        }
        emitter = next;
    }
    for (int i = 0; i < mEfpNum; i++) {
        if (mEfps[i].mFile == file) {
            mEfps[i].fn_80238560();
        }
    }
}

// 0x80232B7C
void nbEffGroup(const void* key, int group) {
    sKey = key;
    sGroup = group;
}

// 0x80232B88
extern "C" const void* fn_80232B88() {
    return sKey;
}

// 0x80232B90
extern "C" int fn_80232B90() {
    return sGroup;
}

// 0x80232B98
int NB_EFF_DIRECTOR::fn_80232B98(const void* key, int group) const {
    if (group == -1) {
        return 0;
    }
    for (const Emitter* emitter = GetFirstEmitter(); emitter != 0;
         emitter = static_cast<const Emitter*>(emitter->mNext)) {
        if (emitter->mKey == key && (emitter->mGroup == group || group == -2)) {
            return 1;
        }
    }
    return 0;
}

// 0x80232BEC
int NB_EFF_DIRECTOR::fn_80232BEC(const void* key, int group, int num) {
    if (group == -1) {
        return 0;
    }
    Emitter* emitter = GetFirstEmitter();
    while (emitter != 0) {
        Emitter* next = static_cast<Emitter*>(emitter->mNext);
        if (emitter->mKey == key && (emitter->mGroup == group || group == -2)) {
            fn_802328EC(emitter, num);
        }
        emitter = next;
    }
    for (int i = 0; i < mEfpNum; i++) {
        EfpInstance* efp = &mEfps[i];
        if (IsGroup(efp, key, group)) {
            efp->mTime += num;
        }
    }
    return 1;
}

// 0x80232D04: ends the effects of a group, at once or after the particles that exist. Returns their number.
int NB_EFF_DIRECTOR::fn_80232D04(const void* key, int group, int stop) {
    int count = 0;
    Emitter* emitter = GetFirstEmitter();
    while (emitter != 0) {
        Emitter* next = static_cast<Emitter*>(emitter->mNext);
        if (emitter->mKey == key && (emitter->mGroup == group || group == -2)) {
            if (stop == 0) {
                Emitter::Kill(emitter);
            } else {
                emitter->mUnk1A &= 0x80;
            }
            count++;
        }
        emitter = next;
    }
    for (int i = 0; i < mEfpNum; i++) {
        EfpInstance* efp = &mEfps[i];
        if (efp->mKey == key && (group == efp->mGroup || group == -2)) {
            if (stop == 0) {
                efp->fn_80238560();
            } else {
                efp->Stop();
            }
            count++;
        }
    }
    return count;
}

// 0x80232E48: ends all effects.
void NB_EFF_DIRECTOR::fn_80232E48() {
    Emitter* emitter = GetFirstEmitter();
    while (emitter != 0) {
        Emitter* next = static_cast<Emitter*>(emitter->mNext);
        Emitter::Kill(emitter);
        emitter = next;
    }
    for (int i = 0; i < mEfpNum; i++) {
        mEfps[i].fn_80238560();
    }
}

// 0x80232ED4
void NB_EFF_DIRECTOR::fn_80232ED4(int arg1) {
    Emitter* emitter = GetFirstEmitter();
    while (emitter != 0) {
        Emitter* next = static_cast<Emitter*>(emitter->mNext);
        if (emitter->mUnk34 == arg1) {
            Emitter::Kill(emitter);
        }
        emitter = next;
    }
    for (int i = 0; i < mEfpNum; i++) {
        if (arg1 == mEfps[i].mUnk90) {
            mEfps[i].fn_80238560();
        }
    }
}

// 0x80232F84
void NB_EFF_DIRECTOR::fn_80232F84(int arg1) {
    Emitter* emitter = GetFirstEmitter();
    while (emitter != 0) {
        Emitter* next = static_cast<Emitter*>(emitter->mNext);
        if (emitter->mUnk34 == arg1) {
            fn_802328EC(emitter, 1);
        }
        emitter = next;
    }
}

// 0x80232FF4: sets flags.
int NB_EFF_DIRECTOR::fn_80232FF4(const void* key, int group, unsigned int flags) {
    if (group == -1) {
        return 0;
    }
    for (Emitter* emitter = GetFirstEmitter(); emitter != 0; emitter = static_cast<Emitter*>(emitter->mNext)) {
        if (emitter->mKey == key && (emitter->mGroup == group || group == -2)) {
            emitter->mFlags |= flags;
        }
    }
    for (int i = 0; i < mEfpNum; i++) {
        EfpInstance* efp = &mEfps[i];
        if (efp->mKey == key && (group == efp->mGroup || group == -2)) {
            efp->mFlags |= flags;
        }
    }
    return 1;
}

// 0x802330A4: clears flags.
int NB_EFF_DIRECTOR::fn_802330A4(const void* key, int group, unsigned int flags) {
    if (group == -1) {
        return 0;
    }
    for (Emitter* emitter = GetFirstEmitter(); emitter != 0; emitter = static_cast<Emitter*>(emitter->mNext)) {
        if (emitter->mKey == key && (emitter->mGroup == group || group == -2)) {
            emitter->mFlags &= ~flags;
        }
    }
    for (int i = 0; i < mEfpNum; i++) {
        EfpInstance* efp = &mEfps[i];
        if (efp->mKey == key && (group == efp->mGroup || group == -2)) {
            efp->mFlags &= ~flags;
        }
    }
    return 1;
}

// 0x80233158
void NB_EFF_DIRECTOR::fn_80233158(const void* key, int group, const Color& color) {
    for (Emitter* emitter = GetFirstEmitter(); emitter != 0; emitter = static_cast<Emitter*>(emitter->mNext)) {
        if (emitter->mKey == key && (emitter->mGroup == group || group == -2)) {
            emitter->mColor = color;
        }
    }
}

// 0x802331B0
void NB_EFF_DIRECTOR::fn_802331B0(const void* key, int group, const Vector3& speed) {
    for (Emitter* emitter = GetFirstEmitter(); emitter != 0; emitter = static_cast<Emitter*>(emitter->mNext)) {
        if (emitter->mKey == key && (emitter->mGroup == group || group == -2)) {
            emitter->mSpeed = speed;
        }
    }
    for (int i = 0; i < mEfpNum; i++) {
        EfpInstance* efp = &mEfps[i];
        if (IsGroup(efp, key, group)) {
            efp->mSpeed = speed;
        }
    }
}

// 0x80233260
void NB_EFF_DIRECTOR::fn_80233260(const void* key, int group, float scale) {
    for (Emitter* emitter = GetFirstEmitter(); emitter != 0; emitter = static_cast<Emitter*>(emitter->mNext)) {
        if (emitter->mKey == key && (emitter->mGroup == group || group == -2)) {
            emitter->mStepScale = scale;
        }
    }
}

// 0x8023329C: value of a curve at a time, with a constant added to it or multiplied by it.
float fn_8023329C(int kind, int index, const EffectSub* sub, float time, float value, int multiply) {
    const EffectCurve& curve = sub->mCurves[index].mCurves[kind];
    const EffectCurveKey* keys = curve.mKeys;
    float result = 0.0f;
    for (unsigned int i = 0; i < curve.mNum - 1; i++) {
        const EffectCurveKey& from = keys[i];
        const EffectCurveKey& to = keys[i + 1];
        if (time >= from.mTime && time <= to.mTime) {
            float ratio = (time - from.mTime) / (to.mTime - from.mTime);
            result = ratio * (to.mValue - from.mValue) + from.mValue;
            break;
        }
    }
    if (multiply) {
        result *= value;
    } else {
        result += value;
    }
    return result;
}

// 0x80233348: first position of a particle
void fn_80233348(Vector3* position, NB_PTCL* particle, int index, const Emitter* emitter) {
    const EffectSub* sub = emitter->mSub;
    const EffectParam* param = emitter->mParam;
    if (HasCurve(sub, index, CURVE_FLAG_POSITION)) {
        position->x = fn_8023329C(CURVE_POSITION, index, sub, 0.0f, 0.0f, 0);
        position->y = fn_8023329C(CURVE_POSITION + 1, index, sub, 0.0f, 0.0f, 0);
        position->z = fn_8023329C(CURVE_POSITION + 2, index, sub, 0.0f, 0.0f, 0);
    } else {
        position->x = param->mPosition.x;
        position->y = param->mPosition.y;
        position->z = param->mPosition.z;
    }
    if (param->mPositionLock == 2) {
        if (position->x) {
            particle->mPositionRatio[0] = position->y / position->x;
            particle->mPositionRatio[1] = position->z / position->x;
        } else {
            particle->mPositionRatio[0] = 0.0f;
            particle->mPositionRatio[1] = 0.0f;
        }
    } else {
        particle->mPositionRatio[0] = 1.0f;
        particle->mPositionRatio[1] = 1.0f;
    }
    if ((param->mPositionMul & 1) != 0) {
        position->x *= particle->mRandomPosition.x;
        position->y *= particle->mRandomPosition.y;
        position->z *= particle->mRandomPosition.z;
    } else {
        position->x += particle->mRandomPosition.x;
        position->y += particle->mRandomPosition.y;
        position->z += particle->mRandomPosition.z;
    }
}

// 0x802334E0: first rotation
void fn_802334E0(Vector3* rotation, NB_PTCL* particle, int index, const Emitter* emitter) {
    const EffectSub* sub = emitter->mSub;
    const EffectParam* param = emitter->mParam;
    if (HasCurve(sub, index, CURVE_FLAG_ROTATION)) {
        rotation->x = fn_8023329C(CURVE_ROTATION, index, sub, 0.0f, 0.0f, 0);
        rotation->y = fn_8023329C(CURVE_ROTATION + 1, index, sub, 0.0f, 0.0f, 0);
        rotation->z = fn_8023329C(CURVE_ROTATION + 2, index, sub, 0.0f, 0.0f, 0);
    } else {
        rotation->x = param->mRotation.x;
        rotation->y = param->mRotation.y;
        rotation->z = param->mRotation.z;
    }
    if (param->mRotationLock == 2) {
        if (rotation->x) {
            particle->mRotationRatio[0] = rotation->y / rotation->x;
            particle->mRotationRatio[1] = rotation->z / rotation->x;
        } else {
            particle->mRotationRatio[0] = 0.0f;
            particle->mRotationRatio[1] = 0.0f;
        }
    } else {
        particle->mRotationRatio[0] = 1.0f;
        particle->mRotationRatio[1] = 1.0f;
    }
    if ((param->mRotationMul & 1) != 0) {
        rotation->x *= particle->mRandomRotation.x;
        rotation->y *= particle->mRandomRotation.y;
        rotation->z *= particle->mRandomRotation.z;
    } else {
        rotation->x += particle->mRandomRotation.x;
        rotation->y += particle->mRandomRotation.y;
        rotation->z += particle->mRandomRotation.z;
    }
}

// 0x80233678: first size
void fn_80233678(Vector3* size, NB_PTCL* particle, int index, const Emitter* emitter) {
    const EffectSub* sub = emitter->mSub;
    const EffectParam* param = emitter->mParam;
    if (HasCurve(sub, index, CURVE_FLAG_SIZE)) {
        size->x = fn_8023329C(CURVE_SIZE, index, sub, 0.0f, 0.0f, 0);
        size->y = fn_8023329C(CURVE_SIZE + 1, index, sub, 0.0f, 0.0f, 0);
        size->z = fn_8023329C(CURVE_SIZE + 2, index, sub, 0.0f, 0.0f, 0);
    } else {
        size->x = param->mSize.x;
        size->y = param->mSize.y;
        size->z = param->mSize.z;
    }
    if (param->mSizeLock == 2) {
        if (size->x) {
            particle->mScaleRatio[0] = size->y / size->x;
            particle->mScaleRatio[1] = size->z / size->x;
        } else {
            particle->mScaleRatio[0] = 0.0f;
            particle->mScaleRatio[1] = 0.0f;
        }
    } else {
        particle->mScaleRatio[0] = 1.0f;
        particle->mScaleRatio[1] = 1.0f;
    }
    if ((param->mSizeMul & 1) != 0) {
        size->x *= particle->mRandomScale.x;
        size->y *= particle->mRandomScale.y;
        size->z *= particle->mRandomScale.z;
    } else {
        size->x += particle->mRandomScale.x;
        size->y += particle->mRandomScale.y;
        size->z += particle->mRandomScale.z;
    }
}

// 0x80233810: first value of NB_PTCL::mUnkD0
void fn_80233810(Vector3* value, NB_PTCL* particle, int index, const Emitter* emitter) {
    const EffectSub* sub = emitter->mSub;
    const EffectParam* param = emitter->mParam;
    if (HasCurve(sub, index, CURVE_FLAG_80)) {
        value->x = fn_8023329C(CURVE_19, index, sub, 0.0f, 0.0f, 0);
        value->y = fn_8023329C(CURVE_19 + 1, index, sub, 0.0f, 0.0f, 0);
        value->z = fn_8023329C(CURVE_19 + 2, index, sub, 0.0f, 0.0f, 0);
    } else {
        value->x = param->mUnk1F8.x;
        value->y = param->mUnk1F8.y;
        value->z = param->mUnk1F8.z;
    }
    if (param->mUnkA0 == 2) {
        if (value->x) {
            particle->mRatioD0[0] = value->y / value->x;
            particle->mRatioD0[1] = value->z / value->x;
        } else {
            particle->mRatioD0[0] = 0.0f;
            particle->mRatioD0[1] = 0.0f;
        }
    } else {
        particle->mRatioD0[0] = 1.0f;
        particle->mRatioD0[1] = 1.0f;
    }
    if ((param->mUnk9C & 1) != 0) {
        value->x *= particle->mRandomD0.x;
        value->y *= particle->mRandomD0.y;
        value->z *= particle->mRandomD0.z;
    } else {
        value->x += particle->mRandomD0.x;
        value->y += particle->mRandomD0.y;
        value->z += particle->mRandomD0.z;
    }
}

// 0x802339A8: first velocity
void fn_802339A8(Vector3* velocity, NB_PTCL* particle, int index, const Emitter* emitter) {
    const EffectSub* sub = emitter->mSub;
    const EffectParam* param = emitter->mParam;
    if (HasCurve(sub, index, CURVE_FLAG_VELOCITY)) {
        velocity->x = fn_8023329C(CURVE_VELOCITY, index, sub, 0.0f, 0.0f, 0);
        velocity->y = fn_8023329C(CURVE_VELOCITY + 1, index, sub, 0.0f, 0.0f, 0);
        velocity->z = fn_8023329C(CURVE_VELOCITY + 2, index, sub, 0.0f, 0.0f, 0);
    } else {
        velocity->x = param->mVelocity.x;
        velocity->y = param->mVelocity.y;
        velocity->z = param->mVelocity.z;
    }
    if (param->mVelocityLock == 2) {
        if (velocity->x) {
            particle->mVelocityRatio[0] = velocity->y / velocity->x;
            particle->mVelocityRatio[1] = velocity->z / velocity->x;
        } else {
            particle->mVelocityRatio[0] = 0.0f;
            particle->mVelocityRatio[1] = 0.0f;
        }
    } else {
        particle->mVelocityRatio[0] = 1.0f;
        particle->mVelocityRatio[1] = 1.0f;
    }
    if ((param->mVelocityMul & 1) != 0) {
        velocity->x *= particle->mRandomVelocity.x;
        velocity->y *= particle->mRandomVelocity.y;
        velocity->z *= particle->mRandomVelocity.z;
    } else {
        velocity->x += particle->mRandomVelocity.x;
        velocity->y += particle->mRandomVelocity.y;
        velocity->z += particle->mRandomVelocity.z;
    }
}

// 0x80233B40: first color
void fn_80233B40(Color* color, NB_PTCL* particle, int index, const Emitter* emitter) {
    const EffectSub* sub = emitter->mSub;
    const EffectParam* param = emitter->mParam;
    switch (GetColorCurves(sub->mCurveFlags[index])) {
        case 0:
            color->r = param->mColor.r;
            color->g = param->mColor.g;
            color->b = param->mColor.b;
            color->a = param->mColor.a;
            break;
        case 1:
            color->a = fn_8023329C(CURVE_ALPHA, index, sub, 0.0f, 0.0f, 0);
            color->r = param->mColor.r;
            color->g = param->mColor.g;
            color->b = param->mColor.b;
            break;
        case 2:
            color->r = fn_8023329C(CURVE_COLOR, index, sub, 0.0f, 0.0f, 0);
            color->g = fn_8023329C(CURVE_COLOR + 1, index, sub, 0.0f, 0.0f, 0);
            color->b = fn_8023329C(CURVE_COLOR + 2, index, sub, 0.0f, 0.0f, 0);
            color->a = fn_8023329C(CURVE_ALPHA, index, sub, 0.0f, 0.0f, 0);
            break;
    }
    if (param->mColorLock == 2) {
        if (color->r) {
            particle->mColorRatio[0] = color->g / color->r;
            particle->mColorRatio[1] = color->b / color->r;
        } else {
            particle->mColorRatio[0] = 0.0f;
            particle->mColorRatio[1] = 0.0f;
        }
    } else {
        particle->mColorRatio[0] = 1.0f;
        particle->mColorRatio[1] = 1.0f;
    }
    if ((param->mColorMul & 1) != 0) {
        color->r *= particle->mRandomColor.r;
        color->g *= particle->mRandomColor.g;
        color->b *= particle->mRandomColor.b;
        color->a *= particle->mRandomColor.a;
    } else {
        color->r += particle->mRandomColor.r;
        color->g += particle->mRandomColor.g;
        color->b += particle->mRandomColor.b;
        color->a += particle->mRandomColor.a;
    }
}

// 0x80233D74: rolls the random part of all values. It is around 1 where it is a factor.
void fn_80233D74(NB_PTCL* particle, const EffectParam* param) {
    float base = (param->mVelocityMul & 1) != 0 ? 1.0f : 0.0f;
    particle->mRandomVelocity.x = base + Random(param->mVelocityRandom.x);
    particle->mRandomVelocity.y = base + Random(param->mVelocityRandom.y);
    particle->mRandomVelocity.z = base + Random(param->mVelocityRandom.z);
    base = (param->mSizeMul & 1) != 0 ? 1.0f : 0.0f;
    particle->mRandomScale.x = base + Random(param->mSizeRandom.x);
    particle->mRandomScale.y = base + Random(param->mSizeRandom.y);
    particle->mRandomScale.z = base + Random(param->mSizeRandom.z);
    base = (param->mColorMul & 1) != 0 ? 1.0f : 0.0f;
    particle->mRandomColor.a = base + Random(param->mColorRandom.a);
    particle->mRandomColor.r = base + Random(param->mColorRandom.r);
    particle->mRandomColor.g = base + Random(param->mColorRandom.g);
    particle->mRandomColor.b = base + Random(param->mColorRandom.b);
    base = (param->mPositionMul & 1) != 0 ? 1.0f : 0.0f;
    particle->mRandomPosition.x = base + Random(param->mPositionRandom.x);
    particle->mRandomPosition.y = base + Random(param->mPositionRandom.y);
    particle->mRandomPosition.z = base + Random(param->mPositionRandom.z);
    base = (param->mRotationMul & 1) != 0 ? 1.0f : 0.0f;
    particle->mRandomRotation.x = base + Random(param->mRotationRandom.x);
    particle->mRandomRotation.y = base + Random(param->mRotationRandom.y);
    particle->mRandomRotation.z = base + Random(param->mRotationRandom.z);
    base = 0.0f;
    particle->mRandomCC = base + Random(param->mUnk1F4);
    base = (param->mUnk9C & 1) != 0 ? 1.0f : 0.0f;
    particle->mRandomD0.x = base + Random(param->mUnk228.x);
    particle->mRandomD0.y = base + Random(param->mUnk228.y);
    particle->mRandomD0.z = base + Random(param->mUnk228.z);
}

// 0x802346AC
extern "C" void fn_802346AC(unsigned int arg0) {
    sUnk2C = arg0;
}

// 0x802346B4
extern "C" unsigned int fn_802346B4() {
    return sUnk2C;
}

// 0x802346BC: is there an effect with the given upper half of Emitter::mUnk2C.
int NB_EFF_DIRECTOR::fn_802346BC(unsigned int arg1) const {
    for (const Emitter* emitter = GetFirstEmitter(); emitter != 0;
         emitter = static_cast<const Emitter*>(emitter->mNext)) {
        if ((emitter->mUnk2C & 0xFFFF0000) == arg1) {
            return 1;
        }
    }
    return 0;
}

// 0x802346F0
void NB_EFF_DIRECTOR::fn_802346F0(unsigned int arg1, unsigned int flags) {
    for (Emitter* emitter = GetFirstEmitter(); emitter != 0; emitter = static_cast<Emitter*>(emitter->mNext)) {
        if (emitter->mUnk2C == arg1) {
            emitter->mFlags |= flags;
        }
    }
    for (int i = 0; i < mEfpNum; i++) {
        EfpInstance* efp = &mEfps[i];
        if (efp->mUnk30 == arg1) {
            efp->mFlags |= flags;
        }
    }
}

// 0x80234764
void NB_EFF_DIRECTOR::fn_80234764(unsigned int arg1, const Vector3& speed) {
    for (Emitter* emitter = GetFirstEmitter(); emitter != 0; emitter = static_cast<Emitter*>(emitter->mNext)) {
        if (emitter->mUnk2C == arg1) {
            emitter->mSpeed = speed;
        }
    }
    for (int i = 0; i < mEfpNum; i++) {
        EfpInstance* efp = &mEfps[i];
        if (efp->mUnk30 == arg1) {
            efp->mSpeed = speed;
        }
    }
}

// 0x802347DC
void NB_EFF_DIRECTOR::fn_802347DC(unsigned int arg1, int stop) {
    Emitter* emitter = GetFirstEmitter();
    while (emitter != 0) {
        Emitter* next = static_cast<Emitter*>(emitter->mNext);
        if (emitter->mUnk2C == arg1) {
            if (stop == 0) {
                Emitter::Kill(emitter);
            } else {
                emitter->mUnk1A &= 0x80;
            }
        }
        emitter = next;
    }
    for (int i = 0; i < mEfpNum; i++) {
        EfpInstance* efp = &mEfps[i];
        if (efp->mUnk30 == arg1) {
            if (stop == 0) {
                efp->fn_80238560();
            } else {
                efp->Stop();
            }
        }
    }
}

// 0x802348E4
void NB_EFF_DIRECTOR::fn_802348E4(unsigned int id, unsigned int flags) {
    for (Emitter* emitter = GetFirstEmitter(); emitter != 0; emitter = static_cast<Emitter*>(emitter->mNext)) {
        if (emitter->mUnk30 == id) {
            emitter->mFlags |= flags;
        }
    }
    for (int i = 0; i < mEfpNum; i++) {
        EfpInstance* efp = &mEfps[i];
        if (efp->mUnk08 == id) {
            efp->mFlags |= flags;
        }
    }
}

// 0x80234958
void NB_EFF_DIRECTOR::fn_80234958(unsigned int id, int stop) {
    Emitter* emitter = GetFirstEmitter();
    while (emitter != 0) {
        Emitter* next = static_cast<Emitter*>(emitter->mNext);
        if (emitter->mUnk30 == id) {
            if (stop == 0) {
                Emitter::Kill(emitter);
            } else {
                emitter->mUnk1A &= 0x80;
            }
        }
        emitter = next;
    }
    for (int i = 0; i < mEfpNum; i++) {
        EfpInstance* efp = &mEfps[i];
        if (efp->mUnk08 == id) {
            if (stop == 0) {
                efp->fn_80238560();
            } else {
                efp->Stop();
            }
        }
    }
}

}  // namespace eff
}  // namespace atn
