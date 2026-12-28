#pragma once
#ifndef ATN_TEXTUREMATRIX_H
#define ATN_TEXTUREMATRIX_H

#include "atn/Matrix3x4.h"

namespace atn {

class Sphere;

// Texture matrices. The name of the header is descriptive.

// 0x800D5C84, name descriptive: from a scale, a rotation (sine and cosine) around the middle of the texture and a translation.
void CalcTextureMatrix(Matrix3x4& matrix, float scaleX, float scaleY, float sine, float cosine, float transX,
                       float transY);
// 0x800D5D00, name descriptive: the same as C_MTXLightPerspective, the angle is in degrees.
void CalcLightPerspective(Matrix3x4& matrix, float angle, float aspect, float scaleS, float scaleT, float transS,
                          float transT);
// 0x800D5E18, name descriptive: the same as C_MTXLightOrtho.
void CalcLightOrtho(Matrix3x4& matrix, float top, float bottom, float left, float right, float scaleS, float scaleT,
                    float transS, float transT);

// 0x800D5F68, name descriptive: for one kind of coordinates, applied to positions or directions in view space. Kind 1 is the environment
// on the screen, 2 and 3 are along the first light of the scene (3 halfway to the view), 4 is the projection of a camera.
// Kind 4 takes a camera of the scene if its number is above 0; with a sphere it looks down on the sphere instead.
Matrix3x4 CalcProjectionMatrix(int kind, int cameraNo, int arg2, const Sphere* sphere);

}  // namespace atn

#endif  // ATN_TEXTUREMATRIX_H
