#include "atn/TextureCompositeCopy.h"
#include "atn/TextureCompositeCopyAlpha.h"
#include "atn/TextureCompositeMaskIntensitySingle.h"
struct GxContext {};
struct TexColor {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
    TexColor() {}
    void Set(int red, int green, int blue, int alpha) {
        r = (unsigned char)red;
        g = (unsigned char)green;
        b = (unsigned char)blue;
        a = (unsigned char)alpha;
    }
};
extern "C" {
extern GxContext* lbl_8087EEE0;
extern GxContext* lbl_8087EFB4;
extern float lbl_8088120C;
extern float lbl_80881210;  // 0.25f  // 255.0f
void GXSetNumTexGens(unsigned int num);
void GXSetNumChans(unsigned int num);
void GXSetNumTevStages(unsigned int num);
void GXSetNumIndStages(unsigned int num);
void GXSetTevSwapModeTable(unsigned int table, unsigned int r, unsigned int g, unsigned int b, unsigned int a);
void GXSetTexCoordGen2(unsigned int coord, unsigned int type, unsigned int src, unsigned int mtx, unsigned int normalize, unsigned int postMtx);
void GXSetTevKColor(unsigned int reg, TexColor color);
void GXSetTevKColorSel(unsigned int stage, unsigned int sel);
void GXSetTevKAlphaSel(unsigned int stage, unsigned int sel);
void GXSetTevSwapMode(unsigned int stage, unsigned int rasSel, unsigned int texSel);
void GXSetTevColorIn(unsigned int stage, unsigned int a, unsigned int b, unsigned int c, unsigned int d);
void GXSetTevColorOp(unsigned int stage, unsigned int bias, unsigned int comp, unsigned int clamp, unsigned int reg, unsigned int op);
void GXSetTevAlphaIn(unsigned int stage, unsigned int a, unsigned int b, unsigned int c, unsigned int d);
void GXSetTevAlphaOp(unsigned int stage, unsigned int bias, unsigned int comp, unsigned int clamp, unsigned int reg, unsigned int op);
void GXSetTevOrder(unsigned int stage, unsigned int texCoordGen, unsigned int texMap, unsigned int colorChan);
void GXSetTevDirect(unsigned int stage);
void GXSetZMode(unsigned int enable, unsigned int func, unsigned int update);
void GXSetBlendMode(unsigned int type, unsigned int srcFactor, unsigned int dstFactor, unsigned int op);
void fn_800763FC(GxContext* context, atn::TextureObject* texture, int mode);
void fn_800BFB70(GxContext* context);
}

namespace atn {
TextureCompositeCopy::~TextureCompositeCopy() {}

void TextureCompositeCopy::Execute() {
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 1, 2, 3);
    GXSetTevSwapModeTable(2, 0, 1, 2, 3);
    GXSetTevSwapModeTable(3, 0, 1, 2, 3);
    fn_800763FC(lbl_8087EEE0, mTexture, 0);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    TexColor color;
    color.r = (unsigned char)(int)(lbl_8088120C * mColorR);
    color.g = (unsigned char)(int)(lbl_8088120C * mColorG);
    color.b = (unsigned char)(int)(lbl_8088120C * mColorB);
    color.a = (unsigned char)(int)(lbl_8088120C * mColorA);
    GXSetTevKColor(0, color);
    GXSetTevKColorSel(0, 12);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevColorIn(0, 15, 8, 14, 15);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 7, 4, 6, 7);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevOrder(0, 0, 0, 255);
    GXSetTevDirect(0);
    GXSetZMode(0, 3, 0);
    GXSetBlendMode(0, 4, 5, 3);
    fn_800BFB70(lbl_8087EFB4);
}
TextureCompositeCopyAlpha::~TextureCompositeCopyAlpha() {}

void TextureCompositeCopyAlpha::Execute() {
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetTevSwapModeTable(0, 3, 3, 3, 3);
    fn_800763FC(lbl_8087EEE0, mTexture, 0);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    TexColor color;
    color.r = (unsigned char)(int)(lbl_8088120C * mColorR);
    color.g = (unsigned char)(int)(lbl_8088120C * mColorG);
    color.b = (unsigned char)(int)(lbl_8088120C * mColorB);
    color.a = (unsigned char)(int)(lbl_8088120C * mColorA);
    GXSetTevKColor(0, color);
    GXSetTevKColorSel(0, 12);
    GXSetTevSwapMode(0, 0, 0);
    GXSetTevColorIn(0, 15, 8, 14, 15);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 7, 4, 6, 7);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevOrder(0, 0, 0, 255);
    GXSetTevDirect(0);
    GXSetZMode(0, 3, 0);
    GXSetBlendMode(0, 4, 5, 3);
    fn_800BFB70(lbl_8087EFB4);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
}
TextureCompositeMaskIntensitySingle::~TextureCompositeMaskIntensitySingle() {}

void TextureCompositeMaskIntensitySingle::Execute() {
    GXSetNumTexGens(3);
    GXSetNumChans(0);
    GXSetNumTevStages(5);
    GXSetNumIndStages(0);
    fn_800763FC(lbl_8087EEE0, mMaskTexture, 0);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    fn_800763FC(lbl_8087EEE0, mTexture, 1);
    GXSetTexCoordGen2(1, 1, 4, 60, 0, 125);
    fn_800763FC(lbl_8087EEE0, mIntensityTexture, 2);
    GXSetTexCoordGen2(2, 1, 4, 60, 0, 125);
    TexColor color;
    float maskColorR = mMaskColorR * lbl_80881210;
    float maskColorG = mMaskColorG * lbl_80881210;
    float maskColorB = mMaskColorB * lbl_80881210;
    float maskColorA = mMaskColorA * lbl_80881210;
    color.r = (unsigned char)(int)(lbl_8088120C * maskColorR);
    color.g = (unsigned char)(int)(lbl_8088120C * maskColorG);
    color.b = (unsigned char)(int)(lbl_8088120C * maskColorB);
    color.a = (unsigned char)(int)(lbl_8088120C * maskColorA);
    GXSetTevKColor(0, color);
    TexColor color2;
    color2.r = (unsigned char)(int)(lbl_8088120C * mIntensityColorR);
    color2.g = (unsigned char)(int)(lbl_8088120C * mIntensityColorG);
    color2.b = (unsigned char)(int)(lbl_8088120C * mIntensityColorB);
    color2.a = (unsigned char)(int)(lbl_8088120C * mIntensityColorA);
    GXSetTevKColor(1, color2);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetTevSwapModeTable(1, 0, 0, 0, 0);
    GXSetTevSwapModeTable(2, 1, 1, 1, 1);
    GXSetTevSwapModeTable(3, 2, 2, 2, 2);
    GXSetTevSwapMode(0, 1, 1);
    GXSetTevKColorSel(0, 17);
    GXSetTevColorIn(0, 15, 14, 8, 15);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevOrder(0, 0, 0, 255);
    GXSetTevDirect(0);
    GXSetTevKAlphaSel(0, 17);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 7, 6, 4, 7);
    GXSetTevSwapMode(1, 2, 2);
    GXSetTevKColorSel(1, 21);
    GXSetTevColorIn(1, 15, 14, 8, 0);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevOrder(1, 0, 0, 255);
    GXSetTevDirect(1);
    GXSetTevKAlphaSel(1, 21);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(1, 7, 6, 4, 0);
    GXSetTevSwapMode(2, 3, 3);
    GXSetTevKColorSel(2, 25);
    GXSetTevColorIn(2, 15, 14, 8, 0);
    GXSetTevColorOp(2, 0, 0, 0, 1, 0);
    GXSetTevOrder(2, 0, 0, 255);
    GXSetTevDirect(2);
    GXSetTevKAlphaSel(2, 25);
    GXSetTevAlphaOp(2, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(2, 7, 6, 4, 0);
    GXSetTevSwapMode(3, 0, 0);
    GXSetTevColorIn(3, 15, 8, 0, 15);
    GXSetTevColorOp(3, 0, 0, 0, 1, 0);
    GXSetTevOrder(3, 2, 2, 255);
    GXSetTevAlphaOp(3, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(3, 7, 7, 7, 0);
    GXSetTevDirect(3);
    GXSetTevSwapMode(4, 0, 0);
    GXSetTevKColorSel(4, 12);
    GXSetTevColorIn(4, 15, 14, 0, 15);
    GXSetTevColorOp(4, 0, 0, 2, 1, 0);
    GXSetTevOrder(4, 255, 255, 255);
    GXSetTevAlphaOp(4, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(4, 7, 7, 7, 0);
    GXSetTevDirect(4);
    GXSetZMode(0, 3, 0);
    GXSetBlendMode(1, 4, 5, 3);
    fn_800BFB70(lbl_8087EFB4);
}

}  // namespace atn
