#pragma once
#ifndef ATN_DRAWHELPER_H
#define ATN_DRAWHELPER_H

#include "atn/FrameAllocator.h"
#include "atn/Matrix3x4.h"
#include "atn/Sphere.h"
#include "atn/Texture.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"
#include "atn/Vector4.h"
#include "std/basic_string.h"

namespace atn {
class ColliObject;
class ColliTree;

// Draws text and simple shapes, sizeof 0x504 (0x8005DD60). The nested classes are the queued commands (see
// atn/DrawHelper/).
class DrawHelper {
public:
    DrawHelper() : mUnkA0(18) { mMatrix.SetIdentity(); }  // inlined in 0x8005DD60
    virtual ~DrawHelper();                                // 0x8005DE30

    static void fn_8005DD60();                          // 0x8005DD60: creates the instance
    void fn_8005DED8(int size, const std::string& fontName);   // 0x8005DED8: size of the memory for the commands of a frame

    class DrawCommand;
    class ComDrawColliObject;
    class ComDrawColliTree;
    class ComDrawD3TextureMask;
    class ComDrawFont;
    class ComDrawFontSideFade;
    class ComDrawLine;
    class ComDrawTexture;
    class ComDrawTextureAdd;
    class ComDrawTextureMask;
    class ComDrawTextureMaskMono;
    class ComDrawTextureMono;
    class ComDrawWindow;

    // Corner of a texture, sizeof 0x20. The name is descriptive.
    struct TextureVertex {
        TextureVertex() {}  // 0x8005ED68
        void Set(const Vector3& position, unsigned int color, const Vector4& uv) {  // 0x804ABF4C
            mPosition = position;
            mColor = color;
            mUv = uv;
        }

        Vector3 mPosition;    // +0x00
        unsigned int mColor;  // +0x0C
        Vector4 mUv;          // +0x10
    };

    void DrawFont(float x, float y, float z, float w, float h, const char* text, unsigned int color, bool arg7,
                  int arg8, float arg9, bool arg10);  // 0x800616C0
    void DrawFont(float x, float y, float z, float w, float h, const char* text, unsigned int color, bool arg7) {
        DrawFont(x, y, z, w, h, text, color, arg7, 0, 0.0f, false);  // weak at 0x80221CAC
    }
    void DrawFontU(float x, float y, float z, float w, float h, const wchar_t* text, unsigned int color, bool arg7,
                   int arg8, float arg9, bool arg10, int arg11, float arg12, float arg13,
                   unsigned int arg14);  // 0x80061824
    // 0x80061AE4: the same with soft edges on the left and right. The last three are the left edge of the visible area,
    // its width and the part of the width that fades.
    void fn_80061AE4(float x, float y, float z, float w, float h, const wchar_t* text, unsigned int color, bool arg7,
                     int arg8, float arg9, bool arg10, int arg11, float arg12, float arg13, unsigned int arg14,
                     float left, float width, float fade);

    // Vertex of the shapes without a texture, sizeof 0x10. The names are descriptive.
    struct LineVertex {
        LineVertex() {}  // 0x800610A0
        void Set(const Vector3& position, unsigned int color) {
            mPosition = position;
            mColor = color;
        }

        Vector3 mPosition;    // +0x00
        unsigned int mColor;  // +0x0C, 0xAARRGGBB
    };

    // A whole texture; the bool turns the blending on. The name is in LastWorld_tools.rso with the arguments of
    // 0x8005DFC8.
    void DrawD2(float x, float y, float z, float w, float h, unsigned int color, GXTexObj* texture,
                bool blend);  // 0x8005DF90
    void DrawD2(float x, float y, float z, float w, float h, unsigned int color, Texture* texture,
                bool blend);  // 0x8005DFC8
    // A part of a texture, with u and v of two opposite corners.
    void fn_8005E000(float x, float y, float z, float w, float h, float left, float top, float right, float bottom,
                     unsigned int color, GXTexObj* texture, int is2D, bool blend);  // 0x8005E000
    // Fills the screen with a texture.
    void fn_8005ED6C(float z, unsigned int color, GXTexObj* texture);  // 0x8005ED6C

    void DrawD2Rect(float x, float y, float z, float w, float h, unsigned int color);  // 0x80060D58
    void DrawLine(const Vector3& start, const Vector3& end, float arg2, unsigned int color);  // 0x80063764

    // All of these draw a part of a texture: position and size, then the place and size of the part. The command they
    // queue tells them apart: ComDrawTextureMono has no colors, ComDrawTextureMask a second texture. The three values before the part are the center and the angle of a rotation, blend is the blend mode.
    void fn_8005E3E4(float x, float y, float z, float w, float h, float u, float v, float uw, float vh,
                     unsigned int color, Texture* texture, int blendMode, bool blend);  // 0x8005E3E4
    void fn_8005E40C(float x, float y, float z, float w, float h, float left, float top, float right, float bottom,
                     unsigned int color, GXTexObj* texture, int blendMode, bool blend);  // 0x8005E40C
    void fn_8005E7F4(float x, float y, float z, float w, float h, float left, float top, float right, float bottom,
                     unsigned int color, Texture* texture, Texture* mask);  // 0x8005E7F4: with a whole mask
    void fn_8005E838(float x, float y, float z, float w, float h, float u, float v, float uw, float vh, float maskU,
                     float maskV, float maskW, float maskH, unsigned int color, Texture* texture, Texture* mask,
                     int blend);  // 0x8005E838
    // The next two turn the texture around its center.
    void fn_8005EDF0(float x, float y, float z, float w, float h, float angle, float left, float top, float right,
                     float bottom, unsigned int color, Texture* texture, int blendMode, bool blend);  // 0x8005EDF0
    void fn_8005EE38(float x, float y, float z, float w, float h, float angle, float left, float top, float right,
                     float bottom, float maskLeft, float maskTop, float maskRight, float maskBottom,
                     unsigned int color, Texture* texture, Texture* mask, int blendMode);  // 0x8005EE38
    void fn_8005EEA0(float x, float y, float z, float w, float h, float centerX, float centerY, float angle, float u,
                     float v, float uw, float vh, unsigned int color, Texture* texture, int blendMode,
                     bool blend);  // 0x8005EEA0
    void fn_8005EEE0(float x, float y, float z, float w, float h, float centerX, float centerY, float angle,
                     float left, float top, float right, float bottom, unsigned int color, GXTexObj* texture,
                     int blendMode, bool blend);  // 0x8005EEE0
    void fn_8005F36C(float x, float y, float z, float w, float h, float centerX, float centerY, float angle, float u,
                     float v, float uw, float vh, float maskU, float maskV, float maskW, float maskH,
                     unsigned int color, Texture* texture, Texture* mask, int blend);  // 0x8005F36C
    void DrawD2MonoUV(float x, float y, float z, float w, float h, float u, float v, float uw, float vh,
                      unsigned int color, Texture* texture);  // 0x8005F90C
    void fn_8005FD80(float x, float y, float z, float w, float h, float u, float v, float uw, float vh, float maskU,
                     float maskV, float maskW, float maskH, unsigned int color, Texture* texture,
                     Texture* mask);  // 0x8005FD80
    void fn_800602E8(float x, float y, float z, float w, float h, float centerX, float centerY, float angle, float u,
                     float v, float uw, float vh, unsigned int color, Texture* texture);  // 0x800602E8
    void fn_800607C0(float x, float y, float z, float w, float h, float centerX, float centerY, float angle, float u,
                     float v, float uw, float vh, float maskU, float maskV, float maskW, float maskH,
                     unsigned int color, Texture* texture, Texture* mask);  // 0x800607C0

    // Outline of a rectangle.
    void fn_800610A4(float x, float y, float z, float w, float h, unsigned int color);  // 0x800610A4
    void fn_8006144C(float startX, float startY, float endX, float endY, float z, unsigned int color);  // 0x8006144C: line

    // Frame of a window: four corners of the first texture, sides of the second one. The scale is that of the corners.
    void fn_80061E2C(float x, float y, float z, float w, float h, float marginX, float marginY, float scaleX,
                     float scaleY, unsigned int color, Texture* corner, Texture* side, int blendMode);  // 0x80061E2C

    // Both queue a draw command; they do not use arg4.
    void fn_80062908(ColliObject* object, int arg1, int arg2, int arg3, int arg4, float depth);  // 0x80062908
    void fn_8006297C(ColliTree* tree, int arg1, int arg2, int arg3, int arg4, float depth);      // 0x8006297C

    void fn_800629F0(const Vector3& center, const Vector3& size, float arg2, unsigned int color,
                     const Matrix3x4* matrix);  // 0x800629F0: box, turned by the matrix if there is one

    // Vertex of the shapes with a texture, sizeof 0x18. The names are descriptive.
    struct Vertex {
        Vertex() {}  // 0x8005E3E0
        void Set(const Vector3& position, unsigned int color, const Vector2& uv) {  // 0x800F831C
            mPosition = position;
            mColor = color;
            mUV = uv;
        }

        Vector3 mPosition;    // +0x00
        unsigned int mColor;  // +0x0C, 0xAARRGGBB
        Vector2 mUV;          // +0x10
    };

    // Rectangle of the size 1 in 3D, with a mask, that is scaled, turned and moved.
    void fn_80064AC4(const Vector3& position, const Vector3& rotation, const Vector3& scale, float depth,
                     const Vector2& uvMin, const Vector2& uvMax, unsigned int color, Texture* texture, Texture* mask,
                     int zTest);  // 0x80064AC4
    // 0x80064F00: copies the vertices and queues them.
    void fn_80064F00(const Vertex* vertices, int num, GXPrimitive primitive, Texture* texture, Texture* mask,
                     float depth);

    static DrawHelper* GetInstance() { return instance_; }  // 0x800F7250, name descriptive
    // 0x80062C8C: the wall of a cylinder around a point. The names are descriptive.
    void fn_80062C8C(float x, float y, float z, float depth, float radius, float height,
                     unsigned int num, unsigned int color);
    // 0x80062F7C: the same with an arrow on the ground that shows a direction. 0x80063200: circle on the ground.
    void fn_80062F7C(float x, float y, float z, float depth, float radius, float height, float rotationY,
                     unsigned int num, unsigned int color);
    void fn_80063200(float x, float y, float z, float depth, float radius, unsigned int num, unsigned int color);
    // 0x80063484: sector of a circle with its center direction and angle. The names are descriptive.
    void fn_80063484(float x, float y, float z, float rotationY, float depth, float radius, float angle,
                     unsigned int num, unsigned int color);
    // 0x800638B0: line with an arrow head at its end; a length of 0 or less gives a part of that of the line.
    void fn_800638B0(const Vector3& start, const Vector3& end, float depth, float headLength, unsigned int color);
    void DrawLineSphere(const Vector3& center, float radius, float z, unsigned int color);  // 0x80063D3C
    void DrawLineSphere(const Sphere& sphere, float z, unsigned int color) { DrawLineSphere(sphere.mCenter, sphere.mRadius, z, color); }
    // 0x800641CC: cone around a direction, the angle is in degrees.
    void fn_800641CC(const Vector3& position, const Vector3& direction, float length, float angle, float depth,
                     unsigned int color);
    // 0x8006471C: capsule.
    void fn_8006471C(const Vector3& start, const Vector3& end, float radius, float depth, unsigned int color);

    Texture* GetWhiteTexture() { return &mWhite; }  // inlined in 0x801F9FB0, the name is descriptive

    static DrawHelper* instance_;  // 0x8087EEB0

    FrameAllocator mCommands;    // +0x04: memory for the commands of one frame (0x8005DED8)
    Texture mWhite;              // +0x10: name descriptive; used for shapes without a texture (0x801EFB90, 0x804A894C)
    Texture mGray;               // +0x40: "common/sys_gray.texture"
    Texture mUnk70;              // +0x70: "common/sys_fade.texture"
    int mUnkA0;                  // +0xA0: layer of the commands, set by atn::D2A_Task::Draw. 6, 8 and 13 are 3D
    Matrix3x4 mMatrix;           // +0xA4: applied to the corners of the 2D shapes
    Matrix3x4 mUnkD4;            // +0xD4: view matrix, saved and set by D3AnimeInstance (0x80203328)
    wchar_t mTextBuffer[512];    // +0x104: converted text of DrawFont
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_H
