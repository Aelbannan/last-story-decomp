#include "nw4hbm/ut/detail/ResFontBase.h"

namespace nw4hbm {
namespace ut {
namespace detail {

ResFontBase::~ResFontBase() {}

void ResFontBase::SetResourceBuffer(unsigned char* pBuffer, FontInformation* pInfo)
{
    mResource = pBuffer;
    mFontInfo = pInfo;
}

int ResFontBase::GetWidth() const
{
    return mFontInfo->width;
}

int ResFontBase::GetHeight() const
{
    return mFontInfo->height;
}

int ResFontBase::GetAscent() const
{
    return mFontInfo->ascent;
}

int ResFontBase::GetDescent() const
{
    return mFontInfo->height - mFontInfo->ascent;
}

int ResFontBase::GetBaselinePos() const
{
    return mFontInfo->pGlyph->baselinePos;
}

int ResFontBase::GetCellHeight() const
{
    return mFontInfo->pGlyph->cellHeight;
}

int ResFontBase::GetCellWidth() const
{
    return mFontInfo->pGlyph->cellWidth;
}

int ResFontBase::GetMaxCharWidth() const
{
    return mFontInfo->pGlyph->maxCharWidth;
}

Font::Type ResFontBase::GetType() const
{
    return TYPE_RESOURCE;
}

unsigned int ResFontBase::GetTextureFormat() const
{
    return mFontInfo->pGlyph->sheetFormat;
}

int ResFontBase::GetLineFeed() const
{
    return mFontInfo->linefeed;
}

CharWidths ResFontBase::GetDefaultCharWidths() const
{
    return mFontInfo->defaultWidth;
}

void ResFontBase::SetDefaultCharWidths(const CharWidths& rWidths)
{
    mFontInfo->defaultWidth = rWidths;
}

bool ResFontBase::SetAlternateChar(unsigned short ch)
{
    unsigned short index = FindGlyphIndex(ch);
    if (index != GLYPH_INDEX_NOT_FOUND) {
        mFontInfo->alterCharIndex = index;
        return true;
    }
    return false;
}

void ResFontBase::SetLineFeed(int lf)
{
    mFontInfo->linefeed = static_cast<signed char>(lf);
}

int ResFontBase::GetCharWidth(unsigned short ch) const
{
    return GetCharWidths(ch).charWidth;
}

CharWidths ResFontBase::GetCharWidths(unsigned short ch) const
{
    unsigned short index = FindGlyphIndex(ch);
    index = (index == GLYPH_INDEX_NOT_FOUND) ? mFontInfo->alterCharIndex : index;
    return GetCharWidthsFromIndex(index);
}

void ResFontBase::GetGlyph(Glyph* pGlyph, unsigned short ch) const
{
    unsigned short index = FindGlyphIndex(ch);
    index = (index == GLYPH_INDEX_NOT_FOUND) ? mFontInfo->alterCharIndex : index;
    GetGlyphFromIndex(pGlyph, index);
}

FontEncoding ResFontBase::GetEncoding() const
{
    return static_cast<FontEncoding>(mFontInfo->encoding);
}

unsigned short ResFontBase::FindGlyphIndex(const FontCodeMap* pMap, unsigned short ch) const
{
    unsigned short index = GLYPH_INDEX_NOT_FOUND;
    switch (pMap->mappingMethod) {
    case FONT_MAPMETHOD_DIRECT:
        return static_cast<unsigned short>(pMap->mapInfo[0] + (ch - pMap->ccodeBegin));

    case FONT_MAPMETHOD_TABLE:
        return pMap->mapInfo[ch - pMap->ccodeBegin];

    case FONT_MAPMETHOD_SCAN: {
        const FontCodeMapEntry* pFirst = (const FontCodeMapEntry*)&pMap->mapInfo[1];
        const FontCodeMapEntry* pLast = pFirst + (pMap->mapInfo[0] - 1);
        while (pFirst <= pLast) {
            const FontCodeMapEntry* pMid = pFirst + (pLast - pFirst) / 2;
            if (ch < pMid->ccode) {
                pLast = pMid - 1;
            } else if (ch > pMid->ccode) {
                pFirst = pMid + 1;
            } else {
                return pMid->index;
            }
        }
        break;
    }

    default:
        break;
    }
    return index;
}

void ResFontBase::GetGlyphFromIndex(Glyph* pGlyph, unsigned short index) const
{
    FontInformation* pInfo = mFontInfo;
    const FontTextureGlyph* pTextureGlyph = pInfo->pGlyph;
    unsigned short sheetNum = pTextureGlyph->sheetNum;
    unsigned short sheetLine = pTextureGlyph->sheetLine;
    unsigned char cellWidth = pTextureGlyph->cellWidth;
    unsigned char cellHeight = pTextureGlyph->cellHeight;
    unsigned int glyphsPerSheet = sheetNum * sheetLine;
    unsigned int sheet = index / glyphsPerSheet;
    unsigned int glyphInSheet = index - sheet * glyphsPerSheet;
    unsigned int row = glyphInSheet / sheetNum;
    unsigned int col = glyphInSheet - row * sheetNum;

    pGlyph->pTexture = pTextureGlyph->sheetImage + sheet * pTextureGlyph->sheetSize;

    const CharWidths* pWidths;
    const FontWidth* pWidth;
    for (pWidth = pInfo->pWidth; pWidth != 0; pWidth = pWidth->pNext) {
        if (pWidth->indexBegin <= index && index <= pWidth->indexEnd) {
            pWidths = &pWidth->widthTable[index - pWidth->indexBegin];
            break;
        }
    }
    if (pWidth == 0) {
        pWidths = &pInfo->defaultWidth;
    }

    pGlyph->widths.left = pWidths->left;
    pGlyph->widths.glyphWidth = pWidths->glyphWidth;
    pGlyph->widths.charWidth = pWidths->charWidth;
    pGlyph->height = pTextureGlyph->cellHeight;
    pGlyph->texFormat = pTextureGlyph->sheetFormat;
    pGlyph->texWidth = pTextureGlyph->sheetWidth;
    pGlyph->texHeight = pTextureGlyph->sheetHeight;
    pGlyph->cellX = static_cast<unsigned short>(col * (cellWidth + 1) + 1);
    pGlyph->cellY = static_cast<unsigned short>(row * (cellHeight + 1) + 1);
}

} // namespace detail
} // namespace ut
} // namespace nw4hbm
