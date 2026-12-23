#pragma once
#ifndef MAPTASK_H
#define MAPTASK_H

#include "atn/AABB.h"
#include "atn/LH_Binary.h"
#include "atn/LH_Xsca.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Task.h"
#include "atn/Vector4.h"
#include "atn/static_vector.h"

class MapConfigData;
class MapPartsArea;
class MapPartsBase;

// One loaded map. sizeof 0x120 (allocations in 0x8049D68C and 0x8049D704), primary vtable 0x80790740.
// 0x8049D704 creates a TownTask instead for maps of type 1.
class MapTask : public atn::Task {
public:
    // Allocate and construct; return 0 without a parent. The second one builds the file name from the ids.
    static MapTask* SetTask(atn::Task* parent, const char* fileName);         // 0x8049D68C
    static atn::Task* SetTask(atn::Task* parent, int type, int id, int subId);  // 0x8049D704

    MapTask(atn::Task* parent, const char* fileName);         // 0x8049D7E4
    MapTask(atn::Task* parent, int type, int id, int subId);  // 0x8049D974
    virtual ~MapTask();                                       // slot 0, 0x8049DDD8
    virtual bool Query();                                     // slot 1, 0x8049DEE4
    virtual void LoopExecute();                               // slot 2, 0x8049EBAC
    virtual void Draw();                                      // slot 3, 0x8049ED6C

    int GetMapType() const { return mType; }
    int GetMapId() const { return mId; }
    int GetMapSubId() const { return mSubId; }

    // Area that is in use: during a change the current one, else the one of the debug menu. Descriptive name.
    MapPartsArea* GetCurrentArea() const {
        if (mCurrentArea != 0 && mAreaIndex != mUnk10C) {
            return mCurrentArea;
        }
        if (IsAreaIndex(mAreaIndex)) {
            return mAreas[mAreaIndex];
        }
        return 0;
    }
    bool IsAreaIndex(int index) const { return 0 <= index && index < (int)mAreas.size(); }

    // Writes the name without the sub id: "wd%03d", "tw%02d", "dg%03d" or "mp%03d". Returns 0 for an
    // unknown type. The name of the function is descriptive.
    static int GetMapGroupName(char* name, int type, int id);  // 0x8049D5DC

    void fn_804A04AC(int level, int a, int b, int c);

    // Weak functions in the game, names unknown.
    int GetUnk0E0() const { return mUnk0E0; }  // 0x80339F7C
    void SetUnk0E8(int a) { mUnk0E8 = a; }     // 0x80339F84

    int mType;                                       // +0x048: 0 wd, 1 tw, 2 dg, 3 and 4 mp
    int mId;                                         // +0x04C
    int mSubId;                                      // +0x050
    MapConfigData* mConfig;                          // +0x054: result of 0x8021771C, 0 if there is none
    atn::LH_Binary mMapFile;                         // +0x058: /database/map/%s.map or .twn
    atn::LH_Binary mCameraFile;                      // +0x060: /database/camera/%s.csv
    atn::LH_Xsca mAmbientCamera;                     // +0x068: /camera/ambient/%s.xsca
    MapPartsBase* mParts;                            // +0x070: head of the list linked by MapPartsBase::mField4C
    int mUnk74;                                      // +0x074: 1 once the map file is parsed
    atn::Vector4 mClearColor;                        // +0x078: option CLEAR_COLOR
    atn::AABB mBox;                                  // +0x088: union of the boxes of the parts
    atn::static_vector<MapPartsArea*, 8> mAreas;     // +0x0A0
    MapPartsArea* mCurrentArea;                      // +0x0C4
    atn::MindowsScopePtr mMindows;                   // +0x0C8
    atn::MindowsFolder* mFolder;                     // +0x0CC: result of mMindows.CreateFolder
    unsigned char mUnk0D0[0x10];                     // +0x0D0: atn::AABBTree (constructor 0x800458D4)
    int mUnk0E0;                                     // +0x0E0: second argument of 0x804A04AC
    int mUnk0E4;                                     // +0x0E4: third argument of 0x804A04AC
    int mUnk0E8;                                     // +0x0E8
    int mUnk0EC;                                     // +0x0EC: set if Slot10 of a part returns non-zero
    float mUnk0F0;                                   // +0x0F0: copied from RenderConfig +0xF0
    int mUnk0F4;                                     // +0x0F4: if set, the file does not change the render settings
    int mUnk0F8;                                     // +0x0F8
    int mUnk0FC;                                     // +0x0FC: counted reference, released by 0x80470528
    int mUnk100;                                     // +0x100
    int mBrightness;                                 // +0x104: debug menu "Brightness", 1 for the ids 48 and 54
    int mAreaIndex;                                  // +0x108: debug menu "AreaChange/Index"
    int mUnk10C;                                     // +0x10C: compared with mAreaIndex
    float mAreaBlend;                                // +0x110: debug menu "AreaChange/Blend"
    float mAreaBlendSpeed;                           // +0x114: debug menu "AreaChange/BlendSpeed", 0.01
    int mEnabled;                                    // +0x118: debug menu "Enable", 1
};

#endif  // MAPTASK_H
