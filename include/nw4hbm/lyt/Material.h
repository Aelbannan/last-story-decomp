#pragma once
#ifndef NW4HBM_LYT_MATERIAL_H
#define NW4HBM_LYT_MATERIAL_H

#include "nw4hbm/lyt/AnimTransform.h"
extern "C" unsigned char* memset(unsigned char* pDst, int val, unsigned long num);


struct GXColor {
    unsigned char r; // at 0x0
    unsigned char g; // at 0x1
    unsigned char b; // at 0x2
    unsigned char a; // at 0x3
};

struct GXColorS10 {
    short r; // at 0x0
    short g; // at 0x2
    short b; // at 0x4
    short a; // at 0x6
};

struct _GXTexObj {
    unsigned int mode0;     // at 0x0
    unsigned int mode1;     // at 0x4
    unsigned int image0;    // at 0x8
    unsigned int image3;    // at 0xC
    unsigned char* userData; // at 0x10
    unsigned int fmt;       // at 0x14
    unsigned int tlutName;  // at 0x18
    unsigned short loadCnt; // at 0x1C
    unsigned char loadFmt;  // at 0x1E
    unsigned char flags;    // at 0x1F
};

struct _GXTlutObj {
    unsigned int tlut;     // at 0x0
    unsigned int loadTlut0; // at 0x4
    unsigned short numEntries; // at 0x8
    unsigned short padding; // at 0xA
};

namespace nw4hbm {
namespace ut {

class Color : public GXColor {
public:
    Color() { *this = 0xFFFFFFFF; }
    Color(unsigned int color) { *this = color; }
    Color(int red, int green, int blue, int alpha) { Set(red, green, blue, alpha); }
    Color(const GXColor& clr) { *this = clr; }
    ~Color() {}

    void Set(int red, int green, int blue, int alpha) {
        r = (unsigned char)red;
        g = (unsigned char)green;
        b = (unsigned char)blue;
        a = (unsigned char)alpha;
    }
    Color& operator=(unsigned int color) {
        ToU32ref() = color;
        return *this;
    }
    Color& operator=(const GXColor& c) {
        ToU32ref() = *(const unsigned int*)&c;
        return *this;
    }
    unsigned int& ToU32ref() { return *(unsigned int*)this; }
    const unsigned int& ToU32ref() const { return *(const unsigned int*)this; }
    unsigned int ToU32() const { return ToU32ref(); }
    operator unsigned int() const { return ToU32ref(); }
    operator GXColorS10() const {
        GXColorS10 c;
        c.r = r;
        c.g = g;
        c.b = b;
        c.a = a;
        return c;
    }
    static const unsigned int WHITE = 0xFFFFFFFF;
};

} // namespace ut

namespace lyt {

class TexMap {
public:
    TexMap() { memset((unsigned char*)&mTexObj, 0, sizeof(_GXTexObj)); }
    void Set(const _GXTexObj& texObj) { mTexObj = texObj; }
    void ReplaceImage(TPLPalette* pPalette, unsigned int id);
    const _GXTexObj& GetTexObj() const { return mTexObj; }

    _GXTexObj mTexObj; // at 0x0
};

struct TexSRT {
    float translate[2]; // at 0x0
    float rotate;       // at 0x8
    float scale[2];     // at 0xC
};

struct TexCoordGen {
    TexCoordGen() {
        texGenType = 1;
        texGenSrc = 4;
        texMtx = 0x3C;
        reserve = 0;
    }
    void Set(unsigned char type, unsigned char src, unsigned char mtx) {
        texGenType = type;
        texGenSrc = src;
        texMtx = mtx;
    }
    unsigned char GetTexGenType() const { return texGenType; }
    unsigned char GetTexGenSrc() const { return texGenSrc; }
    unsigned char GetTexMtx() const { return texMtx; }

    unsigned char texGenType; // at 0x0
    unsigned char texGenSrc;  // at 0x1
    unsigned char texMtx;     // at 0x2
    unsigned char reserve;    // at 0x3
};

struct ChanCtrl {
    ChanCtrl() : matSrcCol(1), matSrcAlp(1), reserve1(0), reserve2(0) {}
    void Set(unsigned char colSrc, unsigned char alpSrc) {
        matSrcCol = colSrc;
        matSrcAlp = alpSrc;
    }
    unsigned char GetColorSrc() const { return matSrcCol; }
    unsigned char GetAlphaSrc() const { return matSrcAlp; }

    unsigned char matSrcCol; // at 0x0
    unsigned char matSrcAlp; // at 0x1
    unsigned char reserve1;  // at 0x2
    unsigned char reserve2;  // at 0x3
};

struct AlphaCompare {
    AlphaCompare() { Set(7, 0, 0, 7, 0); }
    void Set(unsigned char comp0, unsigned char ref0, unsigned char op, unsigned char comp1, unsigned char ref1) {
        comp = (unsigned char)((comp0 & 7) | ((comp1 & 7) << 4));
        this->op = op;
        this->ref0 = ref0;
        this->ref1 = ref1;
    }
    unsigned char GetComp0() const { return (unsigned char)(comp & 0xF); }
    unsigned char GetRef0() const { return ref0; }
    unsigned char GetOp() const { return op; }
    unsigned char GetComp1() const { return (unsigned char)((comp >> 4) & 0xF); }
    unsigned char GetRef1() const { return ref1; }

    unsigned char comp; // at 0x0
    unsigned char op;   // at 0x1
    unsigned char ref0; // at 0x2
    unsigned char ref1; // at 0x3
};

struct BlendMode {
    BlendMode() : type(1), srcFactor(4), dstFactor(5), op(15) {}
    unsigned char GetType() const { return type; }
    unsigned char GetSrcFactor() const { return srcFactor; }
    unsigned char GetDstFactor() const { return dstFactor; }
    unsigned char GetOp() const { return op; }

    unsigned char type;      // at 0x0
    unsigned char srcFactor; // at 0x1
    unsigned char dstFactor; // at 0x2
    unsigned char op;        // at 0x3
};

struct TevSwapMode {
    TevSwapMode() : bits(0) {}
    void Set(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
        bits = (unsigned char)(r | (g << 2) | (b << 4) | (a << 6));
    }
    unsigned char GetR() const { return (unsigned char)(bits & 3); }
    unsigned char GetG() const { return (unsigned char)((bits >> 2) & 3); }
    unsigned char GetB() const { return (unsigned char)((bits >> 4) & 3); }
    unsigned char GetA() const { return (unsigned char)((bits >> 6) & 3); }

    unsigned char bits; // at 0x0
    unsigned char padding[3];
};

struct IndirectStage {
    unsigned char texCoordGen; // at 0x0
    unsigned char texMap;      // at 0x1
    unsigned char scaleS;      // at 0x2
    unsigned char scaleT;      // at 0x3
};

struct TevStageInOp {
    unsigned char GetA() const { return (unsigned char)(ab & 0xF); }
    unsigned char GetB() const { return (unsigned char)((ab >> 4) & 0xF); }
    unsigned char GetC() const { return (unsigned char)(cd & 0xF); }
    unsigned char GetD() const { return (unsigned char)((cd >> 4) & 0xF); }
    unsigned char GetOp() const { return (unsigned char)(op & 0xF); }
    unsigned char GetBias() const { return (unsigned char)((op >> 4) & 3); }
    unsigned char GetScale() const { return (unsigned char)((op >> 6) & 3); }
    bool IsClamp() const { return (cl & 1) != 0; }
    unsigned char GetOutReg() const { return (unsigned char)((cl >> 1) & 3); }
    unsigned char GetKSel() const { return (unsigned char)((cl >> 3) & 0x1F); }

    unsigned char ab; // at 0x0
    unsigned char cd; // at 0x1
    unsigned char op; // at 0x2
    unsigned char cl; // at 0x3
};

struct TevStage {
    unsigned char GetTexCoordGen() const { return texCoordGen; }
    unsigned int GetTexMap() const { return texMap | ((swapSel & 1) << 8); }
    unsigned char GetColorChan() const { return colChan; }
    unsigned char GetRasSwapSel() const { return (unsigned char)((swapSel >> 1) & 3); }
    unsigned char GetTexSwapSel() const { return (unsigned char)((swapSel >> 3) & 3); }
    unsigned char GetColorInA() const { return colIn.GetA(); }
    unsigned char GetColorInB() const { return colIn.GetB(); }
    unsigned char GetColorInC() const { return colIn.GetC(); }
    unsigned char GetColorInD() const { return colIn.GetD(); }
    unsigned char GetColorOp() const { return colIn.GetOp(); }
    unsigned char GetColorBias() const { return colIn.GetBias(); }
    unsigned char GetColorScale() const { return colIn.GetScale(); }
    bool IsColorClamp() const { return colIn.IsClamp(); }
    unsigned char GetColorOutReg() const { return colIn.GetOutReg(); }
    unsigned char GetKColorSel() const { return colIn.GetKSel(); }
    unsigned char GetAlphaInA() const { return alpIn.GetA(); }
    unsigned char GetAlphaInB() const { return alpIn.GetB(); }
    unsigned char GetAlphaInC() const { return alpIn.GetC(); }
    unsigned char GetAlphaInD() const { return alpIn.GetD(); }
    unsigned char GetAlphaOp() const { return alpIn.GetOp(); }
    unsigned char GetAlphaBias() const { return alpIn.GetBias(); }
    unsigned char GetAlphaScale() const { return alpIn.GetScale(); }
    bool IsAlphaClamp() const { return alpIn.IsClamp(); }
    unsigned char GetAlphaOutReg() const { return alpIn.GetOutReg(); }
    unsigned char GetKAlphaSel() const { return alpIn.GetKSel(); }
    unsigned char GetIndMtxSel() const { return (unsigned char)((inBiMt >> 3) & 0xF); }
    unsigned char GetIndStage() const { return indStage; }
    unsigned char GetIndFormat() const { return (unsigned char)(indFoAdUtAl & 3); }
    unsigned char GetIndBiasSel() const { return (unsigned char)(inBiMt & 7); }
    unsigned char GetIndWrapS() const { return (unsigned char)(indWrap & 7); }
    unsigned char GetIndWrapT() const { return (unsigned char)((indWrap >> 3) & 7); }
    unsigned char IsIndAddPrev() const { return (unsigned char)((indFoAdUtAl >> 2) & 1); }
    unsigned char IsIndUtcLod() const { return (unsigned char)((indFoAdUtAl >> 3) & 1); }
    unsigned char GetIndAlphaSel() const { return (unsigned char)((indFoAdUtAl >> 4) & 3); }

    unsigned char texCoordGen; // at 0x0
    unsigned char colChan;     // at 0x1
    unsigned char texMap;      // at 0x2
    unsigned char swapSel;     // at 0x3
    TevStageInOp colIn;        // at 0x4
    TevStageInOp alpIn;        // at 0x8
    unsigned char indStage;    // at 0xC
    unsigned char inBiMt;      // at 0xD
    unsigned char indWrap;     // at 0xE
    unsigned char indFoAdUtAl; // at 0xF
};

namespace detail {

struct BitGXNums {
    unsigned int texMap : 4;
    unsigned int texSRT : 4;
    unsigned int texCoordGen : 4;
    unsigned int indSRT : 2;
    unsigned int indStage : 3;
    unsigned int tevSwap : 1;
    unsigned int tevStage : 5;
    unsigned int chanCtrl : 1;
    unsigned int matCol : 1;
    unsigned int alpComp : 1;
    unsigned int blendMode : 1;
};

} // namespace detail

class Material {
public:
    Material();
    virtual ~Material();
    virtual bool SetupGX(bool bModVtxCol, unsigned char alpha);
    virtual void BindAnimation(AnimTransform* pAnimTrans);
    virtual void UnbindAnimation(AnimTransform* pAnimTrans);
    virtual void UnbindAllAnimation();
    virtual void Animate();
    virtual AnimationLink* FindAnimationLink(AnimTransform* pAnimTrans);
    virtual void SetAnimationEnable(AnimTransform* pAnimTrans, bool bEnable);

    void Init();
    static void InitBitGXNums(detail::BitGXNums* ptr) {
        ptr->texMap = 0;
        ptr->texSRT = 0;
        ptr->texCoordGen = 0;
        ptr->indSRT = 0;
        ptr->indStage = 0;
        ptr->tevSwap = 0;
        ptr->tevStage = 0;
        ptr->chanCtrl = 0;
        ptr->matCol = 0;
        ptr->alpComp = 0;
        ptr->blendMode = 0;
    }
    void ReserveGXMem(
        unsigned char texMapNum, unsigned char texSRTNum, unsigned char texCoordGenNum, unsigned char tevStageNum,
        bool allocTevSwap, unsigned char indStageNum, unsigned char indSRTNum, bool allocChanCtrl, bool allocMatCol,
        bool allocAlpComp, bool allocBlendMode
    );

    TexMap* GetTexMapAry() { return (TexMap*)mpGXMem; }
    const TexMap* GetTexMapAry() const { return (const TexMap*)mpGXMem; }
    TexSRT* GetTexSRTAry();
    TexCoordGen* GetTexCoordGenAry();
    ChanCtrl* GetChanCtrlAry() {
        return (ChanCtrl*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) + mGXMemCap.texSRT * sizeof(TexSRT) +
                           mGXMemCap.texCoordGen * sizeof(TexCoordGen));
    }
    const ChanCtrl* GetChanCtrlAry() const {
        return (const ChanCtrl*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) + mGXMemCap.texSRT * sizeof(TexSRT) +
                                 mGXMemCap.texCoordGen * sizeof(TexCoordGen));
    }
    ut::Color* GetMatColAry() {
        return (ut::Color*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) + mGXMemCap.texSRT * sizeof(TexSRT) +
                            mGXMemCap.texCoordGen * sizeof(TexCoordGen) + mGXMemCap.chanCtrl * sizeof(ChanCtrl));
    }
    const ut::Color* GetMatColAry() const {
        return (const ut::Color*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) + mGXMemCap.texSRT * sizeof(TexSRT) +
                                  mGXMemCap.texCoordGen * sizeof(TexCoordGen) +
                                  mGXMemCap.chanCtrl * sizeof(ChanCtrl));
    }
    TevSwapMode* GetTevSwapAry() {
        return (TevSwapMode*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) + mGXMemCap.texSRT * sizeof(TexSRT) +
                              mGXMemCap.texCoordGen * sizeof(TexCoordGen) + mGXMemCap.chanCtrl * sizeof(ChanCtrl) +
                              mGXMemCap.matCol * sizeof(ut::Color));
    }
    const TevSwapMode* GetTevSwapAry() const {
        return (const TevSwapMode*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) +
                                    mGXMemCap.texSRT * sizeof(TexSRT) + mGXMemCap.texCoordGen * sizeof(TexCoordGen) +
                                    mGXMemCap.chanCtrl * sizeof(ChanCtrl) + mGXMemCap.matCol * sizeof(ut::Color));
    }
    AlphaCompare* GetAlphaComparePtr() {
        return (AlphaCompare*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) + mGXMemCap.texSRT * sizeof(TexSRT) +
                               mGXMemCap.texCoordGen * sizeof(TexCoordGen) + mGXMemCap.chanCtrl * sizeof(ChanCtrl) +
                               mGXMemCap.matCol * sizeof(ut::Color) + mGXMemCap.tevSwap * sizeof(TevSwapMode));
    }
    const AlphaCompare* GetAlphaComparePtr() const {
        return (const AlphaCompare*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) +
                                     mGXMemCap.texSRT * sizeof(TexSRT) + mGXMemCap.texCoordGen * sizeof(TexCoordGen) +
                                     mGXMemCap.chanCtrl * sizeof(ChanCtrl) + mGXMemCap.matCol * sizeof(ut::Color) +
                                     mGXMemCap.tevSwap * sizeof(TevSwapMode));
    }
    BlendMode* GetBlendModePtr() {
        return (BlendMode*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) + mGXMemCap.texSRT * sizeof(TexSRT) +
                            mGXMemCap.texCoordGen * sizeof(TexCoordGen) + mGXMemCap.chanCtrl * sizeof(ChanCtrl) +
                            mGXMemCap.matCol * sizeof(ut::Color) + mGXMemCap.tevSwap * sizeof(TevSwapMode) +
                            mGXMemCap.alpComp * sizeof(AlphaCompare));
    }
    const BlendMode* GetBlendModePtr() const {
        return (const BlendMode*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) +
                                  mGXMemCap.texSRT * sizeof(TexSRT) + mGXMemCap.texCoordGen * sizeof(TexCoordGen) +
                                  mGXMemCap.chanCtrl * sizeof(ChanCtrl) + mGXMemCap.matCol * sizeof(ut::Color) +
                                  mGXMemCap.tevSwap * sizeof(TevSwapMode) + mGXMemCap.alpComp * sizeof(AlphaCompare));
    }
    IndirectStage* GetIndirectStageAry() {
        return (IndirectStage*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) + mGXMemCap.texSRT * sizeof(TexSRT) +
                                mGXMemCap.texCoordGen * sizeof(TexCoordGen) + mGXMemCap.chanCtrl * sizeof(ChanCtrl) +
                                mGXMemCap.matCol * sizeof(ut::Color) + mGXMemCap.tevSwap * sizeof(TevSwapMode) +
                                mGXMemCap.alpComp * sizeof(AlphaCompare) + mGXMemCap.blendMode * sizeof(BlendMode));
    }
    const IndirectStage* GetIndirectStageAry() const {
        return (const IndirectStage*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) +
                                      mGXMemCap.texSRT * sizeof(TexSRT) + mGXMemCap.texCoordGen * sizeof(TexCoordGen) +
                                      mGXMemCap.chanCtrl * sizeof(ChanCtrl) + mGXMemCap.matCol * sizeof(ut::Color) +
                                      mGXMemCap.tevSwap * sizeof(TevSwapMode) +
                                      mGXMemCap.alpComp * sizeof(AlphaCompare) +
                                      mGXMemCap.blendMode * sizeof(BlendMode));
    }
    TexSRT* GetIndTexSRTAry();
    TevStage* GetTevStageAry() {
        return (TevStage*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) + mGXMemCap.texSRT * sizeof(TexSRT) +
                           mGXMemCap.texCoordGen * sizeof(TexCoordGen) + mGXMemCap.chanCtrl * sizeof(ChanCtrl) +
                           mGXMemCap.matCol * sizeof(ut::Color) + mGXMemCap.tevSwap * sizeof(TevSwapMode) +
                           mGXMemCap.alpComp * sizeof(AlphaCompare) + mGXMemCap.blendMode * sizeof(BlendMode) +
                           mGXMemCap.indStage * sizeof(IndirectStage) + mGXMemCap.indSRT * sizeof(TexSRT));
    }
    const TevStage* GetTevStageAry() const {
        return (const TevStage*)(mpGXMem + mGXMemCap.texMap * sizeof(TexMap) +
                                 mGXMemCap.texSRT * sizeof(TexSRT) + mGXMemCap.texCoordGen * sizeof(TexCoordGen) +
                                 mGXMemCap.chanCtrl * sizeof(ChanCtrl) + mGXMemCap.matCol * sizeof(ut::Color) +
                                 mGXMemCap.tevSwap * sizeof(TevSwapMode) +
                                 mGXMemCap.alpComp * sizeof(AlphaCompare) +
                                 mGXMemCap.blendMode * sizeof(BlendMode) +
                                 mGXMemCap.indStage * sizeof(IndirectStage) + mGXMemCap.indSRT * sizeof(TexSRT));
    }

    void SetName(const char* name);
    void SetTextureNum(unsigned char num);
    void SetTexCoordGenNum(unsigned char num);
    void SetTevStageNum(unsigned char num);
    void SetIndStageNum(unsigned char num);
    void SetColorElement(unsigned int colorType, short value);
    short GetColorElement(unsigned int colorType) const;
    void AddAnimationLink(AnimationLink* pAnimationLink);
    void SetTexture(unsigned char texMapIdx, const _GXTexObj& texObj);
    void ReplaceTexture(unsigned char texMapIdx, TPLPalette* pPalette);

    TexMap* GetTexturePtr(unsigned char idx) { return &GetTexMapAry()[idx]; }
    unsigned char GetTexSRTCap() const { return (unsigned char)mGXMemCap.texSRT; }
    unsigned char GetIndTexSRTCap() const { return (unsigned char)mGXMemCap.indSRT; }
    unsigned char GetTextureNum() const { return (unsigned char)mGXMemNum.texMap; }
    unsigned char GetTextureCap() const { return (unsigned char)mGXMemCap.texMap; }
    unsigned char GetTexCoordGenNum() const { return (unsigned char)mGXMemNum.texCoordGen; }
    const char* GetName() const { return mName; }
    bool IsUserAllocated() const { return mbUserAllocated; }
    bool IsBlendModeCap() const { return mGXMemCap.blendMode != 0; }
    bool IsAlphaCompareCap() const { return mGXMemCap.alpComp != 0; }
    bool IsTevSwapCap() const { return mGXMemCap.tevSwap != 0; }
    bool IsMatColorCap() const { return mGXMemCap.matCol != 0; }
    bool IsChanCtrlCap() const { return mGXMemCap.chanCtrl != 0; }
    void SetTexSRTElement(unsigned int texSRTIdx, unsigned int eleIdx, float value) {
        ((float*)&GetTexSRTAry()[texSRTIdx])[eleIdx] = value;
    }
    void SetIndTexSRTElement(unsigned int texSRTIdx, unsigned int eleIdx, float value) {
        ((float*)&GetIndTexSRTAry()[texSRTIdx])[eleIdx] = value;
    }
    ut::LinkList<AnimationLink, 0>* GetAnimationList() { return &mAnimList; }

protected:
    char mName[20];                          // at 0x4
    ut::LinkList<AnimationLink, 0> mAnimList; // at 0x18
    GXColorS10 mTevCols[3];                  // at 0x24
    ut::Color mTevKCols[4];                  // at 0x3C
    detail::BitGXNums mGXMemCap;             // at 0x4C
    detail::BitGXNums mGXMemNum;             // at 0x50
    bool mbUserAllocated;                    // at 0x54
    unsigned char mPadding55[3];             // at 0x55
    unsigned char* mpGXMem;                  // at 0x58
};

} // namespace lyt
} // namespace nw4hbm

#endif // NW4HBM_LYT_MATERIAL_H
