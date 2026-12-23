#pragma once
#ifndef ATN_DRAWHELPER_H
#define ATN_DRAWHELPER_H

#include "atn/FrameAllocator.h"
#include "atn/Texture.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"
#include "atn/Vector4.h"

namespace atn {

class Matrix3x4;

// Draws text and simple shapes, sizeof 0x504. The nested classes are the queued commands (see atn/DrawHelper/).
// Only the members used so far are listed.
class DrawHelper {
public:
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

    void DrawD2Rect(float x, float y, float z, float w, float h, unsigned int color);  // 0x80060D58
    void DrawLine(const Vector3& start, const Vector3& end, float arg2, unsigned int color);  // 0x80063764

    // All of these draw a part of a texture: position and size, then the place and size of the part. The command they
    // queue tells them apart: ComDrawTextureMono has no colors, ComDrawTextureMask a second texture. The three values before the part are the center and the angle of a rotation, blend is the blend mode.
    void fn_8005E3E4(float x, float y, float z, float w, float h, float u, float v, float uw, float vh,
                     unsigned int color, Texture* texture, int blend, int arg12);  // 0x8005E3E4
    void fn_8005E838(float x, float y, float z, float w, float h, float u, float v, float uw, float vh, float maskU,
                     float maskV, float maskW, float maskH, unsigned int color, Texture* texture, Texture* mask,
                     int blend);  // 0x8005E838
    void fn_8005EEA0(float x, float y, float z, float w, float h, float centerX, float centerY, float angle, float u,
                     float v, float uw, float vh, unsigned int color, Texture* texture, int blend,
                     int arg15);  // 0x8005EEA0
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

    void fn_8006144C(float startX, float startY, float endX, float endY, float z, unsigned int color);  // 0x8006144C: line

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

    // 0x80064F00: copies the vertices and queues them; the third argument is a GXPrimitive.
    void fn_80064F00(const Vertex* vertices, int num, int primitive, int arg3, const Texture* texture, float depth);
    void fn_80064AC4(const Vector3& position, const Vector3& rotation, const Vector3& scale, const Vector2& uvStart,
                     const Vector2& uvEnd, unsigned int color, int arg7, float z, const Texture* texture,
                     int arg10);  // 0x80064AC4: textured rectangle
    static DrawHelper* GetInstance() { return instance_; }  // 0x800F7250, name descriptive
    // 0x80062C8C: the wall of a cylinder around a point. The names are descriptive.
    void fn_80062C8C(float x, float y, float z, float depth, float radius, float height, int num, unsigned int color);
    // 0x80063484: sector of a circle with its center direction and angle. The names are descriptive.
    void fn_80063484(float x, float y, float z, float rotationY, float depth, float radius, float angle, int num,
                     unsigned int color);
    void DrawLineSphere(const Vector3& center, float radius, float z, unsigned int color);  // 0x80063D3C

    static DrawHelper* instance_;  // 0x8087EEB0

    unsigned char mUnk00[4];     // +0x00: unknown
    FrameAllocator mCommands;    // +0x04: memory for the commands of one frame (0x8005DED8)
    Texture mWhite;              // +0x10: name descriptive; used for shapes without a texture (0x801EFB90, 0x804A894C)
    unsigned char mUnk40[0x30];  // +0x40: unknown
    Texture mUnk70;              // +0x70
    int mUnkA0;                  // +0xA0: set by atn::D2A_Task::Draw while it draws
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_H
