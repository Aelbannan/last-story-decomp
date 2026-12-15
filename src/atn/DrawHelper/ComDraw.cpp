#include "atn/DrawHelper/ComDrawColliObject.h"
#include "atn/DrawHelper/ComDrawColliTree.h"
#include "atn/DrawHelper/ComDrawD3TextureMask.h"
#include "atn/DrawHelper/ComDrawFont.h"
#include "atn/DrawHelper/ComDrawFontSideFade.h"
#include "atn/DrawHelper/ComDrawLine.h"
#include "atn/DrawHelper/ComDrawTexture.h"
#include "atn/DrawHelper/ComDrawTextureAdd.h"
#include "atn/DrawHelper/ComDrawTextureMask.h"
#include "atn/DrawHelper/ComDrawTextureMaskMono.h"
#include "atn/DrawHelper/ComDrawTextureMono.h"
#include "atn/DrawHelper/ComDrawWindow.h"

namespace atn {
namespace DrawHelper {
struct DrawHelperGlobal;
}  // namespace DrawHelper
}  // namespace atn

struct GXColor {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
};

extern "C" {
extern atn::DrawHelper::DrawHelperGlobal* lbl_8087EEE0;
void GXSetNumChans(unsigned int num);
void GXSetNumTexGens(unsigned int num);
void GXSetNumTevStages(unsigned int num);
void GXSetTevOrder(unsigned int stage, unsigned int texCoordGen, unsigned int texMap, unsigned int colorChan);
void GXSetTevOp(unsigned int stage, unsigned int mode);
void GXSetChanAmbColor(unsigned int chan, GXColor color);
void GXSetChanMatColor(unsigned int chan, GXColor color);
void GXSetChanCtrl(unsigned int chan, unsigned int enable, unsigned int ambSrc, unsigned int matSrc,
                   unsigned int lightMask, unsigned int diffFn, unsigned int attenFn);
void GXLoadPosMtxImm(const float* mtx, unsigned int id);
void GXSetCurrentMtx(unsigned int id);
void GXClearVtxDesc();
void fn_80076760(atn::DrawHelper::DrawHelperGlobal* pGlobal, int arg4, int arg5);
void GXSetVtxDesc(unsigned int arg3, unsigned int arg4);
void GXSetVtxAttrFmt(unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, unsigned int arg7);
void fn_800584B4(int arg3, int arg4, int arg5, int arg6);
void fn_80059240(int arg3, int arg4, int arg5, int arg6);
}  // extern "C"

namespace atn {
namespace DrawHelper {

ComDrawTexture::~ComDrawTexture() {}
ComDrawTextureMask::~ComDrawTextureMask() {}
ComDrawFont::~ComDrawFont() {}
ComDrawTextureAdd::~ComDrawTextureAdd() {}
ComDrawTextureMono::~ComDrawTextureMono() {}
ComDrawTextureMaskMono::~ComDrawTextureMaskMono() {}
ComDrawFontSideFade::~ComDrawFontSideFade() {}
ComDrawD3TextureMask::~ComDrawD3TextureMask() {}
ComDrawWindow::~ComDrawWindow() {}
ComDrawLine::~ComDrawLine() {}
ComDrawColliObject::~ComDrawColliObject() {}
ComDrawColliTree::~ComDrawColliTree() {}

void ComDrawColliObject::Render(RenderParam* pParam) {
    fn_80076760(lbl_8087EEE0, 6, 2);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    {
        GXColor ambColor;
        ambColor.r = 0;
        ambColor.g = 0;
        ambColor.b = 0;
        ambColor.a = 0;
        GXSetChanAmbColor(0, ambColor);
    }
    {
        GXColor matColor;
        matColor.r = 0;
        matColor.g = 0xFF;
        matColor.b = 0;
        matColor.a = 0xFF;
        GXSetChanMatColor(0, matColor);
    }
    GXSetChanCtrl(0, 0, 0, 0, 0, 0, 2);
    GXLoadPosMtxImm(pParam->mPosMtx, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    fn_800584B4(mField14, mField0C, mField10, -1);
}

void ComDrawColliTree::Render(RenderParam* pParam) {
    fn_80076760(lbl_8087EEE0, 6, 2);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    {
        GXColor ambColor;
        ambColor.r = 0;
        ambColor.g = 0;
        ambColor.b = 0;
        ambColor.a = 0;
        GXSetChanAmbColor(0, ambColor);
    }
    {
        GXColor matColor;
        matColor.r = 0;
        matColor.g = 0xFF;
        matColor.b = 0;
        matColor.a = 0xFF;
        GXSetChanMatColor(0, matColor);
    }
    GXSetChanCtrl(0, 0, 0, 1, 0, 0, 2);
    GXLoadPosMtxImm(pParam->mPosMtx, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    fn_80059240(mField14, mField0C, mField10, -1);
}

}  // namespace DrawHelper
}  // namespace atn
