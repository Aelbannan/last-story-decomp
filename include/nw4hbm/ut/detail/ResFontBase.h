#pragma once
#ifndef NW4HBM_UT_DETAIL_RESFONTBASE_H
#define NW4HBM_UT_DETAIL_RESFONTBASE_H

#include "nw4hbm/ut/Font.h"

namespace nw4hbm {
namespace ut {

enum FontMapMethod {
    FONT_MAPMETHOD_DIRECT,
    FONT_MAPMETHOD_TABLE,
    FONT_MAPMETHOD_SCAN
};

struct FontTextureGlyph {
    unsigned char cellWidth;    // at 0x0
    unsigned char cellHeight;   // at 0x1
    signed char baselinePos;    // at 0x2
    unsigned char maxCharWidth; // at 0x3
    unsigned int sheetSize;     // at 0x4
    unsigned short sheetNum;    // at 0x8
    unsigned short sheetFormat; // at 0xA
    unsigned short sheetRow;    // at 0xC
    unsigned short sheetLine;   // at 0xE
    unsigned short sheetWidth;  // at 0x10
    unsigned short sheetHeight; // at 0x12
    unsigned char* sheetImage;  // at 0x14
};

struct FontWidth {
    unsigned short indexBegin;     // at 0x0
    unsigned short indexEnd;       // at 0x2
    FontWidth* pNext;              // at 0x4
    CharWidths widthTable[1];      // at 0x8
};

struct FontCodeMap {
    unsigned short ccodeBegin;    // at 0x0
    unsigned short ccodeEnd;      // at 0x2
    unsigned short mappingMethod; // at 0x4
    unsigned short reserved;      // at 0x6
    FontCodeMap* pNext;           // at 0x8
    unsigned short mapInfo[1];    // at 0xC
};

struct FontCodeMapEntry {
    unsigned short ccode; // at 0x0
    unsigned short index; // at 0x2
};

struct FontInformation {
    unsigned char fontType;              // at 0x0
    signed char linefeed;                // at 0x1
    unsigned short alterCharIndex;       // at 0x2
    CharWidths defaultWidth;             // at 0x4
    unsigned char encoding;              // at 0x7
    FontTextureGlyph* pGlyph;            // at 0x8
    FontWidth* pWidth;                   // at 0xC
    FontCodeMap* pMap;                   // at 0x10
    unsigned char height;                // at 0x14
    unsigned char width;                 // at 0x15
    unsigned char ascent;                // at 0x16
};

namespace detail {

class ResFontBase : public Font {
public:
    static const unsigned short GLYPH_INDEX_NOT_FOUND = 0xFFFF;

public:
    virtual ~ResFontBase();

    virtual int GetWidth() const;
    virtual int GetHeight() const;
    virtual int GetAscent() const;
    virtual int GetDescent() const;
    virtual int GetBaselinePos() const;
    virtual int GetCellHeight() const;
    virtual int GetCellWidth() const;
    virtual int GetMaxCharWidth() const;
    virtual Type GetType() const;
    virtual unsigned int GetTextureFormat() const;
    virtual int GetLineFeed() const;
    virtual CharWidths GetDefaultCharWidths() const;
    virtual void SetDefaultCharWidths(const CharWidths& rWidths);
    virtual bool SetAlternateChar(unsigned short ch);
    virtual void SetLineFeed(int lf);
    virtual int GetCharWidth(unsigned short ch) const;
    virtual CharWidths GetCharWidths(unsigned short ch) const;
    virtual void GetGlyph(Glyph* pGlyph, unsigned short ch) const;
    virtual FontEncoding GetEncoding() const;

protected:
    void SetResourceBuffer(unsigned char* pBuffer, FontInformation* pInfo);

private:
    unsigned short FindGlyphIndex(const FontCodeMap* pMap, unsigned short ch) const;

    unsigned short FindGlyphIndex(unsigned short ch) const {
        const FontCodeMap* pMap;
        for (pMap = mFontInfo->pMap; pMap != 0; pMap = pMap->pNext) {
            if (pMap->ccodeBegin <= ch && ch <= pMap->ccodeEnd) {
                return FindGlyphIndex(pMap, ch);
            }
        }
        return GLYPH_INDEX_NOT_FOUND;
    }

    const CharWidths& GetCharWidthsFromIndex(unsigned short index) const {
        const FontWidth* pWidth;
        for (pWidth = mFontInfo->pWidth; pWidth != 0; pWidth = pWidth->pNext) {
            if (pWidth->indexBegin <= index && index <= pWidth->indexEnd) {
                return pWidth->widthTable[index - pWidth->indexBegin];
            }
        }
        return mFontInfo->defaultWidth;
    }

    void GetGlyphFromIndex(Glyph* pGlyph, unsigned short index) const;

private:
    unsigned int mPadding8;        // at 0x8
    unsigned int mPaddingC;        // at 0xC
    unsigned char* mResource;      // at 0x10
    FontInformation* mFontInfo;    // at 0x14
    mutable unsigned short mLastCharCode;   // at 0x18
    mutable unsigned short mLastGlyphIndex; // at 0x1A
};

} // namespace detail
} // namespace ut
} // namespace nw4hbm

#endif // NW4HBM_UT_DETAIL_RESFONTBASE_H
