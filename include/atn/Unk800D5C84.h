#pragma once
#ifndef ATN_UNK800D5C84_H
#define ATN_UNK800D5C84_H

#include "atn/Matrix3x4.h"

namespace atn {

class Sphere;

// Texture matrices. The names of the file and of the functions are unknown.

// 0x800D5C84: from a scale, a rotation (sine and cosine) around the middle of the texture and a translation.
void fn_800D5C84(Matrix3x4& matrix, float scaleX, float scaleY, float sine, float cosine, float transX, float transY);
// 0x800D5D00: the same as C_MTXLightPerspective, the angle is in degrees.
void fn_800D5D00(Matrix3x4& matrix, float angle, float aspect, float scaleS, float scaleT, float transS, float transT);
// 0x800D5E18: the same as C_MTXLightOrtho.
void fn_800D5E18(Matrix3x4& matrix, float top, float bottom, float left, float right, float scaleS, float scaleT,
                 float transS, float transT);

// 0x800D5F68: for one kind of coordinates, applied to positions or directions in view space. Kind 1 is the environment
// on the screen, 2 and 3 are along the first light of the scene (3 halfway to the view), 4 is the projection of a camera.
// Kind 4 takes a camera of the scene if its number is above 0; with a sphere it looks down on the sphere instead.
Matrix3x4 fn_800D5F68(int kind, int cameraNo, int arg2, const Sphere* sphere);

}  // namespace atn

#endif  // ATN_UNK800D5C84_H
