#include "atn/RenderConfig.h"

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/GraphicsDevice.h"
#include "atn/Mindows.h"
#include "atn/StringUtil.h"

#include <stdio.h>
#include <string.h>

namespace atn {

RenderConfig* RenderConfig::instance_;

void RenderConfig::Create() {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_6, "", "", 0) RenderConfig;
    }
}

RenderConfig::RenderConfig()
    : mUnk004(0), mUnuseModelFrustum(0), mUnk00C(0), mUnk010(0), mUnk014(0), mUnk018(0), mUnk01C(0), mWireframe(0),
      mUnk024(0), mDisableLightMap(0), mUnk02C(0), mUnk030(0), mUnk034(10), mScreenShot(0),
      mClearColor(0.0f, 0.0f, 0.0f, 1.0f), mUnk050(0), mShadowDebug(0), mCasterAabb(1), mSelfShadow(0),
      mGenerateFrustum(1), mUnk144(1), mForceCoverage(0), mDebugCoverage(0), mCullShadowShaders(1), mUnk154(0),
      mMapWidth(GraphicsDevice::GetInstance()->GetWidth()), mMapHeight(GraphicsDevice::GetInstance()->GetHeight()),
      mMaxZ(200.0f), mMinZ(-200.0f), mMaxY(200.0f), mMinY(-200.0f), mMaxX(200.0f), mMinX(-200.0f), mUnk178(2),
      mShadowClamp(1), mClamp(10.0f), mForceDepth(0), mForceProject(0), mSimpleProject(1), mAabbBias(10.0f), mUnk194(0),
      mUnk198(0.0f), mUnk19C(500.0f), mUnk1A0(0.6f, 0.6f, 0.5f, 1.0f), mShaderDist(0.0f), mShaderBias(0),
      mNodeArea(200.0f), mNodeDebug(0), mCameraNearClip(1.0f), mCameraFarClip(5000.0f), mShowGpuInfo(0),
      mGpuInfoDepth(2), mUnk1D0(1), mOcclusionAabb(1), mOcclusionZBias(0.0001f), mOcclusionDebug(0),
      mOcclusionDebugModel(0), mOcclusionDebug3D(0), mUnk1E8(6), mUnk1EC(1000.0f), mUnk1F0(25.0f),
      mOcclusionModelArea(50.0f), mOcclusionScale(1.0f, 1.0f, 1.0f), mDeltaShader(1), mForceLightingOff(0),
      mTexAnisotropy(1), mTexEdgeLod(1), mTexLodBias(0.0f), mForceNoMips(0), mShowMips(0), mUnk238(0.0f),
      mUnk23C(0.0f), mCloudsEnabled(1), mCloudSize(256.0f), mCloudSpeedX(0.5f), mCloudSpeedY(0.5f),
      mViewReflection(0), mUnk30C(0), mUnk310(0), mUnk314(320), mUnk318(224), mViewMask(0), mViewMaskFull(0),
      mUnk398(1), mUnk39C(1), mMaterialDelta(1), mFrameStep(1.0f), mCacheMode(2), mUnk3D0(0), mUnk3D4(0),
      mUnk3D8(0.0f), mUnk410(1), mUnk414(0), m2DBlurWidth(0.5f), m2DBlurHeight(0.5f), m2DBlurAngle(0.0f) {
    mLodDistance[0] = 40.0f;
    mLodDistance[1] = 120.0f;
    mLodDistance[2] = 250.0f;
    mUnk218 = 400.0f;
    mUnk21C = 150.0f;
    mUnk220 = 2;
    mDof.mWidth = GraphicsDevice::GetInstance()->GetWidth() / 2;
    mDof.mHeight = GraphicsDevice::GetInstance()->GetHeight() / 2;

    mFolder = mUnk000.CreateFolder("Render");
    MindowsFolder* debugFolder = mFolder->AddFolder("Debug");
    MindowsFolder* filterFolder = debugFolder->AddFolder("VFilter");
    debugFolder->AddBool("ScreenShot", &mScreenShot, 0, 0);
    debugFolder->AddBool("Fps15", &mUnk414, 0, 0);
    debugFolder->AddInt("CacheMode", &mCacheMode, 0, 2, 1, 0, 0);
    debugFolder->AddInt("Gamma", &mUnk030, 0, 2, 1, 0, 0);
    debugFolder->AddInt("Gamma", &mUnk034, 1, 30, 1, 0, 0);
    debugFolder->AddFloat("Camera Near", &mCameraNearClip, 1.0f, 10000.0f, 1.0f, 0, 0);
    debugFolder->AddFloat("Camera Far", &mCameraFarClip, 1.0f, 10000.0f, 1.0f, 0, 0);
    debugFolder->AddBool("Deferred", &mUnk398, 0, 0);
    debugFolder->AddBool("DeferredSort", &mUnk39C, 0, 0);
    debugFolder->AddBool("Material Delta", &mMaterialDelta, 0, 0);
    mUnk3AC = 1;
    mVerticalFilter[0] = 8;
    mVerticalFilter[1] = 8;
    mVerticalFilter[2] = 10;
    mVerticalFilter[3] = 12;
    mVerticalFilter[4] = 10;
    mVerticalFilter[5] = 8;
    mVerticalFilter[6] = 8;
    mVerticalFilterSum = 64;
    filterFolder->AddBool("Filter", &mUnk3AC, 0, 0);
    filterFolder->AddInt("-3", &mVerticalFilter[0], 0, 63, 1, 0, 0);
    filterFolder->AddInt("-2", &mVerticalFilter[1], 0, 63, 1, 0, 0);
    filterFolder->AddInt("-1", &mVerticalFilter[2], 0, 63, 1, 0, 0);
    filterFolder->AddInt(" 0", &mVerticalFilter[3], 0, 63, 1, 0, 0);
    filterFolder->AddInt(" 1", &mVerticalFilter[4], 0, 63, 1, 0, 0);
    filterFolder->AddInt(" 2", &mVerticalFilter[5], 0, 63, 1, 0, 0);
    filterFolder->AddInt(" 3", &mVerticalFilter[6], 0, 63, 1, 0, 0);
    filterFolder->AddInt("SUM", &mVerticalFilterSum, 0, 999, 1, 0, 0);
    debugFolder->AddBool("View Reflection", &mViewReflection, 0, 0);
    debugFolder->AddBool("View Mask", &mViewMask, 0, 0);
    debugFolder->AddBool("View Mask Full", &mViewMaskFull, 0, 0);
    debugFolder->AddBool("Disable LightMap", &mDisableLightMap, 0, 0);
    debugFolder->AddBool("Disable Fog", &mUnk02C, 0, 0);
    debugFolder->AddBool("Simple Shaders", &mUnk050, 0, 0);
    debugFolder->AddBool("Delta Shader", &mDeltaShader, 0, 0);
    debugFolder->AddBool("DrawLight", &mUnk004, 0, 0);
    debugFolder->AddBool("Force Lighting Off", &mForceLightingOff, 0, 0);
    debugFolder->AddBool("UnuseModelFrustum", &mUnuseModelFrustum, 0, 0);
    debugFolder->AddBool("Show GPU Info", &mShowGpuInfo, 0, 0);
    debugFolder->AddInt("GPU Info Depth", &mGpuInfoDepth, 0, 10, 1, 0, 0);
    debugFolder->AddBool("DrawModelBone", &mUnk00C, 0, 0);
    debugFolder->AddBool("DrawModelBounding", &mUnk010, 0, 0);
    debugFolder->AddBool("ModelDrawOff", &mUnk014, 0, 0);
    debugFolder->AddBool("DrawSafeArea", &mUnk018, 0, 0);
    debugFolder->AddBool("Draw4:3Area", &mUnk01C, 0, 0);
    debugFolder->AddBool("Wireframe", &mWireframe, 0, 0);
    debugFolder->AddFloat("FrameSpeed", &mFrameStep, 0.1f, 100.0f, 0.1f, 0, 0);

    MindowsFolder* effectFolder = mFolder->AddFolder("PostFX");

    MindowsFolder* textureFolder = mFolder->AddFolder("Textures");
    textureFolder->AddBool("Force No Mips", &mForceNoMips, 0, 0);
    textureFolder->AddBool("Show Mips", &mShowMips, 0, 0);
    textureFolder->AddInt("Aniso", &mTexAnisotropy, 0, 3, 1, 0, 0);
    textureFolder->AddBool("Edge Filter", &mTexEdgeLod, 0, 0);
    textureFolder->AddFloat("Mip Bias", &mTexLodBias, -10.0f, 10.0f, 0.01f, 0, 0);

    MindowsFolder* lodFolder = mFolder->AddFolder("LOD");
    lodFolder->AddFloat("Distance 1", &mLodDistance[0], -1000.0f, 1000.0f, 0.5f, 0, 0);
    lodFolder->AddFloat("Distance 2", &mLodDistance[1], -1000.0f, 1000.0f, 0.5f, 0, 0);
    lodFolder->AddFloat("Distance 3", &mLodDistance[2], -1000.0f, 1000.0f, 0.5f, 0, 0);
    lodFolder->AddFloat("No Motion", &mUnk218, -1000.0f, 1000.0f, 0.5f, 0, 0);
    lodFolder->AddFloat("Half Motion", &mUnk21C, -1000.0f, 1000.0f, 0.5f, 0, 0);
    lodFolder->AddInt("Half Rate", &mUnk220, 1, 1000, 1, 0, 0);
    lodFolder->AddFloat("Shader Dist", &mShaderDist, -1000.0f, 1000.0f, 0.5f, 0, 0);
    lodFolder->AddInt("Shader Bias", &mShaderBias, -10, 10, 1, 0, 0);
    lodFolder->AddFloat("Node Area", &mNodeArea, 0.0f, 10000.0f, 1.0f, 0, 0);
    lodFolder->AddBool("Node Debug", &mNodeDebug, 0, 0);

    MindowsFolder* occlusionFolder = mFolder->AddFolder("Occlusion");
    occlusionFolder->AddBool("Enabled", &mUnk1D0, 0, 0);
    occlusionFolder->AddBool("Enabled AABB", &mOcclusionAabb, 0, 0);
    occlusionFolder->AddFloat("ZBias", &mOcclusionZBias, -1000.0f, 1000.0f, 0.01f, 0, 0);
    occlusionFolder->AddBool("Debug Enabled", &mOcclusionDebug, 0, 0);
    occlusionFolder->AddBool("Debug Enabled 3D", &mOcclusionDebug3D, 0, 0);
    occlusionFolder->AddBool("Debug Model", &mOcclusionDebugModel, 0, 0);
    occlusionFolder->AddVector3("Scale", &mOcclusionScale, 0.0f, 10.0f, 0.001f, 0, 0);
    occlusionFolder->AddFloat("Model Area", &mOcclusionModelArea, 0.0f, 10000.0f, 5.0f, 0, 0);
    occlusionFolder->AddFloat("Cull Dist", &mUnk1EC, 0.0f, 10000.0f, 5.0f, 0, 0);
    occlusionFolder->AddFloat("Cull Area", &mUnk1F0, 0.0f, 10000.0f, 5.0f, 0, 0);

    MindowsFolder* colorMatrixFolder = effectFolder->AddFolder("ColorMatrix");
    mColorMatrix.AddParams(colorMatrixFolder);

    MindowsFolder* gammaFolder = effectFolder->AddFolder("Gamma");
    gammaFolder->AddBool("Enabled", &mGamma.mEnabled, 0, 0);
    gammaFolder->AddBool("Debug", &mGamma.mUnk00, 0, 0);
    gammaFolder->AddFloat("Priority", &mGamma.mUnk08, -10000.0f, 10000.0f, 0.01f, 0, 0);
    gammaFolder->AddFloat("LUT Scale", &mGamma.mUnk2C, -10000.0f, 10000.0f, 0.01f, 0, 0);
    gammaFolder->AddFloat("Gamma Scale", &mGamma.mUnk30, -10000.0f, 10000.0f, 0.01f, 0, 0);
    for (int i = 0; i < 8; i++) {
        char name[256];
        sprintf(name, "Gamma %d", i);
        gammaFolder->AddFloat(name, &mGamma.mUnk0C[i], -10.0f, 10.0f, 0.01f, 0, 0);
    }

    MindowsFolder* godRayFolder = effectFolder->AddFolder("GodRay");
    mGodRay.AddParams(godRayFolder);

    MindowsFolder* bloomFolder = effectFolder->AddFolder("Bloom");
    bloomFolder->AddBool("*Bloom Enabled", &mBloom.mEnabled, 0, 0);
    bloomFolder->AddBool("Bloom Debug", &mBloom.mDebug, 0, 0);
    bloomFolder->AddColorRGBA("*Color 1", &mBloom.mColor[0], 0.0f, 1.0f, 0.01f, 0, 0);
    bloomFolder->AddColorRGBA("*Color 2", &mBloom.mColor[1], 0.0f, 1.0f, 0.01f, 0, 0);
    bloomFolder->AddColorRGBA("*Color 3", &mBloom.mColor[2], 0.0f, 1.0f, 0.01f, 0, 0);
    bloomFolder->AddInt("*Bias 1", &mBloom.mBias[0], 0, 2, 1, 0, 0);
    bloomFolder->AddInt("*Bias 2", &mBloom.mBias[1], 0, 2, 1, 0, 0);
    bloomFolder->AddInt("*Bias 3", &mBloom.mBias[2], 0, 2, 1, 0, 0);
    bloomFolder->AddInt("*Scale 1", &mBloom.mScale[0], 0, 3, 1, 0, 0);
    bloomFolder->AddInt("*Scale 2", &mBloom.mScale[1], 0, 3, 1, 0, 0);
    bloomFolder->AddInt("*Scale 3", &mBloom.mScale[2], 0, 3, 1, 0, 0);
    bloomFolder->AddFloat("*Blur Width", &mBloom.mBlurWidth, 0.0f, 10.0f, 0.1f, 0, 0);
    bloomFolder->AddFloat("*Blur Height", &mBloom.mBlurHeight, 0.0f, 10.0f, 0.1f, 0, 0);
    bloomFolder->AddInt("BloomSize", &mBloom.mSize, 1, 8, 1, 0, 0);
    bloomFolder->AddInt("Strength", &mBloom.mStrength, 0, 128, 1, 0, 0);
    bloomFolder->AddFloat("Strength Scale", &mBloom.mStrengthScale, 0.0f, 1.0f, 0.02f, 0, 0);
    bloomFolder->AddInt("Dark Steps", &mBloom.mDarkSteps, 0, 64, 1, 0, 0);
    bloomFolder->AddRadian("Blur Angle", &mBloom.mBlurAngle, -180.0f, 180.0f, 2.0f, 0, 0);
    bloomFolder->AddFloat("Kernel0", &mBloom.mKernel[0], 0.0f, 100.0f, 0.1f, 0, 0);
    bloomFolder->AddFloat("Kernel1", &mBloom.mKernel[1], 0.0f, 100.0f, 0.1f, 0, 0);
    bloomFolder->AddFloat("Kernel2", &mBloom.mKernel[2], 0.0f, 100.0f, 0.1f, 0, 0);
    bloomFolder->AddFloat("Kernel3", &mBloom.mKernel[3], 0.0f, 100.0f, 0.1f, 0, 0);
    bloomFolder->AddFloat("Kernel4", &mBloom.mKernel[4], 0.0f, 100.0f, 0.1f, 0, 0);

    MindowsFolder* dofFolder = effectFolder->AddFolder("DoF");
    dofFolder->AddBool("*Dof Enabled", &mDof.mEnabled, 0, 0);
    dofFolder->AddBool("Dof Debug", &mDof.mUnk04, 0, 0);
    dofFolder->AddBool("Dof View", &mDof.mUnk08, 0, 0);
    dofFolder->AddBool("Clear Far", &mDof.mClearFar, 0, 0);
    dofFolder->AddFloat("*Dof Start", &mDof.mUnk10, 0.0f, 100000.0f, 1.0f, 0, 0);
    dofFolder->AddFloat("*Dof End", &mDof.mUnk14, 0.0f, 100000.0f, 1.0f, 0, 0);
    dofFolder->AddFloat("*Dof Near Start", &mDof.mUnk18, 0.0f, 100000.0f, 1.0f, 0, 0);
    dofFolder->AddFloat("*Dof Near End", &mDof.mUnk1C, 0.0f, 100000.0f, 1.0f, 0, 0);
    dofFolder->AddInt("*Width", &mDof.mWidth, 16, 320, 16, 0, 0);
    dofFolder->AddInt("*Height", &mDof.mHeight, 16, GraphicsDevice::GetInstance()->GetHeight() / 2, 16, 0, 0);
    dofFolder->AddFloat("Blur Width", &mDof.mUnk28, 0.0f, 10.0f, 0.1f, 0, 0);
    dofFolder->AddFloat("Blur Height", &mDof.mUnk2C, 0.0f, 10.0f, 0.1f, 0, 0);

    MindowsFolder* motionBlurFolder = effectFolder->AddFolder("MotionBlur");
    motionBlurFolder->AddBool("Enabled", &mMotionBlur.mUnk00, 0, 0);
    motionBlurFolder->AddBool("Debug", &mMotionBlur.mUnk04, 0, 0);
    motionBlurFolder->AddBool("Frozen", &mMotionBlur.mUnk08, 0, 0);
    motionBlurFolder->AddFloat("Scale", &mMotionBlur.mUnk0C, 0.0f, 100.0f, 0.1f, 0, 0);
    motionBlurFolder->AddFloat("Shift", &mMotionBlur.mUnk10, 0.0f, 100.0f, 0.1f, 0, 0);
    motionBlurFolder->AddBool("StartBlend", &mMotionBlur.mUnk14, 0, 0);
    motionBlurFolder->AddBool("EndBlend", &mMotionBlur.mUnk18, 0, 0);
    motionBlurFolder->AddFloat("StartBlendSpeed", &mMotionBlur.mUnk1C, 0.0f, 100.0f, 0.01f, 0, 0);
    motionBlurFolder->AddFloat("EndBlendSpeed", &mMotionBlur.mUnk20, 0.0f, 100.0f, 0.01f, 0, 0);

    MindowsFolder* damageFolder = effectFolder->AddFolder("Damage");
    damageFolder->AddBool("Enabled", &mUnk374.mEnabled, 0, 0);
    damageFolder->AddBool("Debug", &mUnk374.mUnk04, 0, 0);
    damageFolder->AddRadian("Angle", &mUnk374.mAngle, -360.0f, 360.0f, 0.05f, 0, 0);
    damageFolder->AddFloat("Scale", &mUnk374.mScale, -180.0f, 180.0f, 0.05f, 0, 0);
    damageFolder->AddFloat("Zoom", &mUnk374.mZoom, -0.9999999f, 100.0f, 0.05f, 0, 0);
    damageFolder->AddColorRGBA("Color", &mUnk374.mColor, 0.0f, 4.0f, 0.01f, 0, 0);

    MindowsFolder* rainFolder = effectFolder->AddFolder("Rain");
    mRain.AddParams(rainFolder);

    MindowsFolder* hazeFolder = effectFolder->AddFolder("Haze");
    mHaze.AddParams(hazeFolder);

    MindowsFolder* shadowFolder = mFolder->AddFolder("Shadow");
    shadowFolder->AddBool("Shadow LOD", &mUnk410, 0, 0);
    mShadow.AddParams(shadowFolder);
    shadowFolder->AddBool("Shadow Debug", &mShadowDebug, 0, 0);
    shadowFolder->AddBool("No Depth", &mUnk134, 0, 0);
    shadowFolder->AddBool("Force depth", &mForceDepth, 0, 0);
    shadowFolder->AddBool("Force project", &mForceProject, 0, 0);
    shadowFolder->AddBool("Simple project", &mSimpleProject, 0, 0);
    shadowFolder->AddFloat("AABB bias", &mAabbBias, 0.0f, 10000.0f, 0.01f, 0, 0);
    shadowFolder->AddBool("Shadow Clamp", &mShadowClamp, 0, 0);
    shadowFolder->AddFloat("Clamp", &mClamp, 1.0f, 1000.0f, 1.0f, 0, 0);
    shadowFolder->AddInt("Lod Bias", &mUnk178, 0, 5, 1, 0, 0);
    shadowFolder->AddBool("Caster AABB", &mCasterAabb, 0, 0);
    shadowFolder->AddBool("Generate Frustum", &mGenerateFrustum, 0, 0);
    shadowFolder->AddBool("Enable Coverage", &mUnk144, 0, 0);
    shadowFolder->AddBool("Debug Coverage", &mDebugCoverage, 0, 0);
    shadowFolder->AddBool("Force Coverage", &mForceCoverage, 0, 0);
    shadowFolder->AddBool("Cull shadow shaders", &mCullShadowShaders, 0, 0);
    shadowFolder->AddInt("Map Width", &mMapWidth, 16, 640, 16, 0, 0);
    shadowFolder->AddInt("Map Height", &mMapHeight, 16, 528, 16, 0, 0);
    shadowFolder->AddFloat("Min X", &mMinX, -5000.0f, 5000.0f, 10.0f, 0, 0);
    shadowFolder->AddFloat("Max X", &mMaxX, -5000.0f, 5000.0f, 10.0f, 0, 0);
    shadowFolder->AddFloat("Min Y", &mMinY, -5000.0f, 5000.0f, 10.0f, 0, 0);
    shadowFolder->AddFloat("Max Y", &mMaxY, -5000.0f, 5000.0f, 10.0f, 0, 0);
    shadowFolder->AddFloat("Min Z", &mMinZ, -5000.0f, 5000.0f, 10.0f, 0, 0);
    shadowFolder->AddFloat("Max Z", &mMaxZ, -5000.0f, 5000.0f, 10.0f, 0, 0);
    shadowFolder->AddBool("Use Depth Map", &mUseDepthMap, 0, 0);
    shadowFolder->AddBool("Self Shadow", &mSelfShadow, 0, 0);
    shadowFolder->AddInt("Bias", &mUnk154, -30000, 30000, 8, 0, 0);

    MindowsFolder* weatherFolder = mFolder->AddFolder("Weather");
    weatherFolder->AddBool("Clouds Enabled", &mCloudsEnabled, 0, 0);
    weatherFolder->AddFloat("Cloud Size", &mCloudSize, 1.0f, 100000.0f, 1.0f, 0, 0);
    weatherFolder->AddFloat("Cloud Speed X", &mCloudSpeedX, -10000.0f, 10000.0f, 1.0f, 0, 0);
    weatherFolder->AddFloat("Cloud Speed Y", &mCloudSpeedY, -10000.0f, 10000.0f, 1.0f, 0, 0);
    mFolder->AddColorRGB("ClearColor", &mClearColor, 0.0f, 1.0f, 0.01f, 0, 0);

    MindowsFolder* blur2DFolder = mFolder->AddFolder("2DBlur");
    blur2DFolder->AddFloat("Blur Width", &m2DBlurWidth, 0.0f, 10.0f, 0.1f, 0, 0);
    blur2DFolder->AddFloat("Blur Height", &m2DBlurHeight, 0.0f, 10.0f, 0.1f, 0, 0);
    blur2DFolder->AddRadian("Blur Angle", &m2DBlurAngle, -180.0f, 180.0f, 2.0f, 0, 0);
}

void RenderConfig::GodRay::AddParams(MindowsFolder* folder) {
    folder->AddBool("*Enabled", &mEnabled, 0, 0);
    folder->AddBool("Debug", &mUnk04, 0, 0);
    folder->AddInt("*Mode", &mUnk18, 0, 2, 1, 0, 0);
    folder->AddBool("*Directional", &mUnk10, 0, 0);
    folder->AddVector3("*Position", &mUnk38, -10000.0f, 10000.0f, 0.01f, 0, 0);
    folder->AddColorRGBA("*Color", &mColor, 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddFloat("*BlurWidth", &mUnk1C, -100.0f, 100.0f, 0.01f, 0, 0);
    folder->AddFloat("*BlurHeight", &mUnk20, -100.0f, 100.0f, 0.01f, 0, 0);
    folder->AddBool("Use Color", &mUnk14, 0, 0);
    folder->AddFloat("Radius", &mUnk44, 0.0f, 1000.0f, 0.01f, 0, 0);
    folder->AddFloat("RadialScale", &mUnk24, -100.0f, 100.0f, 0.01f, 0, 0);
    folder->AddInt("Iterations", &mUnk0C, 0, 64, 1, 0, 0);
}

void RenderConfig::GodRay::fn_800BB6C0(CsvTab& csv) {
    mEnabled = strcmp(csv.GetNextCell(), "ON") == 0;
    if (mEnabled != 0) {
        const char* cell = csv.GetNextCell();
        do {
            if (strcmp("COLOR", cell) == 0) {
                mColor.r = atof(csv.GetNextCell());
                mColor.g = atof(csv.GetNextCell());
                mColor.b = atof(csv.GetNextCell());
            } else if (strcmp("POS", cell) == 0) {
                mUnk10 = 0;
                mUnk38.x = atof(csv.GetNextCell());
                mUnk38.y = atof(csv.GetNextCell());
                mUnk38.z = atof(csv.GetNextCell());
            } else if (strcmp("DIR", cell) == 0) {
                mUnk10 = 1;
                mUnk38.x = atof(csv.GetNextCell());
                mUnk38.y = atof(csv.GetNextCell());
                mUnk38.z = atof(csv.GetNextCell());
            } else if (strcmp("SIZE", cell) == 0) {
                mUnk1C = atof(csv.GetNextCell());
                mUnk20 = atof(csv.GetNextCell());
            } else if (strcmp("MODE", cell) == 0) {
                cell = csv.GetNextCell();
                if (strcmp("POINT", cell) == 0) {
                    mUnk18 = 0;
                } else if (strcmp("DIRECTION", cell) == 0) {
                    mUnk18 = 1;
                } else if (strcmp("CAMERA", cell) == 0) {
                    mUnk18 = 2;
                }
            } else {
                cell = csv.GetNextCell();
            }
        } while (strcmp("", cell) != 0);
    }
}

void RenderConfig::Rain::AddParams(MindowsFolder* folder) {
    folder->AddBool("Enabled", &mUnk00, 0, 0);
    folder->AddBool("Debug", &mUnk04, 0, 0);
    folder->AddFloat("Rate", &mUnk0C, 0.0f, 10.0f, 0.01f, 0, 0);
    folder->AddFloat("Warp", &mUnk08, -100.0f, 100.0f, 0.01f, 0, 0);
}

void RenderConfig::Rain::fn_800BB994(CsvTab& csv) {
    mUnk00 = strcmp(csv.GetNextCell(), "ON") == 0;
    if (mUnk00 != 0) {
        const char* cell = csv.GetNextCell();
        do {
            if (strcmp("WARP", cell) == 0) {
                mUnk08 = atof(csv.GetNextCell());
            } else if (strcmp("RATE", cell) == 0) {
                mUnk0C = atof(csv.GetNextCell());
            } else {
                cell = csv.GetNextCell();
            }
        } while (strcmp("", cell) != 0);
    }
}

void RenderConfig::Haze::AddParams(MindowsFolder* folder) {
    folder->AddBool("Enabled", &mEnabled, 0, 0);
    folder->AddBool("Debug", &mDebug, 0, 0);
    folder->AddFloat("Warp", &mWarp, -100.0f, 100.0f, 0.01f, 0, 0);
    folder->AddVector2("Scale", &mScale, 0.0f, 100.0f, 0.01f, 0, 0);
    folder->AddVector2("Scroll", &mScroll, 0.0f, 100.0f, 0.001f, 0, 0);
    folder->AddVector2("Position", &mPosition, 0.0f, 640.0f, 0.001f, 0, 0);
    folder->AddVector2("Size", &mSize, 1.0f, 640.0f, 0.001f, 0, 0);
    folder->AddVector4("Fade", &mFade, 0.0f, 1.0f, 0.001f, 0, 0);
}

void RenderConfig::Haze::fn_800BBBB0(CsvTab& csv) {
    mEnabled = strcmp(csv.GetNextCell(), "ON") == 0;
    if (mEnabled != 0) {
        const char* cell = csv.GetNextCell();
        do {
            if (strcmp("WARP", cell) == 0) {
                mWarp = atof(csv.GetNextCell());
            } else if (strcmp("SCALE", cell) == 0) {
                mScale.x = atof(csv.GetNextCell());
                mScale.y = atof(csv.GetNextCell());
            } else if (strcmp("SCROLL", cell) == 0) {
                mScroll.x = atof(csv.GetNextCell());
                mScroll.y = atof(csv.GetNextCell());
            } else if (strcmp("POS", cell) == 0) {
                mPosition.x = atof(csv.GetNextCell());
                mPosition.y = atof(csv.GetNextCell());
            } else if (strcmp("SIZE", cell) == 0) {
                mSize.x = atof(csv.GetNextCell());
                mSize.y = atof(csv.GetNextCell());
            } else if (strcmp("FADE", cell) == 0) {
                mFade.x = atof(csv.GetNextCell());
                mFade.y = atof(csv.GetNextCell());
                mFade.z = atof(csv.GetNextCell());
                mFade.w = atof(csv.GetNextCell());
            } else {
                cell = csv.GetNextCell();
            }
        } while (strcmp("", cell) != 0);
    }
}

void RenderConfig::ShadowParam::fn_800BBD90(CsvTab& csv) {
    if (strcmp(csv.GetNextCell(), "ON") == 0) {
        mEnabled = 1;
        mUnk08 = atof(csv.GetNextCell());
        float r = atof(csv.GetNextCell());
        float g = atof(csv.GetNextCell());
        float b = atof(csv.GetNextCell());
        mColor = Color(r, g, b, 1.0f);
        float x = atof(csv.GetNextCell());
        float y = atof(csv.GetNextCell());
        float z = atof(csv.GetNextCell());
        mDirection = Vector3(x, y, z);
        if (strcmp(csv.GetNextCell(), "ADD") == 0) {
            mUnk04 = 1;
        }
    } else {
        mEnabled = 0;
    }
}

void RenderConfig::ShadowParam::AddParams(MindowsFolder* folder) {
    folder->AddBool("Shadow Enabled", &mEnabled, 0, 0);
    folder->AddVector3("Direction", &mDirection, -1.0f, 1.0f, 0.01f, 0, 0);
    folder->AddFloat("Cull Distance", &mUnk08, 0.0f, 5000.0f, 10.0f, 0, 0);
    folder->AddColorRGBA("Color", &mColor, 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddInt("Mode", &mUnk04, 0, 1, 1, 0, 0);
}

void RenderConfig::ColorMatrix::fn_800BBFE8(CsvTab& csv) {
    mEnabled = strcmp(csv.GetNextCell(), "ON") == 0;
    mRow[0].x = atof(csv.GetNextCell());
    mRow[0].y = atof(csv.GetNextCell());
    mRow[0].z = atof(csv.GetNextCell());
    mRow[0].w = atof(csv.GetNextCell());
    mRow[1].x = atof(csv.GetNextCell());
    mRow[1].y = atof(csv.GetNextCell());
    mRow[1].z = atof(csv.GetNextCell());
    mRow[1].w = atof(csv.GetNextCell());
    mRow[2].x = atof(csv.GetNextCell());
    mRow[2].y = atof(csv.GetNextCell());
    mRow[2].z = atof(csv.GetNextCell());
    mRow[2].w = atof(csv.GetNextCell());
    mRow[3].x = atof(csv.GetNextCell());
    mRow[3].y = atof(csv.GetNextCell());
    mRow[3].z = atof(csv.GetNextCell());
    mRow[3].w = atof(csv.GetNextCell());
    mUnk48 = strcmp(csv.GetNextCell(), "ON") == 0;
    if (mUnk48 != 0) {
        mEnabled = 1;
    }
    mUnk4C = atof(csv.GetNextCell());
    // The last number is read but not used.
    atoi(csv.GetNextCell());
    mUnk44 = 0;
}

void RenderConfig::ColorMatrix::AddParams(MindowsFolder* folder) {
    folder->AddBool("Enabled", &mEnabled, 0, 0);
    folder->AddInt("Priority", &mUnk44, -10, 10, 1, 0, 0);
    folder->AddVector4("Row 0", &mRow[0], 0.0f, 4.0f, 0.01f, 0, 0);
    folder->AddVector4("Row 1", &mRow[1], 0.0f, 4.0f, 0.01f, 0, 0);
    folder->AddVector4("Row 2", &mRow[2], 0.0f, 4.0f, 0.01f, 0, 0);
    folder->AddVector4("Row 3", &mRow[3], -0.5f, 0.5f, 0.01f, 0, 0);
    folder->AddBool("MonoEnable", &mUnk48, 0, 0);
    folder->AddFloat("MonoRate", &mUnk4C, 0.0f, 4.0f, 0.01f, 0, 0);
}

RenderConfig::GammaSettings::GammaSettings() : mUnk00(0), mEnabled(0), mUnk08(0.0f), mUnk2C(0.08f), mUnk30(1.0f) {
    for (int i = 0; i < 8; i++) {
        mUnk0C[i] = 1.0f;
    }
}

void RenderConfig::GammaSettings::fn_800BC328(CsvTab& csv) {
    mEnabled = strcmp(csv.GetNextCell(), "ON") == 0;
    if (mEnabled != 0) {
        const char* cell = csv.GetNextCell();
        do {
            if (strcmp("LUT", cell) == 0) {
                mUnk2C = atof(csv.GetNextCell());
            } else if (strcmp("PRIORITY", cell) == 0) {
                mUnk08 = atof(csv.GetNextCell());
            } else if (strcmp("GAMMA", cell) == 0) {
                for (int i = 0; i < 8; i++) {
                    mUnk0C[i] = atof(csv.GetNextCell());
                }
            } else {
                cell = csv.GetNextCell();
            }
        } while (strcmp("", cell) != 0);
    }
}

}  // namespace atn
