#pragma once
#ifndef NW4HBM_UT_TAGPROCESSORBASE_H
#define NW4HBM_UT_TAGPROCESSORBASE_H

namespace nw4hbm {
namespace ut {
inline float FSelect(float value, float geZero, float ltZero) {
    return value >= 0.0f ? geZero : ltZero;
}


struct Rect {
    float left;   // at 0x0
    float top;    // at 0x4
    float right;  // at 0x8
    float bottom; // at 0xC

    void Normalize() {
        float l = left;
        float t = top;
        float r = right;
        float b = bottom;

        left = FSelect(r - l, l, r);
        right = FSelect(r - l, r, l);
        top = FSelect(b - t, t, b);
        bottom = FSelect(b - t, b, t);
    }
};

class CharWriter {
public:
    float GetScaleH() const;
    float GetScaleV() const;
    float GetCursorX() const;
    void SetCursorX(float x);
    float GetCursorY() const;
    void SetCursorY(float y);
    void SetCursor(float x, float y);
    bool IsWidthFixed() const;
    float GetFixedWidth() const;
    float GetFontWidth() const;
    float GetFontHeight() const;
};

template <typename T> class TextWriterBase : public CharWriter {
public:
    float GetLineHeight() const;
    float CalcLineWidth(const T* pStr, int len);
    int GetTabWidth() const;
    void SetTabWidth(int width);
};

template <typename T> struct PrintContext {
    enum Flags {
        FLAGS_CHARSPACE = (1 << 0),
    };

    TextWriterBase<T>* writer; // at 0x0
    const T* str;              // at 0x4
    float x;                   // at 0x8
    float y;                   // at 0xC
    unsigned int flags;        // at 0x10
};

template <typename T> class TagProcessorBase {
public:
    typedef PrintContext<T> ContextType;

    enum Operation {
        OPERATION_DEFAULT,
        OPERATION_NO_CHAR_SPACE,
        OPERATION_CHAR_SPACE,
        OPERATION_NEXT_LINE,
        OPERATION_END_DRAW
    };

public:
    TagProcessorBase() {}
    virtual ~TagProcessorBase();

    virtual Operation Process(unsigned short ch, ContextType* pCtx);
    virtual Operation CalcRect(Rect* pRect, unsigned short ch, ContextType* pCtx);
};

template <typename T> TagProcessorBase<T>::~TagProcessorBase() {}

template <typename T>
typename TagProcessorBase<T>::Operation TagProcessorBase<T>::Process(unsigned short ch, ContextType* pCtx)
{
    switch (ch) {
    case '\n': {
        TextWriterBase<T>* writer = pCtx->writer;
        float x = pCtx->x;
        writer->SetCursor(x, writer->GetCursorY() + writer->GetLineHeight());
        return OPERATION_NEXT_LINE;
    }

    case '\t': {
        TextWriterBase<T>* writer = pCtx->writer;
        int tabWidth = writer->GetTabWidth();
        if (tabWidth > 0) {
            float tabPos = writer->IsWidthFixed() ? writer->GetFixedWidth() : writer->GetFontWidth();
            int count = static_cast<int>((writer->GetCursorX() - pCtx->x) / (tabWidth * tabPos)) + 1;
            float offset = (tabWidth * tabPos) * count;
            writer->SetCursorX(pCtx->x + offset);
        }
        return OPERATION_NO_CHAR_SPACE;
    }

    default:
        return OPERATION_DEFAULT;
    }
}

template <typename T>
typename TagProcessorBase<T>::Operation TagProcessorBase<T>::CalcRect(Rect* pRect, unsigned short ch, ContextType* pCtx)
{
    switch (ch) {
    case '\n': {
        TextWriterBase<T>* writer = pCtx->writer;
        pRect->right = writer->GetCursorX();
        pRect->top = writer->GetCursorY();
        float x = pCtx->x;
        writer->SetCursor(x, writer->GetCursorY() + writer->GetLineHeight());
        pRect->left = writer->GetCursorX();
        pRect->bottom = writer->GetCursorY() + writer->GetFontHeight();
        pRect->Normalize();
        return OPERATION_NEXT_LINE;
    }

    case '\t': {
        TextWriterBase<T>* writer = pCtx->writer;
        pRect->left = writer->GetCursorX();
        int tabWidth = writer->GetTabWidth();
        if (tabWidth > 0) {
            float tabPos = writer->IsWidthFixed() ? writer->GetFixedWidth() : writer->GetFontWidth();
            int count = static_cast<int>((writer->GetCursorX() - pCtx->x) / (tabWidth * tabPos)) + 1;
            float offset = (tabWidth * tabPos) * count;
            writer->SetCursorX(pCtx->x + offset);
        }
        pRect->right = writer->GetCursorX();
        pRect->top = writer->GetCursorY();
        pRect->bottom = pRect->top + writer->GetFontHeight();
        pRect->Normalize();
        return OPERATION_NO_CHAR_SPACE;
    }

    default:
        return OPERATION_DEFAULT;
    }
}

} // namespace ut
} // namespace nw4hbm

#endif // NW4HBM_UT_TAGPROCESSORBASE_H
