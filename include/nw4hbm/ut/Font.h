#pragma once
#ifndef NW4HBM_UT_FONT_H
#define NW4HBM_UT_FONT_H

namespace nw4hbm {
namespace ut {

enum FontEncoding {
    FONT_ENCODING_UTF8,
    FONT_ENCODING_UTF16,
    FONT_ENCODING_SJIS,
    FONT_ENCODING_CP1252,
    FONT_ENCODING_MAX
};

struct CharWidths {
    signed char left;        // at 0x0
    unsigned char glyphWidth; // at 0x1
    signed char charWidth;   // at 0x2
};

struct Glyph {
    unsigned char* pTexture;   // at 0x0
    CharWidths widths;         // at 0x4
    unsigned char height;      // at 0x7
    unsigned int texFormat;    // at 0x8
    unsigned short texWidth;   // at 0xC
    unsigned short texHeight;  // at 0xE
    unsigned short cellX;      // at 0x10
    unsigned short cellY;      // at 0x12
};

class Font {
public:
    enum Type { TYPE_NULL, TYPE_ROM, TYPE_RESOURCE, TYPE_PAIR };

public:
    virtual ~Font() {}

    virtual int GetWidth() const = 0;
    virtual int GetHeight() const = 0;
    virtual int GetAscent() const = 0;
    virtual int GetDescent() const = 0;
    virtual int GetBaselinePos() const = 0;
    virtual int GetCellHeight() const = 0;
    virtual int GetCellWidth() const = 0;
    virtual int GetMaxCharWidth() const = 0;
    virtual Type GetType() const = 0;
    virtual unsigned int GetTextureFormat() const = 0;
    virtual int GetLineFeed() const = 0;
    virtual CharWidths GetDefaultCharWidths() const = 0;
    virtual void SetDefaultCharWidths(const CharWidths& rWidths) = 0;
    virtual bool SetAlternateChar(unsigned short ch) = 0;
    virtual void SetLineFeed(int lf) = 0;
    virtual int GetCharWidth(unsigned short ch) const = 0;
    virtual CharWidths GetCharWidths(unsigned short ch) const = 0;
    virtual void GetGlyph(Glyph* pGlyph, unsigned short ch) const = 0;
    virtual FontEncoding GetEncoding() const = 0;

private:
    unsigned int mReadFunc; // at 0x4
};

} // namespace ut
} // namespace nw4hbm

#endif // NW4HBM_UT_FONT_H
