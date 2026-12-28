#pragma once
#ifndef GMK_WINDYITEM_H
#define GMK_WINDYITEM_H

#include "GimmickCommon.h"
#include "atn/MathConstant.h"
#include "atn/NaturalCubicCurve.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/ColliBox.h"
#include "atn/Matrix3x4.h"
#include "atn/static_vector.h"
#include "gmk/ItemSlot.h"

namespace gmk {

// sizeof 0xF28 (allocation in 0x80436E34). Vtable 0x8078EF70.
class WindyItem : public GimmickCommon {
public:
    // Box that the wind blows through, a line LOC of the file, sizeof 0x64. The names are descriptive.
    struct WindBox {
        WindBox()
            : mPosition(0.0f, 0.0f, 0.0f),
              mRotation(0.0f),
              mDirection(0.0f, 0.0f, 0.0f),
              mWidth(0.0f),
              mHeight(0.0f),
              mDepth(0.0f) {}

        void Update();  // direction and mBound from the values of the file

        atn::Vector3 mPosition;     // +0x00, middle of the front side, at the bottom
        float mRotation;            // +0x0C, radians
        atn::Vector3 mDirection;    // +0x10
        float mWidth;               // +0x1C
        float mHeight;              // +0x20
        float mDepth;               // +0x24
        atn::ColliBoxBound mBound;  // +0x28
    };

    // Item that flies in the wind, sizeof 0x188. Constructor 0x80437054, destructor 0x8043711C (both weak).
    // The name is descriptive.
    struct FlyingItem {
        FlyingItem() : mUnk00(0), mUnk04(lbl_807C7060), mUnk84(0.0f), mUnk88(0.0f), mUnk8C(0), mUnk184(0) {}

        int mUnk00;                    // +0x00, 0: free, 1: waits, 2: flies, 3: shows the item, 4: ends
        atn::Matrix3x4 mUnk04;         // +0x04
        atn::NaturalCubicCurve mPath;  // +0x34
        float mUnk84;                  // +0x84, part of the way, 0 to 1
        float mUnk88;                  // +0x88, its change in one frame
        int mUnk8C;                    // +0x8C, frames to wait
        ItemSlot mUnk90;               // +0x90
        WindBox* mUnk184;              // +0x184
    };

    WindyItem(atn::Task* parent, int id, int no);  // 0x80436EB8
    virtual ~WindyItem();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual void Slot26(int state);

    static WindyItem* SetTask(atn::Task* parent, int id, int no);  // 0x80436E34
    int GetVisibleItemNum() const;  // 0x8043A530, name descriptive: number of items that the player can see

private:
    void ResetTimer();             // inlined; time until the next wind
    void ClearUnit(FlyingItem& unit);  // inlined
    // Both are inlined in LoopExecute, the names are descriptive.
    void ClearUnits();
    void UpdateUnits();
    void StartGust();  // 0x804392C0, name descriptive: starts one gust and its items
    void StartUnit(FlyingItem* unit);    // 0x80439574, name descriptive: starts one item
    void UpdateUnit(FlyingItem* unit);   // 0x8043A08C, name descriptive: one frame of an item

    atn::static_vector<WindBox, 4> mLoc;    // +0xF4
    FlyingItem mUnk288[8];     // +0x288
    int mUnkEC8;               // +0xEC8, items in use
    int mUnkECC;               // +0xECC, 5
    int mUnkED0;               // +0xED0, 2, state of the catch: 0: motion before the hand closes, 1: after it, 2: none
    int mUnkED4;               // +0xED4, -1, item that is caught
    int mUnkED8;               // +0xED8, frames until the next gust
    int mUnkEDC;               // +0xEDC, 300
    int mUnkEE0;               // +0xEE0, 90
    int mUnkEE4;               // +0xEE4, items caught in this wind
    int mUnkEE8;               // +0xEE8, 5
    int mUnkEEC;               // +0xEEC, frames that the wind still blows
    int mUnkEF0;               // +0xEF0, 1500
    float mUnkEF4;             // +0xEF4, 10, radius of an item
    WindBox* mUnkEF8;          // +0xEF8, the box that the player is in
    int mUnkEFC;               // +0xEFC, frames until the wind blows
    int mUnkF00;               // +0xF00, 300
    int mUnkF04;               // +0xF04, 10
    int mUnkF08;               // +0xF08, draws the boxes and the ways
    atn::EfpFile mEfp;         // +0xF0C
    atn::EffFile mEff;         // +0xF18
    unsigned char mUnkF24[4];  // +0xF24, unknown
};

}  // namespace gmk

#endif  // GMK_WINDYITEM_H
