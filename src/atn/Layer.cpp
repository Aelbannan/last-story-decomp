#include "atn/Layer2D.h"
#include "atn/Layer2DBlur.h"
#include "atn/Layer3D.h"
#include "atn/Layer2D3D.h"
#include "atn/LayerPrerender.h"
#include "atn/LayerZPrePass.h"

struct LayerGlobal {
    unsigned char mPad00[0x954];
    int mField954;
};

extern "C" {
extern LayerGlobal* lbl_8087EFB4;
extern unsigned char lbl_8087EFB0;
}

namespace atn {

Layer2D::~Layer2D() {}
Layer2DBlur::~Layer2DBlur() {}
Layer3D::~Layer3D() {}
Layer2D3D::~Layer2D3D() {}
LayerPrerender::~LayerPrerender() {}
LayerZPrePass::~LayerZPrePass() {}

void Layer2D::vfunc2() {}
void Layer2D::vfunc4() {}
void Layer2D::vfunc6() {}

void Layer3D::vfunc2() {}
void Layer3D::vfunc6() {
    lbl_8087EFB4->mField954 = 0;
}

void LayerPrerender::vfunc2() {}
void LayerPrerender::vfunc5() {}
void LayerPrerender::vfunc6() {}

void LayerZPrePass::vfunc6() {
    lbl_8087EFB0 = 0;
    lbl_8087EFB4->mField954 = 0;
}

}  // namespace atn
