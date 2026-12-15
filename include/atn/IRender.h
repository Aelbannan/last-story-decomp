#pragma once
#ifndef ATN_IRENDER_H
#define ATN_IRENDER_H

namespace atn {

// Parameter block passed to IRender::Render / VFunc04 by the layer code.
// Field offsets verified from ModelInstance::Render (0x8009EC2C) and the
// DrawHelper::ComDraw* renders (0x80067EB8 etc.).
struct RenderParam {
    unsigned char pad0[0x15C];
    float mPosMtx[12];               // +0x15C: position matrix (GXLoadPosMtxImm)
    unsigned char pad1[0x16C];
    int mKind;                       // +0x2F8: layer kind (0/4/6/8 switch)
};

class IRender {
public:
    virtual ~IRender() {}
    virtual int VFunc01() { return 2; }
    virtual void Render(RenderParam* pParam);
    virtual int VFunc03() { return 1; }
    virtual void VFunc04(RenderParam* pParam) {}
    virtual void VFunc05() {}
};

}  // namespace atn

#endif  // ATN_IRENDER_H
