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

#include <revolution/GX.h>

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
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetChanAmbColor(GX_COLOR0, MakeGXColor(0, 0, 0, 0));
    GXSetChanMatColor(GX_COLOR0, MakeGXColor(0, 0xFF, 0, 0xFF));
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXLoadPosMtxImm(pParam->mCamera.mViewMtx.m, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    fn_800584B4(mField14, mField0C, mField10, -1);
}

void DrawHelper::ComDrawColliTree::Render(RenderManager* pParam) {
    GraphicsDevice::instance_->SetRenderState(STATE_TYPE_6, 2);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetChanAmbColor(GX_COLOR0, MakeGXColor(0, 0, 0, 0));
    GXSetChanMatColor(GX_COLOR0, MakeGXColor(0, 0xFF, 0, 0xFF));
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXLoadPosMtxImm(pParam->mCamera.mViewMtx.m, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    fn_80059240(mField14, mField0C, mField10, -1);
}

}  // namespace atn
