#pragma once
#ifndef CHASEMANAGER_H
#define CHASEMANAGER_H

#include "atn/Matrix3x4.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"
#include "gmk/PlayEffectPart.h"

class ChaserGuard;
class PlayerTask;

// sizeof 0x1E8 (allocation in 0x801823A8). Primary vtable 0x8077CC18, instance pointer 0x8087F098.
class ChaseManager : public atn::Task {
public:
    explicit ChaseManager(atn::Task* parent);  // 0x80182418
    virtual ~ChaseManager();                   // 0x801825F0
    virtual bool Query();                      // 0x80182918
    virtual void LoopExecute();                // 0x801829B4
    virtual void Draw();                       // 0x80183584, empty

    void SetDirectionDraw(int enable);  // 0x80183774

    static ChaseManager* sInstance;  // 0x8087F098

private:
    // The type name is ChaseManager::State in the RSO; its value names are unknown.
    int mState;                                        // +0x048, 0 to 3
    int mUnk4C;                                        // +0x04C, recounted every frame
    int mUnk50;                                        // +0x050, recounted every frame
    int mUnk54;                                        // +0x054, recounted every frame
    int mUnk58;                                        // +0x058, frame counter
    int mUnk5C;                                        // +0x05C, id given to 0x80183618
    atn::Vector3 mUnk60;                               // +0x060, position found for mUnk5C
    int mUnk6C;                                        // +0x06C, counts up while mState is 2
    ChaserGuard* mUnk70;                               // +0x070, first guard reported to 0x80182788
    atn::static_vector<ChaserGuard*, 32> mUnk74;       // +0x074, every guard reported to 0x80182788
    PlayerTask* mUnkF8;                                // +0x0F8, player given with mUnk70
    gmk::PlayEffectPartA mUnkFC[2];                    // +0x0FC
    gmk::PlayEffectPartA mUnk114[2];                   // +0x114
    gmk::PlayEffectPartA mUnk12C[2];                   // +0x12C
    atn::Matrix3x4 mUnk144;                            // +0x144
    atn::Matrix3x4 mUnk174;                            // +0x174
    float mUnk1A4[4];                                  // +0x1A4
    float mUnk1B4;                                     // +0x1B4
    int mUnk1B8;                                       // +0x1B8, set by SetDirectionDraw
    int mUnk1BC;                                       // +0x1BC, index into the effect pairs
    int mUnk1C0;                                       // +0x1C0, -1 at construction
    atn::static_vector<PlayerTask*, 8> mUnk1C4;        // +0x1C4, filled by 0x80183588
};

#endif  // CHASEMANAGER_H
