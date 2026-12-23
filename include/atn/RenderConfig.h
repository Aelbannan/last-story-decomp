#pragma once
#ifndef ATN_RENDERCONFIG_H
#define ATN_RENDERCONFIG_H

#include "atn/Color.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"
#include "atn/Vector4.h"

namespace atn {

class CsvTab;
class MindowsFolder;

// Settings of the "Render" debug folder, sizeof 0x424 (0x800B95C4), constructor 0x800B9618.
// The names of the nested types and of the Set functions are in LastWorld_tools.rso; which function belongs to which
// type follows from the words of the map file (0x8049F4F4). Only the members used so far are listed.
class RenderConfig {
public:
    // Constructor inlined at 0x804533E4 and 0x8049ED90. sizeof 0x80. The members have the names of the "Bloom" debug
    // folder (0x800B9618).
    struct Bloom {
        Bloom()
            : mEnabled(1), mDebug(0), mSize(3), mDarkSteps(3), mStrength(1), mStrengthScale(1.0f), mBlurWidth(1.25f), mBlurHeight(1.25f),
              mBlurAngle(0.0f) {
            mKernel[0] = 2.0f;
            mKernel[1] = 1.0f;
            mKernel[3] = 1.0f;
            mKernel[2] = 0.5f;
            mKernel[4] = 0.5f;
            mColor[0] = Color(1.0f, 1.0f, 1.0f, 1.0f);
            mColor[1] = Color(1.0f, 1.0f, 1.0f, 1.0f);
            mColor[2] = Color(1.0f, 1.0f, 1.0f, 1.0f);
            mBias[0] = 0;
            mBias[1] = 0;
            mBias[2] = 0;
            mScale[0] = 0;
            mScale[1] = 0;
            mScale[2] = 0;
        }

        int mEnabled;     // +0x00
        int mDebug;       // +0x04
        int mSize;       // +0x08
        int mDarkSteps;       // +0x0C
        int mStrength;       // +0x10
        float mStrengthScale;     // +0x14
        float mBlurWidth;     // +0x18
        float mBlurHeight;     // +0x1C
        float mBlurAngle;     // +0x20
        float mKernel[5];  // +0x24
        Color mColor[3];  // +0x38
        int mBias[3];    // +0x68
        int mScale[3];    // +0x74
    };

    // Depth of field, sizeof 0x30.
    struct Dof {
        Dof()
            : mEnabled(1), mUnk04(0), mUnk08(0), mClearFar(1), mUnk10(200.0f), mUnk14(500.0f), mUnk18(30.0f),
              mUnk1C(10.0f), mWidth(320), mHeight(224), mUnk28(1.5f), mUnk2C(1.5f) {}

        int mEnabled;   // +0x00
        int mUnk04;     // +0x04
        int mUnk08;     // +0x08
        int mClearFar;  // +0x0C: word CLEARFAR
        float mUnk10;   // +0x10
        float mUnk14;   // +0x14
        float mUnk18;   // +0x18
        float mUnk1C;   // +0x1C
        int mWidth;     // +0x20
        int mHeight;    // +0x24
        float mUnk28;   // +0x28
        float mUnk2C;   // +0x2C
    };

    // sizeof 0x28.
    struct ShadowParam {
        ShadowParam() : mEnabled(1), mUnk04(0), mUnk08(250.0f), mColor(0.5f, 0.5f, 0.5f, 1.0f) {
            mDirection = Vector3(1.0f, -1.0f, 1.0f).GetNormalize();
        }

        void fn_800BBD90(CsvTab& csv);  // 0x800BBD90: reads the values from the map file
        void fn_800BBEFC(MindowsFolder* folder);  // 0x800BBEFC: adds the values to a debug folder

        int mEnabled;        // +0x00
        int mUnk04;          // +0x04
        float mUnk08;        // +0x08
        Color mColor;        // +0x0C
        Vector3 mDirection;  // +0x1C
    };

    // sizeof 0x48.
    struct GodRay {
        GodRay()
            : mEnabled(0), mUnk04(0), mUnk08(2), mUnk0C(3), mUnk10(1), mUnk14(0), mUnk18(0), mUnk1C(-3.0f),
              mUnk20(-3.0f), mUnk24(1.0f), mColor(0.75f, 0.75f, 0.75f, 1.0f), mUnk38(0.0f, 1.0f, 0.0f), mUnk44(100.0f) {
        }

        void fn_800BB6C0(CsvTab& csv);  // 0x800BB6C0: reads the values from the map file
        void fn_800BB4FC(MindowsFolder* folder);  // 0x800BB4FC: adds the values to a debug folder

        int mEnabled;    // +0x00
        int mUnk04;      // +0x04
        int mUnk08;      // +0x08
        int mUnk0C;      // +0x0C
        int mUnk10;      // +0x10: 0 or 1, the meaning of mUnk38
        int mUnk14;      // +0x14
        int mUnk18;      // +0x18: 0 to 2
        float mUnk1C;    // +0x1C
        float mUnk20;    // +0x20
        float mUnk24;    // +0x24
        Color mColor;    // +0x28
        Vector3 mUnk38;  // +0x38
        float mUnk44;    // +0x44
    };

    // sizeof 0x50. Event::ColorMatrixParam has the same layout.
    struct ColorMatrix {
        ColorMatrix() : mEnabled(0), mUnk44(0), mUnk48(0), mUnk4C(1.0f) {
            mRow[0] = Vector4(1.0f, 0.0f, 0.0f, 0.0f);
            mRow[1] = Vector4(0.0f, 1.0f, 0.0f, 0.0f);
            mRow[2] = Vector4(0.0f, 0.0f, 1.0f, 0.0f);
            mRow[3] = Vector4(0.0f, 0.0f, 0.0f, 0.0f);
        }

        void fn_800BBFE8(CsvTab& csv);  // 0x800BBFE8: reads the values from the map file
        void fn_800BC194(MindowsFolder* folder);  // 0x800BC194: adds the values to a debug folder

        int mEnabled;     // +0x00
        Vector4 mRow[4];  // +0x04
        int mUnk44;       // +0x44
        int mUnk48;       // +0x48
        float mUnk4C;     // +0x4C
    };

    // sizeof 0x34, from the members that the constructor sets.
    struct GammaSettings {
        GammaSettings();  // 0x800BC2E0

        void fn_800BC328(CsvTab& csv);  // 0x800BC328: reads the values from the map file

        int mUnk00;        // +0x00
        int mEnabled;      // +0x04
        float mUnk08;      // +0x08
        float mUnk0C[8];   // +0x0C
        float mUnk2C;      // +0x2C
        float mUnk30;      // +0x30
    };

    // Effect that database/camp/camp_config.csv describes (0x805303D4), sizeof 0x24, copy constructor 0x80366E08. The last members have the names of
    // the words of that file.
    struct Unk374 {
        Unk374() : mEnabled(0), mUnk04(0), mColor(1.0f, 1.0f, 1.0f, 1.0f), mAngle(0.0f), mScale(0.0f), mZoom(0.0f) {}  // 0x803D6E3C

        int mEnabled;  // +0x00
        int mUnk04;    // +0x04
        Color mColor;  // +0x08
        float mAngle;  // +0x18
        float mScale;  // +0x1C
        float mZoom;   // +0x20
    };

    // Fog of a scene, sizeof 0x1C.
    struct Fog {
        Fog() : mMode(0), mStart(150.0f), mEnd(500.0f), mColor(0.5f, 0.5f, 0.5f, 1.0f) {}  // inlined at 0x800BC8FC

        int mMode;     // +0x00: 0 is off
        float mStart;  // +0x04
        float mEnd;    // +0x08
        Color mColor;  // +0x0C
    };

    // The names of this one and of the next are in LastWorld_tools.rso; the words of the map file and the debug folders
    // of MapPartsArea show which is which (0x8049248C, 0x80495788).
    struct Rain {
        Rain() : mUnk00(0), mUnk04(0), mUnk08(1.0f), mUnk0C(0.05f) {}

        void fn_800BB994(CsvTab& csv);            // 0x800BB994: reads the values from the map file
        void fn_800BB8D8(MindowsFolder* folder);  // 0x800BB8D8: adds the values to a debug folder

        int mUnk00;    // +0x00
        int mUnk04;    // +0x04
        float mUnk08;  // +0x08
        float mUnk0C;  // +0x0C
    };

    struct Haze {
        Haze() : mUnk00(0), mUnk04(0), mUnk08(0.2f), mUnk0C(0.0f, 0.01f), mUnk14(10.0f, 5.0f), mUnk1C(0.0f, 224.0f),
              mUnk24(640.0f, 224.0f), mUnk2C(0.0f, 0.0f, 1.0f, 1.0f) {}

        void fn_800BBBB0(CsvTab& csv);            // 0x800BBBB0: reads the values from the map file
        void fn_800BBA64(MindowsFolder* folder);  // 0x800BBA64: adds the values to a debug folder

        int mUnk00;         // +0x00
        int mUnk04;         // +0x04
        float mUnk08;       // +0x08
        Vector2 mUnk0C;     // +0x0C
        Vector2 mUnk14;     // +0x14
        Vector2 mUnk1C;     // +0x1C
        Vector2 mUnk24;     // +0x24
        Vector4 mUnk2C;     // +0x2C
    };

    // Settings of the motion blur. The name is descriptive: RestoreMotionBlur() of Event::Manager copies them.
    struct MotionBlur {
        MotionBlur()
            : mUnk00(0), mUnk04(0), mUnk08(0), mUnk0C(1.0f), mUnk10(0.0f), mUnk14(0), mUnk18(0), mUnk1C(0.02f),
              mUnk20(0.02f) {}

        int mUnk00;    // +0x00, enables the effect
        int mUnk04;    // +0x04
        int mUnk08;    // +0x08
        float mUnk0C;  // +0x0C
        float mUnk10;  // +0x10
        int mUnk14;    // +0x14
        int mUnk18;    // +0x18
        float mUnk1C;  // +0x1C
        float mUnk20;  // +0x20
    };

    static RenderConfig* instance_;  // 0x8087EFA8

    // Inline; large functions call the weak copies at 0x802F0990 and 0x802F0988. The names are descriptive.
    static RenderConfig* GetInstance() { return instance_; }
    float GetFrameStep() const { return mFrameStep; }

    void SetClearColor(const Color& color) { mClearColor = color; }
    void SetBloom(const Bloom& bloom) { mBloom = bloom; }
    void SetDof(const Dof& dof) { mDof = dof; }
    void SetShadowParams(const ShadowParam& param) { mShadow = param; }
    void SetGodRay(const GodRay& godRay) { mGodRay = godRay; }
    void SetColorMatrix(const ColorMatrix& matrix) { mColorMatrix = matrix; }  // 0x80366D40
    const Bloom& GetBloom() const { return mBloom; }  // 0x80453DB4, the name is descriptive
    // Inlined in 0x80532ABC, where the order of the instructions shows them; the names are descriptive.
    const Color& GetClearColor() const { return mClearColor; }
    const Dof& GetDof() const { return mDof; }
    const ShadowParam& GetShadowParams() const { return mShadow; }
    // Weak functions of NewCampTask.cpp; the names are descriptive.
    GammaSettings& GetGamma() { return mGamma; }               // 0x8052B7F4
    void SetGamma(const GammaSettings& gamma) { mGamma = gamma; }
    // These two put effects back to their default values. Two functions, because the game loads instance_ once for
    // each and keeps the temporaries apart (0x8049ED90). The names are descriptive.
    void ResetEffects() {
        mBloom.mEnabled = 1;
        SetBloom(Bloom());
        SetDof(Dof());
        SetGodRay(GodRay());
        SetColorMatrix(ColorMatrix());
    }
    void ResetShadow() { SetShadowParams(ShadowParam()); }
    void SetCameraNearClip(float clip) { mCameraNearClip = clip; }
    void SetCameraFarClip(float clip) { mCameraFarClip = clip; }

    // Weak functions in the game, emitted in GameTask.cpp. The names are unknown.
    const Unk374& GetUnk374() const { return mUnk374; }                  // 0x80366DA4
    void SetUnk374(Unk374 param) { mUnk374 = param; }                    // 0x80366DAC
    void fn_80366DF8(int enable) { mMotionBlur.mUnk00 = enable; }                  // 0x80366DF8
    void fn_80366E00(float frameStep) { mFrameStep = frameStep; }          // 0x80366E00
    ColorMatrix& GetColorMatrix() { return mColorMatrix; }  // 0x80373100, the name is descriptive
    MotionBlur& GetMotionBlur() { return mMotionBlur; }
    void SetMotionBlur(const MotionBlur& param) { mMotionBlur = param; }

    int mUnk000;                   // +0x000, unknown
    int mUnk004;                   // +0x004, calls 0x8007A4CC every frame (0x800BE530)
    unsigned char mUnk008[4];      // +0x008, unknown
    int mUnk00C;                   // +0x00C, draws the nodes of the models (0x8008CD60)
    int mUnk010;                   // +0x010, draws the bounding spheres of the models
    int mUnk014;                   // +0x014, draws only occluders
    int mUnk018;                   // +0x018, draws the safe areas of a television (0x800BE120)
    int mUnk01C;                   // +0x01C, draws the borders of a 4:3 picture on a wide screen (0x800BE090)
    unsigned char mUnk020[0xC];    // +0x020, unknown
    int mUnk02C;                   // +0x02C, turns all fog off (0x800C06B0)
    int mUnk030;                   // +0x030, gamma of the copy to the frame buffer (0x8007192C)
    int mUnk034;                   // +0x034, VISetGamma (0x8007192C), raised during some movies (0x8048E9E0)
    unsigned char mUnk038[4];      // +0x038, unknown
    Color mClearColor;             // +0x03C
    MindowsFolder* mFolder;        // +0x04C, the "Render" debug folder; RenderManager adds to it (0x800BD104)
    int mUnk050;                   // +0x050, materials then use the shaders "default" and "color" (0x80081080)
    Bloom mBloom;                  // +0x054
    Dof mDof;                      // +0x0D4
    ShadowParam mShadow;           // +0x104
    int mUnk12C;                   // +0x12C: makes the shadows red (0x80073A6C), draws the volume and the camera of the shadow (0x800B8694)
    unsigned char mUnk130[4];      // +0x130, unknown
    int mUnk134;                   // +0x134, set for some maps (0x8049D2E4)
    int mUnk138;                   // +0x138: the shadow covers only the objects, otherwise the box below (0x800B8044)
    unsigned char mUnk13C[4];      // +0x13C, unknown
    int mUnk140;                   // +0x140: calculates the volume of the shadow every frame (0x800B8020)
    int mUnk144;                   // +0x144, the script switches it off in one scene (0x803A0D70)
    unsigned char mUnk148[4];      // +0x148, unknown
    int mUnk14C;                   // +0x14C, shows only the textures of the lights (0x80073194)
    unsigned char mUnk150[4];      // +0x150, unknown
    int mUnk154;                   // +0x154, added to the depth ramp of the RenderManager (0x800BD9C0)
    int mUnk158;                   // +0x158: width of the picture of the shadow in pixels (0x800B8984)
    int mUnk15C;                   // +0x15C: height
    float mUnk160;                 // +0x160: z, y and x of the box that the shadow covers without mUnk138, maximum and
    float mUnk164;                 // +0x164: minimum in turn (0x800B80B4)
    float mUnk168;                 // +0x168
    float mUnk16C;                 // +0x16C
    float mUnk170;                 // +0x170
    float mUnk174;                 // +0x174
    int mUnk178;                   // +0x178, added to the level of detail in the shadow (0x8008E304)
    int mUnk17C;                   // +0x17C: rounds the box of the shadow to multiples of mUnk180 (0x800B8110)
    float mUnk180;                 // +0x180
    unsigned char mUnk184[0x8];    // +0x184, unknown
    int mUnk18C;                   // +0x18C, the simple kind of shadow is used (0x80074EC8)
    float mUnk190;                 // +0x190: margin around the box of the shadow (0x800B818C)
    unsigned char mUnk194[0x2C];   // +0x194, unknown
    float mCameraNearClip;         // +0x1C0, word CAMERA_CLIP
    float mCameraFarClip;          // +0x1C4
    unsigned char mUnk1C8[8];      // +0x1C8, unknown
    int mUnk1D0;                   // +0x1D0, if set, atn::ModelInstance tests its bounding box
    unsigned char mUnk1D4[4];      // +0x1D4, unknown
    float mUnk1D8;                 // +0x1D8: added to the depth of an occluder before it is compared (0x800B64DC)
    int mUnk1DC;                   // +0x1DC: draws the depth map of the occluders and the tested boxes on the screen
    int mUnk1E0;                   // +0x1E0: draws the triangles of the occluders (0x800B47AC)
    int mUnk1E4;                   // +0x1E4: draws the tested boxes in the world, colored by the result (0x800B5994)
    unsigned char mUnk1E8[4];      // +0x1E8, unknown
    float mUnk1EC;                 // +0x1EC: distance up to which occluders are used (0x8008D78C)
    float mUnk1F0;                 // +0x1F0: width and height of the smallest occluder on the screen
    float mUnk1F4;                 // +0x1F4: boxes smaller than this on the screen count as hidden (0x800B5F30)
    unsigned char mUnk1F8[0xC];    // +0x1F8, unknown
    int mUnk204;                   // +0x204, a material that is set already is not set again (0x80074EC8)
    float mUnk208[4];              // +0x208: distances of the levels of detail (0x80092A4C)
    float mUnk218;                 // +0x218, distance from which CharaTask::Update leaves the motion out
    float mUnk21C;                 // +0x21C, distance from which CharaTask::ControlMotion plays only one motion
    int mUnk220;                   // +0x220, beyond mUnk21C only one of so many frames is calculated (0x80145334)
    int mTexAnisotropy;            // +0x224, for textures with mipmaps (0x8007B100); the names are descriptive
    int mTexEdgeLod;               // +0x228
    float mTexLodBias;             // +0x22C
    unsigned char mUnk230[0x10];   // +0x230, unknown
    MotionBlur mMotionBlur;                // +0x240
    GodRay mGodRay;                // +0x264
    Rain mUnk2AC;                  // +0x2AC
    unsigned char mUnk2BC[0x4C];   // +0x2BC, unknown
    int mUnk308;                   // +0x308: shows the picture of the reflection on the screen (0x800B6AC4)
    unsigned char mUnk30C[0x18];   // +0x30C, unknown
    ColorMatrix mColorMatrix;      // +0x324
    Unk374 mUnk374;                // +0x374
    int mUnk398;                   // +0x398, set for all maps but the towns and dungeon 18-1 (0x8049ED90)
    int mUnk39C;                   // +0x39C, sorts the elements of a layer by material (0x800BE8B4)
    unsigned char mUnk3A0[4];      // +0x3A0, unknown
    float mFrameStep;              // +0x3A4, 1 at normal speed; the name is descriptive
    int mUnk3A8;                   // +0x3A8, kind of the texture cache: 0 to 2 (0x80071E04)
    int mUnk3AC;                   // +0x3AC, 0 for a progressive picture (0x800BC798), saved and restored around a movie (0x8048E9E0)
    int mVerticalFilter[7];        // +0x3B0, the name is descriptive
    int mVerticalFilterSum;        // +0x3CC, of the seven values, written by 0x80071AFC; the name is descriptive
    unsigned char mUnk3D0[0xC];    // +0x3D0, unknown
    GammaSettings mGamma;          // +0x3DC
    int mUnk410;                   // +0x410, enables mUnk20F_10 of the characters (0x80145334)
    int mUnk414;                   // +0x414
    float mUnk418;                 // +0x418, lengths and angle of the two directions of Layer2DBlur (0x800B2EA0)
    float mUnk41C;                 // +0x41C
    float mUnk420;                 // +0x420
};

}  // namespace atn

#endif  // ATN_RENDERCONFIG_H
