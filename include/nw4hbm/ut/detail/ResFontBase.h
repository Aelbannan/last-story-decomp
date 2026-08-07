// Auto-generated scaffold for nw4hbm::ut::detail::ResFontBase
// primary vtable: 0x8079A600  (20 virtuals)
// base:    nw4hbm::ut::Font
#pragma once
#ifndef SCAFFOLD_NW4HBM_UT_DETAIL_RESFONTBASE
#define SCAFFOLD_NW4HBM_UT_DETAIL_RESFONTBASE

#include "nw4hbm/ut/Font.h"

namespace nw4hbm {
    namespace ut {
        class CharWidths;
    }  // namespace ut
}  // namespace nw4hbm
namespace nw4hbm {
    namespace ut {
        class Glyph;
    }  // namespace ut
}  // namespace nw4hbm

namespace nw4hbm {
namespace ut {
namespace detail {
class ResFontBase : public nw4hbm::ut::Font {
public:
    virtual ~ResFontBase();  // slot 0 0x805DA1B0
    virtual void* GetWidth(void) const;  // slot 1 0x805DA200
    virtual void* GetHeight(void) const;  // slot 2 0x805DA210
    virtual void* GetAscent(void) const;  // slot 3 0x805DA220
    virtual void* GetDescent(void) const;  // slot 4 0x805DA230
    virtual void* GetBaselinePos(void) const;  // slot 5 0x805DA250
    virtual void* GetCellHeight(void) const;  // slot 6 0x805DA270
    virtual void* GetCellWidth(void) const;  // slot 7 0x805DA280
    virtual void* GetMaxCharWidth(void) const;  // slot 8 0x805DA290
    virtual void* GetType(void) const;  // slot 9 0x805DA2A0
    virtual void* GetTextureFormat(void) const;  // slot 10 0x805DA2B0
    virtual void* GetLineFeed(void) const;  // slot 11 0x805DA2C0
    virtual void* GetDefaultCharWidths(void) const;  // slot 12 0x805DA2D0
    virtual void SetDefaultCharWidths(const nw4hbm::ut::CharWidths& p0);  // slot 13 0x805DA2F0
    virtual void SetAlternateChar(unsigned short p0);  // slot 14 0x805DA310
    virtual void SetLineFeed(int p0);  // slot 15 0x805DA3B0
    virtual void* GetCharWidth(unsigned short p0) const;  // slot 16 0x805DA3C0
    virtual void* GetCharWidths(unsigned short p0) const;  // slot 17 0x805DA410
    virtual void* GetGlyph(nw4hbm::ut::Glyph* p0, unsigned short p1) const;  // slot 18 0x805DA510
    virtual void* GetEncoding(void) const;  // slot 19 0x805DA5C0
};
}  // namespace detail
}  // namespace ut
}  // namespace nw4hbm

#endif  // SCAFFOLD_NW4HBM_UT_DETAIL_RESFONTBASE
