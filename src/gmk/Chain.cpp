#include "gmk/Chain.h"
#include "CharaTask.h"
#include "Config.h"
#include "EnemyManager.h"
#include "MemoryTag.h"
#include "NpcManager.h"
#include "PlayerManager.h"
#include "atn/MatrixUtil.h"
#include "atn/Quaternion.h"
#include "atn/RenderManager.h"
#include "std/vector.h"

#include <math.h>
#include <stdio.h>

namespace gmk {

// The name is descriptive.
static const char* sNodeNames[] = {
    "const_foot_l",
    "const_foot_r",
    "left_chainpoint",
    "right_chainpoint",
    "leftfoot",
    "rightfoot",
    "leftshoulder",
    "rightshoulder",
};

Chain* Chain::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        new (MEMORY_TAG_12, "", "", 0) Chain(parent, point);
    }
    return 0;
}

Chain::Chain(atn::Task* parent, const gs::GimmickPoint* point)
    : GimmickCommon(parent, point->mGimmickId, point->mNo),
      mPoint(point),
      mModel(1),
      mUnk30C(0),
      mNodes(0),
      mUnk330(0),
      mUnk340(0.97999996f) {  // not 0.98f, the expression is unknown
    mState = 0;
    mLoadState = 1;
    mPosition = point->mPosition;
    mRotation = atn::Vector3(0.0f, point->mRotationY, 0.0f);
    mScale = atn::Vector3(1.0f, 1.0f, 1.0f);
    mModel.LoadRequest("it087_00.model", 0);
    mModel.mUnk0AC = 5.0f;
}

Chain::~Chain() {}

bool Chain::Query() {
    if (CheckCommonState() == 0 && !mModel.IsLoading()) {
        mState = 1;
        return true;
    }
    return false;
}

void Chain::fn_8043B9E0() {
    mModel.fn_80316E38(atn::TransMatrix(mPosition.x, mPosition.y - 1.4f, mPosition.z));
    mModel.CalcMatrixStack(0, 0);

    Node node;
    std::vector<Node> nodes;
    for (int i = 0; i < 10; i++) {
        char name[32];
        sprintf(name, "joint%d", i + 1);
        int nodeNo = mModel.GetNodeNoByName(name, 0);
        if (nodeNo >= 0) {
            node.mUnk00 = nodeNo;
            node.mUnk1C = *mModel.GetNodeMatrix(nodeNo);
            nodes.push_back(node);
        }
    }

    mNodeNum = nodes.size();
    if (mNodeNum > 0) {
        mNodes.reset(new (MEMORY_TAG_3, "", "", 0) Node[mNodeNum]);
        for (int i = 0; i < mNodeNum; i++) {
            mNodes[i].mUnk00 = nodes[i].mUnk00;
            mNodes[i].mUnk1C = nodes[i].mUnk1C;
            mNodes[i].mUnk04 = mNodes[i].mUnk1C.GetTranslation();
            if (i < mNodeNum - 1) {
                atn::Vector3 diff = nodes[i + 1].mUnk1C.GetTranslation() - nodes[i].mUnk1C.GetTranslation();
                mNodes[i].mUnk58 = diff.fn_8000D3A4();
            } else {
                mNodes[i].mUnk58 = 0.0f;
            }
            mNodes[i].mUnk10 = mNodes[i].mUnk04;
            mUnk338 += mNodes[i].mUnk58;
        }
        mUnk330.reset(new (MEMORY_TAG_3, "", "", 0) Node[mNodeNum]);
        for (int i = 0; i < mNodeNum; i++) {
            mUnk330[i] = mNodes[i];
        }
    }
}

Chain::Node::Node() {
    mUnk00 = 0;
    mUnk04.Set(0.0f, 0.0f, 0.0f);
    mUnk10.Set(0.0f, 0.0f, 0.0f);
    mUnk4C.Set(0.0f, 0.0f, 0.0f);
}

void Chain::LoopExecute() {
    if ((atn::RenderManager::instance_->GetCamera().GetPosition() - mPosition).GetSquareLength() > 300.0f * 300.0f) {
        return;
    }

    if (mUnk30C == 0) {
        if (mPoint->mIntParams[0] == 0) {
            mUnk30C = PlayerManager::instance_->GetCharaTop();
        } else if (mPoint->mIntParams[0] == 1) {
            mUnk30C = NpcManager::instance_->FindByField58(mPoint->mIntParams[1]);
        } else if (mPoint->mIntParams[0] == 2) {
            mUnk30C = EnemyManager::instance_->FindByField58(mPoint->mIntParams[1]);
        } else if (mPoint->mIntParams[0] == 3) {
            mUnk30C = PlayerManager::instance_->FindByField58(mPoint->mIntParams[1]);
        }

        if (mUnk30C == 0 || !mUnk30C->IsQueriedTask() || mUnk30C->IsFreezeTask()) {
            mUnk30C = 0;
            return;
        }

        mUnk310 = mUnk30C->GetModel()->GetNodeNoByName(sNodeNames[mPoint->mIntParams[2]], 0);
        fn_8043B9E0();
    } else {
        if (mUnk30C->IsFreezeTask()) {
            mUnk30C = 0;
            return;
        }
    }

    fn_8043C508();
}

void Chain::Draw() {
    if (mUnk30C != 0 && Config::instance_->mUnk018 != 0) {
        fn_803ED610(&mModel);
    }
}

void Chain::fn_8043C508() {
    mUnk314 = mPosition;
    atn::Matrix3x4 mtx = *mUnk30C->GetModel()->GetNodeMatrix(mUnk310);
    mtx.Translate(0.75f, 0.0f, -0.85f);
    mUnk320 = mtx.GetTranslation();
    mUnk33C = 1.0f;

    atn::Vector3 pos0;
    pos0 = mPosition;
    mtx.Translate(0.0f, 0.0f, 10.0f);
    atn::Vector3 pos1;
    pos1 = mtx.GetTranslation();
    atn::Vector3 diff;
    diff = pos1 - pos0;
    if (diff.fn_8000D3A4() > 0.00001f) {
        float angle = -atan2f(diff.z, diff.x);
        angle = (float)(M_PI / 2.0) + angle;
        atn::Matrix3x4 modelMtx;
        modelMtx.SetIdentity();
        modelMtx.Translate(mPosition.x, mPosition.y - 1.4f, mPosition.z);
        modelMtx.fn_80149624(angle);
        mModel.fn_80316E38(modelMtx);
        mModel.CalcMatrixStack(0, 0);
        for (int i = 0; i < mNodeNum; i++) {
            mUnk330[i].mUnk1C = *mModel.GetNodeMatrix(mUnk330[i].mUnk00);
            mUnk330[i].mUnk04 = mUnk330[i].mUnk1C.GetTranslation();
        }
    }

    fn_8043CA58();
}

void Chain::fn_8043CA58() {
    int i;
    Node* nodes = new (MEMORY_TAG_3, "", "", 0) Node[mNodeNum];
    for (i = 0; i < mNodeNum; i++) {
        nodes[i] = mNodes[i];
    }

    for (i = 0; i < mNodeNum; i++) {
        mNodes[i].mUnk4C.y -= mUnk340 * mUnk33C;
        nodes[i].mUnk04 += mNodes[i].mUnk4C;
    }

    int loopCount = 20;
    for (int iter = 0; iter < loopCount; iter++) {
        nodes[0].mUnk04 = mUnk314;
        nodes[mNodeNum - 1].mUnk04 = mUnk320;
        for (i = 0; i < mNodeNum - 1; i++) {
            Node* n0 = &nodes[i];
            Node* n1 = &nodes[i + 1];
            atn::Vector3 diff;
            diff = n1->mUnk04 - n0->mUnk04;
            float len = diff.fn_8000D3A4();
            float delta = 0.9f * (n0->mUnk58 * mUnk33C - len);
            diff.fn_800F7FF0();
            diff *= delta;
            n0->mUnk04 -= diff;
            n1->mUnk04 += diff;
            n0->mUnk04.y = MAX(n0->mUnk04.y, mUnk30C->mPosition.y);
            n1->mUnk04.y = MAX(n1->mUnk04.y, mUnk30C->mPosition.y);
        }
    }

    nodes[0].mUnk04 = mUnk314;
    nodes[mNodeNum - 1].mUnk04 = mUnk320;

    for (i = 0; i < mNodeNum; i++) {
        nodes[i].mUnk4C = nodes[i].mUnk04 - mNodes[i].mUnk04;
        mNodes[i].mUnk4C = nodes[i].mUnk4C;
        mNodes[i].mUnk04 += nodes[i].mUnk4C;
    }

    fn_8043CF58();

    for (i = 0; i < mNodeNum; i++) {
        mNodes[i].mUnk4C = mNodes[i].mUnk04 - mNodes[i].mUnk10;
        mNodes[i].mUnk4C *= 0.9f;
        mNodes[i].mUnk10 = mNodes[i].mUnk04;
    }

    delete[] nodes;
}

void Chain::fn_8043CF58() {
    atn::Matrix3x4 mtx;
    for (int i = 0; i < mNodeNum - 1; i++) {
        atn::Vector3 dir;
        dir = mNodes[i + 1].mUnk04 - mNodes[i].mUnk04;
        if (dir.fn_8000D3A4() > 0.00001f) {
            atn::Quaternion qBase;
            atn::Quaternion qResult;
            atn::Quaternion qRot;
            atn::Vector3 curDir;
            curDir = dir;
            atn::Vector3 prevDir;
            if (i == 0) {
                prevDir = mUnk330[i + 1].mUnk04 - mUnk330[i].mUnk04;
            } else {
                prevDir = mNodes[i].mUnk04 - mNodes[i - 1].mUnk04;
            }
            prevDir.fn_800F7FF0();
            curDir.fn_800F7FF0();

            atn::Vector3 axis;
            axis = prevDir.CrossProduct(curDir);
            axis.fn_800F7FF0();

            float dot = prevDir.fn_801A03E8(curDir);
            if (dot > 1.0f) {
                dot = 1.0f;
            } else if (dot < -1.0f) {
                dot = -1.0f;
            }

            if (dot < 1.0f) {
                float angle = acosf(dot);
                mtx.SetIdentity();
                if (i == 0) {
                    mtx = mUnk330[i].mUnk1C;
                } else {
                    mtx = mNodes[i - 1].mUnk1C;
                }
                mtx.fn_8010F668();

                qBase = atn::MatrixToQuaternion(mtx);
                if (axis.fn_8000D3A4() > 0.0f) {
                    qRot = atn::RotQuaternion(axis, angle);
                } else {
                    qRot.x = 0.0f;
                    qRot.y = 0.0f;
                    qRot.z = 0.0f;
                    qRot.w = 1.0f;
                }

                qResult = qBase * qRot;
                mtx = atn::fn_80147A08(qResult);
                mtx.SetTranslation(mNodes[i].mUnk04);
                mNodes[i].mUnk1C = mtx;
            } else {
                if (i != 0) {
                    mNodes[i].mUnk1C = mNodes[i - 1].mUnk1C;
                }
                mNodes[i].mUnk1C.SetTranslation(mNodes[i].mUnk04);
            }
        } else {
            if (i != 0) {
                mNodes[i].mUnk1C = mNodes[i - 1].mUnk1C;
            }
            mNodes[i].mUnk1C.SetTranslation(mNodes[i].mUnk04);
        }
    }

    mNodes[mNodeNum - 1].mUnk1C = mtx;
    mNodes[mNodeNum - 1].mUnk1C.SetTranslation(mNodes[mNodeNum - 1].mUnk04);

    for (int i = 0; i < mNodeNum; i++) {
        *mModel.GetNodeMatrix(mNodes[i].mUnk00) = mNodes[i].mUnk1C;
    }
}

int Chain::ScriptTrigger(ScriptParam* param) {
    if (param != 0) {
        mState = param->mState;
    }
    return 0;
}

void Chain::Slot13(atn::Scene* scene) {
    mModel.SetScene(scene);
}

}  // namespace gmk
