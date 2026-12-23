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
#include "atn/GraphicsDevice.h"

struct GXColor {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
};

static inline GXColor MakeGXColor(unsigned char r, unsigned char g, unsigned char b,
                                  unsigned char a) {
    GXColor color;
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
    return color;
}

extern "C" {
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
void GXSetVtxDesc(unsigned int arg3, unsigned int arg4);
void GXSetVtxAttrFmt(unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, unsigned int arg7);
void fn_800584B4(int arg3, int arg4, int arg5, int arg6);
void fn_80059240(int arg3, int arg4, int arg5, int arg6);
}  // extern "C"

namespace atn {

DrawHelper::ComDrawTexture::~ComDrawTexture() {}
DrawHelper::ComDrawTextureMask::~ComDrawTextureMask() {}
DrawHelper::ComDrawFont::~ComDrawFont() {}
DrawHelper::ComDrawTextureAdd::~ComDrawTextureAdd() {}
DrawHelper::ComDrawTextureMono::~ComDrawTextureMono() {}
DrawHelper::ComDrawTextureMaskMono::~ComDrawTextureMaskMono() {}
DrawHelper::ComDrawFontSideFade::~ComDrawFontSideFade() {}
DrawHelper::ComDrawD3TextureMask::~ComDrawD3TextureMask() {}
DrawHelper::ComDrawWindow::~ComDrawWindow() {}
DrawHelper::ComDrawLine::~ComDrawLine() {}
DrawHelper::ComDrawColliObject::~ComDrawColliObject() {}
DrawHelper::ComDrawColliTree::~ComDrawColliTree() {}

void DrawHelper::ComDrawColliObject::Render(RenderManager* pParam) {
    GraphicsDevice::instance_->SetRenderState(STATE_TYPE_6, 2);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    GXSetChanAmbColor(0, MakeGXColor(0, 0, 0, 0));
    GXSetChanMatColor(0, MakeGXColor(0, 0xFF, 0, 0xFF));
    GXSetChanCtrl(0, 0, 0, 0, 0, 0, 2);
    GXLoadPosMtxImm(pParam->mCamera.mViewMtx.m[0], 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    fn_800584B4(mField14, mField0C, mField10, -1);
}

void DrawHelper::ComDrawColliTree::Render(RenderManager* pParam) {
    GraphicsDevice::instance_->SetRenderState(STATE_TYPE_6, 2);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    GXSetChanAmbColor(0, MakeGXColor(0, 0, 0, 0));
    GXSetChanMatColor(0, MakeGXColor(0, 0xFF, 0, 0xFF));
    GXSetChanCtrl(0, 0, 0, 1, 0, 0, 2);
    GXLoadPosMtxImm(pParam->mCamera.mViewMtx.m[0], 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    fn_80059240(mField14, mField0C, mField10, -1);
}

}  // namespace atn
