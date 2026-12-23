#pragma once
#ifndef ATN_DRAWHELPER_H
#define ATN_DRAWHELPER_H

#include "atn/Texture.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"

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

    void DrawFont(float x, float y, float z, float w, float h, const char* text, unsigned int color, bool arg7,
                  int arg8, float arg9, bool arg10);  // 0x800616C0
    void DrawFontU(float x, float y, float z, float w, float h, const wchar_t* text, unsigned int color, bool arg7,
                   int arg8, float arg9, bool arg10, int arg11, float arg12, float arg13,
                   unsigned int arg14);  // 0x80061824

    void DrawD2Rect(float x, float y, float z, float w, float h, unsigned int color);  // 0x80060D58
    void DrawLine(const Vector3& start, const Vector3& end, float arg2, unsigned int color);  // 0x80063764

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

    static DrawHelper* GetInstance() { return instance_; }  // 0x800F7250, name descriptive
    // 0x80062C8C: the wall of a cylinder around a point. The names are descriptive.
    void fn_80062C8C(float x, float y, float z, float depth, float radius, float height, int num, unsigned int color);
    // 0x80063484: sector of a circle with its center direction and angle. The names are descriptive.
    void fn_80063484(float x, float y, float z, float rotationY, float depth, float radius, float angle, int num,
                     unsigned int color);
    void DrawLineSphere(const Vector3& center, float radius, float z, unsigned int color);  // 0x80063D3C

    static DrawHelper* instance_;  // 0x8087EEB0

    unsigned char mUnk00[0x10];  // +0x00: unknown
    unsigned char mUnk10[0x60];  // +0x10: starts with an object passed to 0x8005E3E4
    Texture mUnk70;              // +0x70
    int mUnkA0;                  // +0xA0: set by atn::D2A_Task::Draw while it draws
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_H
