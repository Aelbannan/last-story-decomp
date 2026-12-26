#pragma once
#ifndef ATN_LIGHTLIST_H
#define ATN_LIGHTLIST_H

#include "atn/Light.h"
#include "atn/Vector3.h"
#include "std/vector.h"

namespace atn {

class Scene;

// The lights that are used for an object, sizeof 0x24, sorted by the distance. The name is descriptive.
struct NearLights {
    NearLights();  // 0x80079ECC

    void fn_80079EFC(const Light* light, float distance);  // 0x80079EFC: adds one if there is room or it is nearer

    int mCount;               // +0x00
    const Light* mLights[4];  // +0x04
    float mUnk14[4];          // +0x14: distances, 1e16 if there is none
};

// Lights that are added to those of the scene, sizeof 0xC (0x8007A100). The name is descriptive.
class LightList {
public:
    static void fn_8007A100();  // 0x8007A100: creates lbl_8087EEF8

    // Inlined in 0x80485028; the name is descriptive.
    void Add(Light light) { mLights.push_back(light); }

    void fn_8007A154(int index);  // 0x8007A154: removes one
    // The most important lights of the list, for an object or for all. Both take the first four.
    NearLights fn_8007A36C(Vector3 center, float radius, const Scene* scene);  // 0x8007A36C
    NearLights fn_8007A41C();                                                  // 0x8007A41C
    void fn_8007A4CC();  // 0x8007A4CC: draws them for the debug menu

    std::vector<Light> mLights;  // +0x00
};

}  // namespace atn

extern "C" atn::LightList* lbl_8087EEF8;

#endif  // ATN_LIGHTLIST_H
