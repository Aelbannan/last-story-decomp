#pragma once
#ifndef ATN_ITEXTURECOMPOSITOR_H
#define ATN_ITEXTURECOMPOSITOR_H

#include "atn/CompositedTextureHandle.h"

namespace atn {

class Color;

// Interface of the texture compositors. It has RTTI but no vtable of its own in the game; the slots are those of
// CompositeIntensityTintMulti, their names are descriptive where no name is known.
class ITextureCompositor {
public:
    ITextureCompositor() : mUnk008(0) {}
    virtual ~ITextureCompositor() {}
    virtual int IsLoading() = 0;           // slot 1
    virtual int IsComposited() = 0;        // slot 2
    virtual void Composite() = 0;          // slot 3
    virtual Color* GetColor(int index) = 0;  // slot 4

    // Inlined in 0x80095750 and 0x8008B140; the names are descriptive.
    const CompositedTextureHandle& GetHandle() const { return mResult; }
    int GetUnk008() const { return mUnk008; }

protected:
    CompositedTextureHandle mResult;  // +0x04
    int mUnk008;                      // +0x08: set by Composite
};

}  // namespace atn

#endif  // ATN_ITEXTURECOMPOSITOR_H
