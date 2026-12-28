#pragma once
#ifndef GMK_RANDOMITEM_H
#define GMK_RANDOMITEM_H

#include "GimmickCommon.h"
#include "atn/ColliUtil.h"
#include "atn/EfpFile.h"
#include "atn/MatrixUtil.h"
#include "atn/SimpleVector.h"
#include "atn/static_vector.h"
#include "gmk/ItemSlot.h"
#include "gs/ScenePoint.h"

namespace gmk {

// sizeof 0x268 (allocation in 0x80432CF0). Vtable 0x8078EE40.
class RandomItem : public GimmickCommon {
public:
    // Reached only through a pointer or stored in a list; the real type is unknown.
    struct Unk12C;

    // Box on the ground, a line LOC of the file, sizeof 0x1C. Constructor 0x804345E0. The name is descriptive.
    struct LocBox {
        atn::Vector3 mPosition;  // +0x00, middle of the bottom
        float mRotation;         // +0x0C, radians
        atn::Vector3 mHalfSize;  // +0x10
    };

    // Area in which items appear, a line ITEM of the file, sizeof 0x830. Constructor 0x804345C8, destructor 0x80432E50.
    // The name is descriptive.
    struct ItemArea {
        int mUnk00;                                             // +0x00, number that the lines LOC name
        int mUnk04;                                             // +0x04, type of the RandomItemTable
        atn::SimpleVector<LocBox> mUnk08;                       // +0x08, its boxes
        atn::static_vector<const gs::MovePoint*, 512> mUnk14;  // +0x14, the points of the scene that are in it
        float mUnk818;                                          // +0x818, greatest distance of the item from the player
        int mUnk81C;                                            // +0x81C, frames until the item appears
        int mUnk820;                                            // +0x820, greatest number of frames added by chance
        int mUnk824;                                            // +0x824, frames in which it can be seen
        int mUnk828;                                            // +0x828, frames in which it can be taken
        int mUnk82C;                                            // +0x82C, less frames for each item that was taken
    };

    RandomItem(atn::Task* parent, int id, int no);  // 0x80432D74
    virtual ~RandomItem();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual void Slot26(int state);

    static RandomItem* SetTask(atn::Task* parent, int id, int no);  // 0x80432CF0

    int HasUnseenItem() const;  // 0x80435CBC, name descriptive: is there an item that the player has not seen yet

private:
    void FindPlayerArea();        // 0x8043465C, name descriptive: looks for the area that the player is in
    void UpdateItem();            // 0x804348C4, name descriptive: one frame of the item
    void SetState(int state);     // 0x80435684, name descriptive: sets mUnk11C
    int ChoosePoint();            // 0x80435908, name descriptive: chooses the point of the item, 0 if there is none

    atn::EfpFile mEfp;                  // +0xF4, EFP
    atn::EfpFile mEfpItem;              // +0x100, EFP_ITEM
    atn::EfpFile mEfpGet;               // +0x10C, EFP_GET
    int mUnk118;                        // +0x118, mode of the camera in the last frame
    int mUnk11C;                        // +0x11C, 0: none, 1: waits, 2: not seen yet, 3: can be taken, 4: over
    float mUnk120;                      // +0x120, 10, radius of the item
    int mUnk124;                        // +0x124, number of the first of four texts of the scene
    int mUnk128;                        // +0x128, draws the areas and the item
    atn::SimpleVector<Unk12C> mUnk12C;  // +0x12C
    atn::SimpleVector<ItemArea> mUnk138;  // +0x138
    ItemArea* mUnk144;                  // +0x144, the area that the player is in
    int mUnk148;                        // +0x148, frames left of mUnk81C
    int mUnk14C;                        // +0x14C, frames left of mUnk824
    int mUnk150;                        // +0x150, frames left of mUnk828
    atn::Vector3 mUnk154;               // +0x154, position of the item
    int mUnk160;                        // +0x160, items that were taken one after the other
    int mUnk164;                        // +0x164, 5, the most of them
    int mUnk168;                        // +0x168, is there an item at mUnk154
    ItemSlot mUnk16C;                   // +0x16C
    int mUnk260;                        // +0x260, the item of mUnk16C is still to be given
    unsigned char mUnk264[4];           // +0x264, unknown
};

}  // namespace gmk

#endif  // GMK_RANDOMITEM_H
