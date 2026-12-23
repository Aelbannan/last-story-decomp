#pragma once
#ifndef MAPPARTSGIMMICKLOC_H
#define MAPPARTSGIMMICKLOC_H

#include "MapPartsBase.h"
#include "atn/Csv.h"
#include "atn/EffFile.h"
#include "atn/Texture.h"
#include "atn/LH_Binary.h"
#include "atn/SimpleArray.h"
#include "atn/Vector3.h"
#include "atn/static_string.h"

class MapPartsArea;

// Placement of the gimmicks and swinging objects of a map (part type 5).
// sizeof 0x138 (allocation in 0x80496EE8), primary vtable 0x80790560.
class MapPartsGimmickLoc : public MapPartsBase {
public:
    // Background effect, sizeof 0xA0, constructor 0x804997E4, destructor 0x8049707C.
    // The name is in the RSO; that it names this type is inferred from the log text "BeInfoList".
    class BeInfo {
    public:
        atn::EffFile mFile;           // +0x00
        unsigned char mUnk0C[0x84];   // +0x0C
        int mInterval;                // +0x90: upper limit of the random start value in mUnk98 (0x80499B9C)
        int mUnk94;                   // +0x94
        int mUnk98;                   // +0x98
        int mUnk9C;                   // +0x9C
    };

    // Swinging object: a ModelInstance with a load handle at +0x88, an array at +0x98 and an EfpFile at
    // +0x128 (destructor inlined in 0x804970D4).
    class SwingObject;

    static MapPartsGimmickLoc* SetTask(atn::Task* parent, int type, atn::CsvTab& csv);  // 0x80496EE8

    MapPartsGimmickLoc(atn::Task* parent, int type, atn::CsvTab& csv);  // 0x80496F6C
    virtual ~MapPartsGimmickLoc();                                      // slot 0, 0x804970D4
    virtual bool Query();                                               // slot 1, 0x80497374
    virtual void LoopExecute();                                         // slot 2, 0x80497874
    virtual void Draw();                                                // slot 3, 0x80498574
    virtual bool Slot6(const atn::Vector3& pos);                        // slot 6, 0x80499FE4
    virtual void Slot8(atn::CsvTab& csv);                               // slot 8, 0x80497248
    virtual void Slot9(unsigned int nameCrc, int visible);              // slot 9, 0x80499E14

    void fn_8049982C();                      // 0x8049982C: gives the effects the colour of their area
    void fn_80499CCC(atn::Scene* scene);     // 0x80499CCC: sets the scene of all children and swings
    void fn_80499D60(MapPartsArea* area);    // 0x80499D60: sets the scene of the area of each swing

    const char* GetFileName() const { return mFile.GetName(); }  // inlined in 0x8049E480, name descriptive

private:
    int mUnk50;                              // +0x050: 0
    int mActive;                             // +0x054: set by 0x80499B9C, cleared by 0x80499C48
    atn::LH_Binary mFile;                    // +0x058
    atn::SimpleArray<BeInfo> mBeInfos;       // +0x060
    atn::SimpleArray<SwingObject*> mSwings;  // +0x068: owned
    atn::static_string<0x80, char> mName;    // +0x070: texture name from the file
    atn::Texture mTexture;         // +0x0F0
    unsigned char mVisible;                  // +0x120: 1
    unsigned char mHideBirdView;             // +0x121: option HIDE_BIRDVIEW
    atn::Vector3 mPosition;                  // +0x124: option POSITION
    float mHideY;                            // +0x130: option HIDE_BIRDVIEW_Y, 1e16 by default
};

#endif  // MAPPARTSGIMMICKLOC_H
