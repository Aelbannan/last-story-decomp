#include "ColliAttrManager.h"
#include "CharaTask.h"
#include "MemoryTag.h"
#include "atn/Color.h"
#include "atn/IRender.h"
#include "atn/Scene.h"
#include "atn/SoundHandle.h"
#include "atn/SoundManager.h"
#include "atn/Sphere.h"

#include <stdio.h>
#include <string.h>

namespace atn {
class EffectManager;
}

// Record of the collision attribute table, sizeof 0x80 (0x8020B1E0).
struct ColliAttrParam {
    char mSeNames[ColliAttrManager::SE_NUM][32];  // +0x00
    char mEffNames[ColliAttrManager::EFF_NUM][32];  // +0x60
};

// Record of the map table, sizeof 0xCC (0x8021771C). Only the members used here are listed.
struct MapAttrParam {
    unsigned char mUnk00[0x6C];  // +0x00, unknown
    const char* mEfpName;        // +0x6C
    unsigned char mUnk70[4];     // +0x70, unknown
    int mAttrIds[16];            // +0x74
};

extern "C" {
extern atn::RenderParam* lbl_8087EFB4;
extern atn::SoundManager* lbl_8087EFE8;
extern atn::ColliList* lbl_8087EE98;
extern atn::EffectManager* gPlayEffectGlobal__3gmk;

bool CheckCommonTask__13GimmickCommonFv(atn::Task* task);  // atn::Task::IsChildTaskAllQueried
const ColliAttrParam* fn_8020B1E0(int attrId);
int fn_8020B208(const char* seType);
int fn_8020B27C(const char* effType);
const MapAttrParam* fn_8021771C(int mapId, int b, int c);
atn::Sphere fn_80094F98(const atn::ModelBase* model);
atn::Scene* fn_800C122C(atn::RenderParam* param, atn::Sphere sphere);
int fn_800928B0(const atn::ModelBase* model, unsigned int nodeCrc, int lodNo);
unsigned int fn_80179D44(const CharaTask* chara);
int fn_8004ED34(atn::ColliList* list, atn::ColliEntry* result, const atn::Vector3* start,
                const atn::Vector3* end, unsigned int mask, const atn::ColliBase* ignore, int flag);
void fn_80232B7C(const atn::Task* owner, int group);
// atn::EffectManager::PlayEx in the RSO.
int fn_8023A680(atn::EffectManager* manager, const atn::EffFile* eff, int a, int b, const atn::Matrix3x4* matrix,
                const atn::Vector3* position, const atn::Vector3* rotation, float scale,
                const atn::Color* color, unsigned int c, unsigned int d, int e);
void PlayEfp__Q23atn13EffectManagerFRCQ23atn7EfpFilePCQ23atn9ModelBasePCQ23atn13ModelInstanceRCQ23atn7Vector3RCQ23atn7Vector3fRCQ23atn5Coloriii(
    atn::EffectManager* manager, const atn::EfpFile& efp, const atn::ModelBase* model,
    const atn::ModelInstance* instance, const atn::Vector3& position, const atn::Vector3& rotation,
    float scale, const atn::Color& color, int a, int b, int c);
atn::SoundHandle fn_800C344C(const char* name, float volume, const atn::Vector3* position, int a, int b);
void fn_800CB688(atn::SoundHandle* sound, float value, int frame);
}

// Appended to the sound name, indexed by the side argument of PlaySe.
static const char* const sideNames[] = {"", "_L", "_R"};

ColliAttrManager* ColliAttrManager::instance_;

static inline const atn::Scene* GetModelScene(const atn::ModelBase& model) {
    return model.mScene == 0 ? lbl_8087EFB4->mScene : model.mScene;
}

static inline unsigned int ToByte(float value) {
    return value >= 1.0f ? 255 : value <= 0.0f ? 0 : (unsigned int)(value * 255.0f + 0.5f);
}

static inline unsigned int ToArgb(const atn::Color& color) {
    unsigned int r = ToByte(color.r);
    unsigned int g = ToByte(color.g);
    unsigned int b = ToByte(color.b);
    unsigned int a = ToByte(color.a);
    return (b | g << 8) | (a << 24 | r << 16);
}

static inline atn::Color FromArgb(unsigned int argb) {
    return atn::Color((argb >> 16 & 0xFF) * (1.0f / 255.0f), (argb >> 8 & 0xFF) * (1.0f / 255.0f),
                      (argb & 0xFF) * (1.0f / 255.0f), (argb >> 24) * (1.0f / 255.0f));
}

static inline void PlayEffFile(const atn::Task* owner, const atn::EffFile& eff, const atn::Vector3& position,
                               const atn::Vector3& rotation, float scale, const atn::Color& color) {
    fn_80232B7C(owner, 0);
    fn_8023A680(gPlayEffectGlobal__3gmk, &eff, -1, 0, 0, &position, &rotation, scale, &color, 0, -1, 1);
}

// Position of a model node, found by the CRC of its name.
static inline const atn::Matrix3x4* GetNodeMatrix(const atn::ModelBase& model, unsigned int nodeCrc) {
    int nodeNo = fn_800928B0(&model, nodeCrc, 0);
    return nodeNo < 0 ? 0 : &model.mUnk008.mNodeMtx[nodeNo];
}

static inline atn::Vector3 GetNodePosition(const atn::ModelBase& model, unsigned int nodeCrc) {
    const atn::Matrix3x4* mtx = GetNodeMatrix(model, nodeCrc);
    return atn::Vector3(mtx->m[0][3], mtx->m[1][3], mtx->m[2][3]);
}

ColliAttrManager* ColliAttrManager::SetTask(atn::Task* parent) {
    if (parent != 0 && instance_ == 0) {
        instance_ = new (MEMORY_TAG_12, "", "", 0) ColliAttrManager(parent);
    }
    return instance_;
}

ColliAttrManager::~ColliAttrManager() {
    instance_ = 0;
    DestroyAttrs();
    mEfp.Destroy();
}

bool ColliAttrManager::Query() {
    return CheckCommonTask__13GimmickCommonFv(this);
}

void ColliAttrManager::LoopExecute() {
    if (mLoading != 0) {
        int loading = 0;
        for (unsigned int i = 0; i < mAttrs.size(); i++) {
            for (int j = 0; j < EFF_NUM; j++) {
                if (mAttrs[i].mEffs[j].IsLoading()) {
                    loading = 1;
                }
            }
        }
        if (mEfp.IsLoading()) {
            loading = 1;
        }
        mLoading = loading;
    }
}

void ColliAttrManager::Draw() {}

void ColliAttrManager::CreateColliAttrListFromMapID(int mapId, int b, int c) {
    if (mapId == -1) {
        DestroyAttrs();
        mAttrs.Create(33);
        LoadAllAttrs();
        mLoading = 1;
    } else {
        DestroyAttrs();
        mEfp.Destroy();
        mAttrs.Create(16);
        const MapAttrParam* param = fn_8021771C(mapId, b, c);
        if (param != 0) {
            for (unsigned int i = 0; i < mAttrs.size(); i++) {
                LoadAttr(i, param->mAttrIds[i]);
            }
            if (strcmp("", param->mEfpName) != 0) {
                mEfp.LoadRequest(param->mEfpName);
            }
        } else {
            LoadAttr(0, 18);
            for (unsigned int i = 1; i < 16; i++) {
                LoadAttr(i, 0);
            }
        }
        mLoading = 1;
    }
}

void ColliAttrManager::LoadAttr(unsigned int index, int attrId) {
    const ColliAttrParam* param = fn_8020B1E0(attrId);
    if (param != 0) {
        mAttrs[index].mId = attrId;
        for (int i = 0; i < EFF_NUM; i++) {
            char path[32];
            sprintf(path, "/effect/%s", param->mEffNames[i]);
            if (param->mEffNames[i][0] != 0) {
                mAttrs[index].mEffs[i].LoadRequest(path);
            }
        }
        for (int i = 0; i < SE_NUM; i++) {
            mAttrs[index].mSeNames[i] = param->mSeNames[i];
        }
    }
}

const atn::EffFile* ColliAttrManager::GetEff(int attrId, int effNo) {
    for (unsigned int i = 0; i < mAttrs.size(); i++) {
        if (attrId == mAttrs[i].mId) {
            return &mAttrs[i].mEffs[effNo];
        }
    }
    return 0;
}

void ColliAttrManager::PlayEffByName(const char* name, const CharaTask* chara, int useNode,
                                     unsigned int nodeCrc, const atn::Vector3& offset) {
    PlayEff(fn_8020B27C(name), chara, useNode, nodeCrc, offset);
}

void ColliAttrManager::PlayEff(int effNo, const CharaTask* chara, int useNode, unsigned int nodeCrc,
                               const atn::Vector3& offset) {
    atn::Vector3 position;
    atn::Vector3 rotation = chara->mRotation;
    atn::RenderParam* render = lbl_8087EFB4;
    const atn::Scene* scene = fn_800C122C(render, fn_80094F98(&chara->mModel));
    unsigned int argb = ToArgb(scene->mUnk02C);

    atn::ColliEntry result;
    int attrId = CheckAttr(&result, chara, useNode, nodeCrc);
    if (attrId < 0) {
        return;
    }
    if (attrId == 28 || attrId == 29) {
        return;
    }
    position = result.mPosition + offset;
    if (attrId == 20 || attrId == 21) {
        position.y = -GetModelScene(chara->mModel)->mUnk154.w * GetModelScene(chara->mModel)->mUnk154.y + 0.01f;
    }
    if (attrId == 31) {
        position.y += 1.0f;
    }
    if (mLoading == 0) {
        const atn::EffFile* eff = GetEff(attrId, effNo);
        if (eff != 0) {
            PlayEffFile(this, *eff, position, rotation, 1.0f, FromArgb(argb));
        }
    }
}

void ColliAttrManager::PlaySe(const char* name, const CharaTask* chara, int useNode, unsigned int nodeCrc,
                              const atn::Vector3& offset, int side, float volume) {
    int seNo = fn_8020B208(name);
    if (mEnableSe == 0) {
        return;
    }
    atn::ColliEntry result;
    int attrId = CheckAttr(&result, chara, useNode, nodeCrc);
    if (attrId < 0) {
        return;
    }
    atn::Vector3 groundPosition = result.mPosition + offset;
    atn::Vector3 position = groundPosition;
    if (mLoading == 0) {
        const char* seName = GetSeName(attrId, seNo);
        if (seName == 0) {
            seName = GetSeName(0, seNo);
        }
        if (seName != 0) {
            char sideName[32];
            if (side != 0) {
                sprintf(sideName, "%s%s", seName, sideNames[side]);
                seName = sideName;
            }
            atn::SoundHandle sound = fn_800C344C(seName, volume, &position, 0, -1);
            if (lbl_8087EFE8 != 0) {
                fn_800CB688(&sound, lbl_8087EFE8->GetRandomPitch(), 0);
            }
        }
    }
}

void ColliAttrManager::PlayMapEfp(const CharaTask* chara) {
    if (mLoading == 0 && chara != 0 && mEfp.mField00 != 0) {
        atn::Color color;
        atn::Vector3 rotation;
        atn::Vector3 position;
        rotation.Set(0.0f, 0.0f, 0.0f);
        position.Set(0.0f, 0.0f, 0.0f);
        color.r = 1.0f;
        color.g = 1.0f;
        color.b = 1.0f;
        color.a = 1.0f;
        PlayEfp__Q23atn13EffectManagerFRCQ23atn7EfpFilePCQ23atn9ModelBasePCQ23atn13ModelInstanceRCQ23atn7Vector3RCQ23atn7Vector3fRCQ23atn5Coloriii(
            gPlayEffectGlobal__3gmk, mEfp, &chara->mModel, 0, position, rotation, 1.0f, color, -1, -1, 1);
    }
}

int ColliAttrManager::CheckAttr(atn::ColliEntry* result, const CharaTask* chara, int useNode,
                                unsigned int nodeCrc) {
    atn::Vector3 start;
    atn::Vector3 end;
    if (useNode != 0) {
        const atn::ModelBase& model = chara->mModel;
        start = GetNodePosition(model, nodeCrc) + atn::Vector3(0.0f, 5.0f, 0.0f);
    } else {
        start = chara->mPosition + atn::Vector3(0.0f, 5.0f, 0.0f);
    }
    end = start + atn::Vector3(0.0f, -15.0f, 0.0f);
    if (mForceAttrId >= 0) {
        result->mPosition = start;
        result->mPosition.y = 0.0f;
        return mForceAttrId;
    }
    atn::ColliList* colliList = lbl_8087EE98;
    if (fn_8004ED34(colliList, result, &start, &end, fn_80179D44(chara), &chara->mColliCapsule, 0)) {
        if (result->mTransform != 0) {
            return result->mTransform->mField00;
        }
        return -1;
    }
    return -1;
}
