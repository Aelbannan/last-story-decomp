#include "atn/PBoneBasic.h"
#include "atn/PBoneOutForce.h"

namespace atn {

PBoneBasic::~PBoneBasic() {}

void PBoneBasic::SetForce(const Vector3& force) {}

void PBoneBasic::SetMindows(MindowsFolder* folder) {
    MindowsFolder* bone = folder->AddFolder(mName.c_str());
    bone->AddBool("Enable", &mEnabled, 0, 0);
    bone->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    MindowsFolder* limit = bone->AddFolder("Y LIMIT");
    limit->AddRadian("MIN", &mMinAngle.y, -180.0f, 180.0f, 2.0f, 0, 0);
    limit->AddRadian("MAX", &mMaxAngle.y, -180.0f, 180.0f, 2.0f, 0, 0);
    limit = bone->AddFolder("Z LIMIT");
    limit->AddRadian("MIN", &mMinAngle.z, -180.0f, 180.0f, 2.0f, 0, 0);
    limit->AddRadian("MAX", &mMaxAngle.z, -180.0f, 180.0f, 2.0f, 0, 0);
    bone->AddFloat("WAIT", &mWeight, -10.0f, 10.0f, 0.01f, 0, 0);
}

PBoneOutForce::~PBoneOutForce() {}

void PBoneOutForce::SetForce(const Vector3& force) {
    if (mEnabled != 0) {
        mForce = force;
    }
}

const char* PBoneBasic::GetName() {
    return mName.c_str();
}

int PBoneBasic::IsEnabled() {
    return mEnabled;
}

void PBoneBasic::SetEnabled(int enabled) {
    mEnabled = enabled;
}

}  // namespace atn
