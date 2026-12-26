#include "MapPartsLocatorSet.h"

#include "atn/Crc.h"
#include "atn/MatrixUtil.h"

static int sUnk8087F550;  // number of the next instance

MapLocatorInstance::MapLocatorInstance(const char* name, const atn::Locator& locator)
    : mInstance(atn::ModelInstanceEntry::fn_8009F788(name)) {
    mUnk88_15 = sUnk8087F550++;
    mDrawCount = 0;
    mUnk88_31 = 0;

    atn::Vector3 rotation(atn::math::DegreeToRadian(locator.mRotation.x),
                          atn::math::DegreeToRadian(locator.mRotation.y),
                          atn::math::DegreeToRadian(locator.mRotation.z));
    atn::Matrix3x4 matrix = atn::ScaleMatrix(locator.mScale);
    matrix.fn_801495E8(atn::EulerMatrix(rotation));
    matrix.fn_801495E8(atn::TransMatrix(locator.mPosition));
    mInstance.fn_8009EE30(matrix);
    const atn::LocatorParam* param = locator.mParam;
    mInstance.SetLightMapRect(param->mLightMapOffset, param->mLightMapScale);
    mNameCrc = atn::crc32(locator.mName);
}

MapLocatorInstance::MapLocatorInstance(const char* name, const atn::LocatorEx& locator)
    : mInstance(atn::ModelInstanceEntry::fn_8009F788(name)) {
    mUnk88_15 = sUnk8087F550++;
    mDrawCount = 0;
    mUnk88_31 = 0;

    atn::Vector3 rotation(atn::math::DegreeToRadian(locator.mRotation.x),
                          atn::math::DegreeToRadian(locator.mRotation.y),
                          atn::math::DegreeToRadian(locator.mRotation.z));
    atn::Matrix3x4 matrix = atn::ScaleMatrix(locator.mScale);
    atn::Matrix3x4 shear;
    shear.SetIdentity();
    shear.m[0][1] = locator.mShear.x;
    shear.m[0][2] = locator.mShear.y;
    shear.m[1][2] = locator.mShear.z;
    matrix.fn_801495E8(shear);
    matrix.fn_801495E8(atn::EulerMatrix(rotation));
    matrix.fn_801495E8(atn::TransMatrix(locator.mPosition));
    mInstance.fn_8009EE30(matrix);
    const atn::LocatorParam* param = locator.mParam;
    mInstance.SetLightMapRect(param->mLightMapOffset, param->mLightMapScale);
    mNameCrc = atn::crc32(locator.mName);
}

bool MapLocatorInstance::Query() {
    if (mInstance.mEntry->fn_8009FFCC()) {
        return false;
    }
    mInstance.fn_8009EE30(mInstance.mMtx);
    return true;
}

void MapLocatorInstance::Execute() {
    int count = mUnk88_15 + mDrawCount;
    if (count % 8 == 0) {
        mInstance.fn_8009EB20();
    }
    mDrawCount++;
}

void MapLocatorInstance::Draw(int arg) {
    if (mUnk88_31 == 1) {
        return;
    }
    mInstance.fn_8009E6EC(arg);
}
