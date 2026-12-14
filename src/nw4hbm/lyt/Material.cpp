#include "nw4hbm/lyt/Material.h"

#include "nw4hbm/lyt/Layout.h"

namespace nw4hbm {
namespace math {
struct MTX34 {
    float m[12];
};
} // namespace math
} // namespace nw4hbm

extern "C" {
extern const float lbl_80764570[3];
extern const float lbl_80764574[3];
extern const float lbl_8076456C[3];
void GXSetNumChans(unsigned int num);
void GXSetChanCtrl(unsigned int chan, unsigned int enable, unsigned int ambSrc, unsigned int matSrc, unsigned int lightMask, unsigned int diffFn, unsigned int attenFn);
void GXSetChanMatColor(unsigned int chan, nw4hbm::ut::Color color);
void GXSetNumTexGens(unsigned int num);
void GXSetTexCoordGen2(unsigned int coord, unsigned int type, unsigned int src, unsigned int mtx, unsigned int normalize, unsigned int postMtx);
void GXLoadTexMtxImm(nw4hbm::math::MTX34 mtx, unsigned int texMtx, unsigned int type);
void GXInitTlutObj(_GXTlutObj* obj, unsigned char* tlut, unsigned int fmt, unsigned short numEntries);
void GXLoadTlut(_GXTlutObj* obj, unsigned int tlutName);
void GXInitTexObjTlut(_GXTexObj* obj, unsigned int tlutName);
void GXLoadTexObj(const _GXTexObj* obj, unsigned int mapID);
unsigned int GXGetTexObjFmt(const _GXTexObj* obj);
unsigned char* GXGetTexObjUserData(const _GXTexObj* obj);
unsigned int GXGetTexObjWrapS(const _GXTexObj* obj);
unsigned int GXGetTexObjWrapT(const _GXTexObj* obj);
void GXInitTexObjWrapMode(_GXTexObj* obj, unsigned int wrapS, unsigned int wrapT);
void GXInitTexObjUserData(_GXTexObj* obj, unsigned char* userData);
void GXSetTevColorS10(unsigned int reg, GXColorS10 color);
void GXSetTevKColor(unsigned int reg, nw4hbm::ut::Color color);
void GXSetTevSwapModeTable(unsigned int table, unsigned int r, unsigned int g, unsigned int b, unsigned int a);
void GXSetNumTevStages(unsigned int num);
void GXSetTevOrder(unsigned int stage, unsigned int texCoordGen, unsigned int texMap, unsigned int colorChan);
void GXSetTevSwapMode(unsigned int stage, unsigned int rasSel, unsigned int texSel);
void GXSetTevColorIn(unsigned int stage, unsigned int a, unsigned int b, unsigned int c, unsigned int d);
void GXSetTevColorOp(unsigned int stage, unsigned int op, unsigned int bias, unsigned int scale, unsigned int clamp, unsigned int outReg);
void GXSetTevKColorSel(unsigned int stage, unsigned int sel);
void GXSetTevAlphaIn(unsigned int stage, unsigned int a, unsigned int b, unsigned int c, unsigned int d);
void GXSetTevAlphaOp(unsigned int stage, unsigned int op, unsigned int bias, unsigned int scale, unsigned int clamp, unsigned int outReg);
void GXSetTevKAlphaSel(unsigned int stage, unsigned int sel);
void GXSetTevIndirect(unsigned int stage, unsigned int indStage, unsigned int format, unsigned int biasSel, unsigned int mtxSel, unsigned int wrapS, unsigned int wrapT, unsigned int addPrev, unsigned int utcLod, unsigned int alphaSel);
void GXSetTevDirect(unsigned int stage);
void GXSetNumIndStages(unsigned int num);
void GXSetIndTexOrder(unsigned int stage, unsigned int texCoordGen, unsigned int texMap);
void GXSetIndTexCoordScale(unsigned int stage, unsigned int scaleS, unsigned int scaleT);
void GXSetAlphaCompare(unsigned int comp0, unsigned int ref0, unsigned int op, unsigned int comp1, unsigned int ref1);
void GXSetBlendMode(unsigned int type, unsigned int srcFactor, unsigned int dstFactor, unsigned int op);
extern "C" const unsigned int lbl_80799080[8];
extern "C" const unsigned int lbl_807990A0[8];
}

extern "C" const GXColorS10 lbl_80764558[2];

namespace nw4hbm {
namespace math {
float Cos(float angle);
float Sin(float angle);
} // namespace math

namespace lyt {

namespace detail {
ut::Color MultipleAlpha(ut::Color color, unsigned char alpha);
AnimationLink* FindAnimationLink(ut::LinkList<AnimationLink, 0>* pAnimList, AnimTransform* pAnimTrans);
} // namespace detail

namespace {

const GXColorS10 DefaultWhiteColor = {0xFF, 0xFF, 0xFF, 0xFF};

bool operator==(const GXColorS10& a, const GXColorS10& b) {
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}
bool operator!=(const GXColorS10& a, const GXColorS10& b) {
    return !(a == b);
}

void CalcTextureMtx(math::MTX34* pMtx, const TexSRT& texSRT);
void SetIndTexMtx(unsigned int id, float (*mtx)[3]);

inline float CosDeg(float deg);
inline float SinDeg(float deg);

inline float CosDeg(float deg) {
    return math::Cos(deg * lbl_8076456C[0]);
}
inline float SinDeg(float deg) {
    return math::Sin(deg * lbl_8076456C[0]);
}

inline unsigned int GetTexMtx(unsigned int texMtxIdx) {
    return 30 + 3 * texMtxIdx;
}
inline unsigned int GetTexMtxIdx(unsigned int texMtx) {
    return (texMtx - 30) / 3;
}

void InitTexSRT(TexSRT* texSRTs, unsigned int num) {
    for (unsigned int i = 0; i < num; i++) {
        texSRTs[i].translate[0] = lbl_80764570[0];
        texSRTs[i].translate[1] = lbl_80764570[0];
        texSRTs[i].rotate = lbl_80764570[0];
        texSRTs[i].scale[0] = lbl_80764574[0];
        texSRTs[i].scale[1] = lbl_80764574[0];
    }
}

static inline void SetColorComponentValue(ut::Color* pCol, unsigned int compIdx, short value) {
    unsigned char u8Val;
    if (value < 0) {
        u8Val = 0;
    } else if (value > 0xFF) {
        u8Val = 0xFF;
    } else {
        u8Val = (unsigned char)value;
    }
    switch (compIdx % 4) {
        case 0: pCol->r = u8Val; break;
        case 1: pCol->g = u8Val; break;
        case 2: pCol->b = u8Val; break;
        case 3: pCol->a = u8Val; break;
        default: break;
    }
}

} // namespace
inline unsigned int CalcOffsetTexSRTAry(const detail::BitGXNums& bitGXNums) {
    return bitGXNums.texMap * sizeof(TexMap);
}
inline unsigned int CalcOffsetTexCoordGenAry(const detail::BitGXNums& bitGXNums) {
    return bitGXNums.texSRT * sizeof(TexSRT) + CalcOffsetTexSRTAry(bitGXNums);
}
inline unsigned int CalcOffsetChanCtrlAry(const detail::BitGXNums& bitGXNums) {
    return bitGXNums.texCoordGen * sizeof(TexCoordGen) + CalcOffsetTexCoordGenAry(bitGXNums);
}
inline unsigned int CalcOffsetMatColAry(const detail::BitGXNums& bitGXNums) {
    return bitGXNums.chanCtrl * sizeof(ChanCtrl) + CalcOffsetChanCtrlAry(bitGXNums);
}
inline unsigned int CalcOffsetTevSwapAry(const detail::BitGXNums& bitGXNums) {
    return bitGXNums.matCol * sizeof(ut::Color) + CalcOffsetMatColAry(bitGXNums);
}
inline unsigned int CalcOffsetAlphaCompare(const detail::BitGXNums& bitGXNums) {
    return bitGXNums.tevSwap * sizeof(TevSwapMode) + CalcOffsetTevSwapAry(bitGXNums);
}
inline unsigned int CalcOffsetBlendMode(const detail::BitGXNums& bitGXNums) {
    return bitGXNums.alpComp * sizeof(AlphaCompare) + CalcOffsetAlphaCompare(bitGXNums);
}
inline unsigned int CalcOffsetIndirectStageAry(const detail::BitGXNums& bitGXNums) {
    return bitGXNums.blendMode * sizeof(BlendMode) + CalcOffsetBlendMode(bitGXNums);
}
inline unsigned int CalcOffsetIndTexSRTAry(const detail::BitGXNums& bitGXNums) {
    return bitGXNums.indStage * sizeof(IndirectStage) + CalcOffsetIndirectStageAry(bitGXNums);
}


Material::~Material() {
    UnbindAllAnimation();
    if (mpGXMem) {
        Layout::FreeMemory(mpGXMem);
        mpGXMem = 0;
    }
}

void Material::ReserveGXMem(
    unsigned char texMapNum, unsigned char texSRTNum, unsigned char texCoordGenNum, unsigned char tevStageNum,
    bool allocTevSwap, unsigned char indStageNum, unsigned char indSRTNum, bool allocChanCtrl, bool allocMatCol,
    bool allocAlpComp, bool allocBlendMode
) {
    int tevSwapNum = allocTevSwap;
    int chanCtrlNum = allocChanCtrl;
    int matColNum = allocMatCol;
    int alpCompNum = allocAlpComp;
    int blendModeNum = allocBlendMode;
    if (mGXMemCap.texMap < texMapNum || mGXMemCap.texSRT < texSRTNum || mGXMemCap.texCoordGen < texCoordGenNum ||
        mGXMemCap.tevStage < tevStageNum || mGXMemCap.tevSwap < tevSwapNum || mGXMemCap.indStage < indStageNum ||
        mGXMemCap.indSRT < indSRTNum || mGXMemCap.chanCtrl < chanCtrlNum || mGXMemCap.matCol < matColNum ||
        mGXMemCap.alpComp < alpCompNum || mGXMemCap.blendMode < blendModeNum) {
        if (mpGXMem) {
            Layout::FreeMemory(mpGXMem);
            mpGXMem = 0;
            InitBitGXNums(&mGXMemCap);
            InitBitGXNums(&mGXMemNum);
        }
        mpGXMem = Layout::AllocMemory(
            (texCoordGenNum + chanCtrlNum + matColNum + tevSwapNum + alpCompNum + blendModeNum + indStageNum) * 4 +
            texMapNum * sizeof(TexMap) + tevStageNum * sizeof(TevStage) + texSRTNum * sizeof(TexSRT) +
            indSRTNum * sizeof(TexSRT)
        );

        if (mpGXMem) {
            mGXMemCap.texMap = texMapNum;
            mGXMemCap.texSRT = texSRTNum;
            mGXMemCap.texCoordGen = texCoordGenNum;
            mGXMemCap.indSRT = indSRTNum;
            mGXMemCap.indStage = indStageNum;
            mGXMemCap.tevSwap = tevSwapNum;
            mGXMemCap.tevStage = tevStageNum;
            mGXMemCap.chanCtrl = chanCtrlNum;
            mGXMemCap.matCol = matColNum;
            mGXMemCap.alpComp = alpCompNum;
            mGXMemCap.blendMode = blendModeNum;

            mGXMemNum.texSRT = mGXMemCap.texSRT;
            InitTexSRT(GetTexSRTAry(), mGXMemNum.texSRT);

            mGXMemNum.indSRT = mGXMemCap.indSRT;
            InitTexSRT(GetIndTexSRTAry(), mGXMemNum.indSRT);

            mGXMemNum.chanCtrl = mGXMemCap.chanCtrl;
            if (mGXMemNum.chanCtrl != 0) {
                GetChanCtrlAry()[0] = ChanCtrl();
            }

            mGXMemNum.matCol = mGXMemCap.matCol;
            if (mGXMemNum.matCol != 0) {
                GetMatColAry()[0] = 0xFFFFFFFF;
            }

            mGXMemNum.tevSwap = mGXMemCap.tevSwap;
            if (mGXMemNum.tevSwap != 0) {
                TevSwapMode* tevSwaps = GetTevSwapAry();
                tevSwaps[0].Set(0, 1, 2, 3);
                tevSwaps[1].Set(0, 0, 0, 3);
                tevSwaps[2].Set(1, 1, 1, 3);
                tevSwaps[3].Set(2, 2, 2, 3);
            }

            mGXMemNum.alpComp = mGXMemCap.alpComp;
            if (mGXMemNum.alpComp != 0) {
                *GetAlphaComparePtr() = AlphaCompare();
            }

            mGXMemNum.blendMode = mGXMemCap.blendMode;
            if (mGXMemNum.blendMode != 0) {
                *GetBlendModePtr() = BlendMode();
            }
        }
    }
}

TexSRT* Material::GetTexSRTAry() {
    return (TexSRT*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap));
}

TexCoordGen* Material::GetTexCoordGenAry() {
    return (TexCoordGen*)(mpGXMem + CalcOffsetTexCoordGenAry(mGXMemCap));
}

TexSRT* Material::GetIndTexSRTAry() {
    return (TexSRT*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) + mGXMemCap.texSRT * sizeof(TexSRT) +
                     mGXMemCap.texCoordGen * sizeof(TexCoordGen) + mGXMemCap.chanCtrl * sizeof(ChanCtrl) +
                     mGXMemCap.matCol * sizeof(ut::Color) + mGXMemCap.tevSwap * sizeof(TevSwapMode) +
                     mGXMemCap.alpComp * sizeof(AlphaCompare) + mGXMemCap.blendMode * sizeof(BlendMode) +
                     mGXMemCap.indStage * sizeof(IndirectStage));
}

void Material::SetTextureNum(unsigned char num) {
    if (num != 0) {
        TexMap* texMaps = GetTexMapAry();
        for (unsigned int i = mGXMemNum.texMap; i < num; i++) {
            new (&texMaps[i]) TexMap();
        }
    }
    mGXMemNum.texMap = num;
}

void Material::SetTexCoordGenNum(unsigned char num) {
    if (num != 0) {
        TexCoordGen* texCoordGens = GetTexCoordGenAry();
        for (unsigned int i = mGXMemNum.texCoordGen; i < num; i++) {
            texCoordGens[i] = TexCoordGen();
        }
    }
    mGXMemNum.texCoordGen = num;
}

void Material::ReplaceTexture(unsigned char texMapIdx, TPLPalette* pPalette) {
    TexMap* pTexMap = &GetTexMapAry()[texMapIdx];
    unsigned int wrapS = GXGetTexObjWrapS(&pTexMap->mTexObj);
    unsigned int wrapT = GXGetTexObjWrapT(&pTexMap->mTexObj);
    pTexMap->ReplaceImage(pPalette, 0);
    GXInitTexObjWrapMode(&pTexMap->mTexObj, wrapS, wrapT);
}

void Material::SetTexture(unsigned char texMapIdx, const _GXTexObj& texObj) {
    TexMap* pTexMap = &GetTexMapAry()[texMapIdx];
    pTexMap->mTexObj = texObj;
    GXInitTexObjUserData(&pTexMap->mTexObj, 0);
}

void Material::SetColorElement(unsigned int colorType, short value) {
    switch (colorType) {
        case 0:
        case 1:
        case 2:
        case 3: {
            if (mGXMemNum.matCol < 1) {
                break;
            }
            ut::Color* matCols = GetMatColAry();
            SetColorComponentValue(matCols, colorType, value);
            break;
        }
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15: {
            unsigned int regIdx = (colorType - 4) / 4;
            switch ((colorType - 4) % 4) {
                case 0: mTevCols[regIdx].r = value; break;
                case 1: mTevCols[regIdx].g = value; break;
                case 2: mTevCols[regIdx].b = value; break;
                case 3: mTevCols[regIdx].a = value; break;
            }
        } break;
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31: {
            unsigned int regIdx = (colorType - 16) / 4;
            SetColorComponentValue(&mTevKCols[regIdx], colorType - 16, value);
        } break;
        default: break;
    }
}


bool Material::SetupGX(bool bModVtxCol, unsigned char alpha) {
    bool bUseVtxCol = true;
    bool bUseMatCol = false;
    GXSetNumChans(1);
    if (IsChanCtrlCap()) {
        const ChanCtrl* chanCtrls = GetChanCtrlAry();
        GXSetChanCtrl(0, 0, 0, chanCtrls->GetColorSrc(), 0, 0, 2);
        GXSetChanCtrl(2, 0, 0, chanCtrls->GetAlphaSrc(), 0, 0, 2);

        bUseVtxCol = chanCtrls->GetColorSrc() == 1 || chanCtrls->GetAlphaSrc() == 1;
        bUseMatCol = chanCtrls->GetColorSrc() == 0 || chanCtrls->GetAlphaSrc() == 0;
    } else {
        GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    }

    bool bUseRasStage = false;
    if (bUseVtxCol) {
        bUseRasStage = bUseRasStage || bModVtxCol;
    }

    if (bUseMatCol) {
        ut::Color matCol = 0xFFFFFFFF;
        if (IsMatColorCap()) {
            matCol = GetMatColAry()[0];
        }
        matCol = detail::MultipleAlpha(matCol, alpha);
        GXSetChanMatColor(4, matCol);
        bUseRasStage = bUseRasStage || matCol != 0xFFFFFFFF;
    }
    bool bSetTexMtx = false;
    bool bUseTexMtx[10];
    for (int i = 0; i < 10; i++) {
        bUseTexMtx[i] = false;
    }
    GXSetNumTexGens(mGXMemNum.texCoordGen);
    if (mGXMemNum.texCoordGen != 0) {
        const TexCoordGen* texCoordGens = GetTexCoordGenAry();
        for (int i = 0; i < mGXMemNum.texCoordGen; i++) {
            unsigned int texMtx = texCoordGens[i].GetTexMtx();
            if (texCoordGens[i].GetTexGenType() == 1 && texMtx != 0x3C) {
                bUseTexMtx[GetTexMtxIdx(texMtx)] = true;
                bSetTexMtx = true;
            }
            GXSetTexCoordGen2(i, texCoordGens[i].GetTexGenType(), texCoordGens[i].GetTexGenSrc(), texMtx, 0, 0x7D);
        }
    }
    if (bSetTexMtx) {
        const TexSRT* texSRTs = GetTexSRTAry();

        for (unsigned char i = 0; i < mGXMemNum.texSRT; i++) {
            if (bUseTexMtx[i]) {
                math::MTX34 texMtx;
                CalcTextureMtx(&texMtx, texSRTs[i]);
                GXLoadTexMtxImm(texMtx, GetTexMtx(i), 1);
            }
        }
    }

    if (mGXMemNum.texMap) {
        unsigned int tlutID = 0;

        const TexMap* texMaps = GetTexMapAry();
        for (int i = 0; i < mGXMemNum.texMap; i++) {
            _GXTexObj texObj = texMaps[i].mTexObj;
            unsigned int texFmt = GXGetTexObjFmt(&texObj);
            if (texFmt == 8 || texFmt == 9) {
                TPLPalette* pPalette = (TPLPalette*)GXGetTexObjUserData(&texObj);
                if (pPalette) {
                    _GXTlutObj tlutObj;
                    GXInitTlutObj(&tlutObj, pPalette->tlut, pPalette->format, pPalette->numEntries);
                    GXLoadTlut(&tlutObj, tlutID);
                    GXInitTexObjTlut(&texObj, tlutID);
                    tlutID++;
                }
            }
            GXLoadTexObj(&texObj, (unsigned int)i);
        }
    }

    GXSetTevColorS10(0, mTevCols[0]);
    GXSetTevColorS10(1, mTevCols[1]);
    GXSetTevColorS10(2, mTevCols[2]);
    GXSetTevKColor(0, mTevKCols[0]);
    GXSetTevKColor(1, mTevKCols[1]);
    GXSetTevKColor(2, mTevKCols[2]);
    GXSetTevKColor(3, mTevKCols[3]);

    if (IsTevSwapCap()) {
        const TevSwapMode* tevSwaps = GetTevSwapAry();
        for (int i = 0; i < 4; i++) {
            GXSetTevSwapModeTable(i, tevSwaps[i].GetR(), tevSwaps[i].GetG(), tevSwaps[i].GetB(), tevSwaps[i].GetA());
        }
    } else {
        GXSetTevSwapModeTable(0, 0, 1, 2, 3);
        GXSetTevSwapModeTable(1, 0, 0, 0, 3);
        GXSetTevSwapModeTable(2, 1, 1, 1, 3);
        GXSetTevSwapModeTable(3, 2, 2, 2, 3);
    }

    bool bSetIndTexMtx = false;
    bool bUseIndTexMtx[3];
    for (int i = 0; i < 3; i++) {
        bUseIndTexMtx[i] = false;
    }
    if (mGXMemNum.tevStage != 0) {
        GXSetNumTevStages(mGXMemNum.tevStage);
        const TevStage* tevStages = GetTevStageAry();
        for (int i = 0; i < mGXMemNum.tevStage; i++) {
            unsigned int tevStage = (unsigned int)i;
            GXSetTevOrder(
                tevStage, tevStages[i].GetTexCoordGen(), tevStages[i].GetTexMap(), tevStages[i].GetColorChan()
            );
            GXSetTevSwapMode(tevStage, tevStages[i].GetRasSwapSel(), tevStages[i].GetTexSwapSel());
            GXSetTevColorIn(
                tevStage, tevStages[i].GetColorInA(), tevStages[i].GetColorInB(), tevStages[i].GetColorInC(),
                tevStages[i].GetColorInD()
            );
            GXSetTevColorOp(
                tevStage, tevStages[i].GetColorOp(), tevStages[i].GetColorBias(), tevStages[i].GetColorScale(),
                tevStages[i].IsColorClamp(), tevStages[i].GetColorOutReg()
            );
            GXSetTevKColorSel(tevStage, tevStages[i].GetKColorSel());
            GXSetTevAlphaIn(
                tevStage, tevStages[i].GetAlphaInA(), tevStages[i].GetAlphaInB(), tevStages[i].GetAlphaInC(),
                tevStages[i].GetAlphaInD()
            );
            GXSetTevAlphaOp(
                tevStage, tevStages[i].GetAlphaOp(), tevStages[i].GetAlphaBias(), tevStages[i].GetAlphaScale(),
                tevStages[i].IsAlphaClamp(), tevStages[i].GetAlphaOutReg()
            );
            GXSetTevKAlphaSel(tevStage, tevStages[i].GetKAlphaSel());
            unsigned int indMtxSel = tevStages[i].GetIndMtxSel();
            GXSetTevIndirect(
                tevStage, tevStages[i].GetIndStage(), tevStages[i].GetIndFormat(), tevStages[i].GetIndBiasSel(),
                indMtxSel, tevStages[i].GetIndWrapS(), tevStages[i].GetIndWrapT(), tevStages[i].IsIndAddPrev(),
                tevStages[i].IsIndUtcLod(), tevStages[i].GetIndAlphaSel()
            );
            if (1 <= indMtxSel && indMtxSel <= 3) {
                bUseIndTexMtx[indMtxSel - 1] = true;
                bSetIndTexMtx = true;
            }
        }
        bUseRasStage = true;
    } else {
        unsigned char tevStageID = 0;
        if (mGXMemNum.texMap == 0) {
            unsigned int tevStage = 0;
            GXSetTevOrder(tevStage, 0xFF, 0xFF, 4);
            GXSetTevColorIn(tevStage, 0xF, 4, 0xA, 0xF);
            GXSetTevAlphaIn(tevStage, 7, 2, 5, 7);
            bUseRasStage = true;
            tevStageID = 1;
        } else {
            if (mGXMemNum.texMap == 1) {
                unsigned int tevStage = 0;
                GXSetTevOrder(tevStage, 0, 0, 0xFF);
                GXSetTevColorIn(tevStage, 2, 4, 8, 0xF);
                GXSetTevAlphaIn(tevStage, 1, 2, 4, 7);
                tevStageID = 1;
            } else {
                if (mGXMemNum.texMap == 2) {
                    unsigned int tevStage = 0;
                    GXSetTevOrder(tevStage, 0, 0, 0xFF);
                    GXSetTevColorIn(tevStage, 0xF, 0xF, 0xF, 8);
                    GXSetTevAlphaIn(tevStage, 7, 7, 7, 4);

                    tevStage = 1;
                    GXSetTevOrder(tevStage, 1, 1, 0xFF);
                    GXSetTevColorIn(tevStage, 8, 0, 0xE, 0xF);
                    GXSetTevAlphaIn(tevStage, 4, 0, 0xE, 7);
                    GXSetTevKColorSel(tevStage, lbl_80799080[0]);
                    GXSetTevKAlphaSel(tevStage, lbl_807990A0[0]);
                    tevStageID = 2;

                } else {
                    for (int i = 0; i < mGXMemNum.texMap; i++) {
                        unsigned int tevStage = tevStageID;
                        GXSetTevOrder(tevStage, (unsigned int)i, (unsigned int)i, 0xFF);
                        unsigned int colDIn = i == 0 ? 0xF : 0;
                        unsigned int alpDIn = i == 0 ? 7 : 0;
                        GXSetTevColorIn(tevStage, 0xF, 8, 0xE, colDIn);
                        GXSetTevAlphaIn(tevStage, 7, 4, 0xE, alpDIn);
                        GXSetTevKColorSel(tevStage, lbl_80799080[i]);
                        GXSetTevKAlphaSel(tevStage, lbl_807990A0[i]);
                        tevStageID++;
                    }
                }
                if (mTevCols[0] != lbl_80764558[0] || mTevCols[1] != DefaultWhiteColor) {
                    unsigned int tevStage = tevStageID;
                    GXSetTevOrder(tevStage, 0xFF, 0xFF, 0xFF);
                    GXSetTevColorIn(tevStage, 2, 4, 0, 0xF);
                    GXSetTevAlphaIn(tevStage, 1, 2, 0, 7);
                    tevStageID++;
                }
            }
            if (bUseRasStage) {
                unsigned int tevStage = tevStageID;
                GXSetTevOrder(tevStage, 0xFF, 0xFF, 4);
                GXSetTevColorIn(tevStage, 0xF, 0, 0xA, 0xF);
                GXSetTevAlphaIn(tevStage, 7, 0, 5, 7);
                tevStageID++;
            }
        }

        const unsigned char tevStageNum = tevStageID;

        for (unsigned char id = 0; id < tevStageNum; id++) {
            unsigned int tevStage = id;
            GXSetTevColorOp(tevStage, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(tevStage, 0, 0, 0, 1, 0);
            GXSetTevDirect(tevStage);
            GXSetTevSwapMode(tevStage, 0, 0);
        }
        GXSetNumTevStages(tevStageNum);
    }
    if (bSetIndTexMtx) {
        const TexSRT* indTexSRTs = GetIndTexSRTAry();
        for (int i = 0; i < mGXMemNum.indSRT; i++) {
            if (bUseIndTexMtx[i]) {
                float mtx[2][3];
                float cosR = CosDeg(indTexSRTs[i].rotate);
                float sinR = SinDeg(indTexSRTs[i].rotate);
                mtx[0][0] = cosR * indTexSRTs[i].scale[0];
                mtx[0][1] = -sinR * indTexSRTs[i].scale[1];
                mtx[0][2] = indTexSRTs[i].translate[0];
                mtx[1][0] = sinR * indTexSRTs[i].scale[0];
                mtx[1][1] = cosR * indTexSRTs[i].scale[1];
                mtx[1][2] = indTexSRTs[i].translate[1];
                SetIndTexMtx((unsigned int)(i + 1), mtx);
            }
        }
    }

    GXSetNumIndStages(mGXMemNum.indStage);
    if (mGXMemNum.indStage != 0) {
        const IndirectStage* indirectStages = GetIndirectStageAry();
        for (int i = 0; i < mGXMemNum.indStage; i++) {
            unsigned int indStage = (unsigned int)i;
            GXSetIndTexOrder(indStage, indirectStages[i].texCoordGen, indirectStages[i].texMap);
            GXSetIndTexCoordScale(indStage, indirectStages[i].scaleS, indirectStages[i].scaleT);
        }
    }
    if (IsAlphaCompareCap()) {
        const AlphaCompare* pAlpComp = GetAlphaComparePtr();
        GXSetAlphaCompare(
            pAlpComp->GetComp0(), pAlpComp->GetRef0(), pAlpComp->GetOp(), pAlpComp->GetComp1(), pAlpComp->GetRef1()
        );
    } else {
        GXSetAlphaCompare(7, 0, 0, 7, 0);
    }
    if (IsBlendModeCap()) {
        const BlendMode* pBlendMode = GetBlendModePtr();
        GXSetBlendMode(
            pBlendMode->GetType(), pBlendMode->GetSrcFactor(), pBlendMode->GetDstFactor(), pBlendMode->GetOp()
        );

    } else {
        GXSetBlendMode(1, 4, 5, 15);
    }
    return bUseRasStage && bUseVtxCol;
}

void Material::BindAnimation(AnimTransform* pAnimTrans) {
    pAnimTrans->Bind(this);
}

void Material::UnbindAnimation(AnimTransform* pAnimTrans) {
    ut::LinkList<AnimationLink, 0>::Iterator it = mAnimList.GetBeginIter();
    while (it != mAnimList.GetEndIter()) {
        ut::LinkList<AnimationLink, 0>::Iterator currIt = it++;
        if (pAnimTrans == 0 || currIt->GetAnimTransform() == pAnimTrans) {
            mAnimList.Erase(currIt);
            currIt->Set(0, 0);
        }
    }
}

void Material::UnbindAllAnimation() {
    UnbindAnimation(0);
}

void Material::Animate() {
    for (ut::LinkList<AnimationLink, 0>::Iterator it = mAnimList.GetBeginIter(); it != mAnimList.GetEndIter(); it++) {
        if (it->IsEnable()) {
            AnimTransform* pAnimTrans = it->GetAnimTransform();
            pAnimTrans->Animate(it->GetIndex(), this);
        }
    }
}

void Material::AddAnimationLink(AnimationLink* pAnimationLink) {
    mAnimList.PushBack(pAnimationLink);
}

AnimationLink* Material::FindAnimationLink(AnimTransform* pAnimTrans) {
    return detail::FindAnimationLink(&mAnimList, pAnimTrans);
}

void Material::SetAnimationEnable(AnimTransform* pAnimTrans, bool bEnable) {
    AnimationLink* pAnimLink = FindAnimationLink(pAnimTrans);
    if (pAnimLink) {
        pAnimLink->SetEnable(bEnable);
    }
}

} // namespace lyt
} // namespace nw4hbm
