#include "CharaFaceControl.h"

#include "atn/Crc.h"
#include "atn/Csv.h"
#include "atn/MatrixUtil.h"
#include "atn/Model.h"
#include "atn/ModelChunk.h"
#include "atn/Motion.h"
#include "atn/MotionBuffer.h"
#include "atn/NodeChunk.h"
#include "atn/Quaternion.h"
#include "atn/RenderConfig.h"
#include "atn/StringUtil.h"
#include "atn/static_vector.h"
#include "boost/bind.hpp"
#include "db/MapTable.h"
#include "std/vector.h"

#include <float.h>
#include <math.h>
#include <string.h>

CharaFaceControl::CharaFaceControl() : mModel(0), mUnk5C(0), mUnk60(-1.0f), mUnk78(0), mUnk7C(1.0f) {}

void CharaFaceControl::Initialize(atn::Model* model) {
    mModel = model;
    mModel->SetMotionBufferCallback(boost::bind(&CharaFaceControl::fn_8011D844, this, _1, _2));
}

void CharaFaceControl::fn_8011D844(atn::MotionBuffer* buffers, int count) {
    fn_8011E200(mMotionSets[mUnk5C == 0], mNodeVariationList[mUnk5C == 0], -1.0f);
    fn_8011E200(mMotionSets[mUnk5C], mNodeVariationList[mUnk5C], -1.0f);
    if (mMotionSets[mUnk5C == 0].IsPlaying() && fabsf(mMotionSets[mUnk5C].mUnk08 - 1.0f) < FLT_EPSILON) {
        mMotionSets[mUnk5C == 0].mUnk1C = false;
    }
    if (mUnk60 >= 0.0f) {
        float rate;
        if (mUnk60 <= mUnk64) {
            rate = mUnk70 * (mUnk60 / mUnk64);
        } else {
            rate = mUnk70 * ((mUnk6C - mUnk60) / mUnk68);
        }
        if (mUnk78 && mUnk60 <= mUnk6C - mUnk68 && mUnk60 >= mUnk64) {
            rate = mUnk70;
        }
        if (rate > 0.0001f) {
            fn_8011E200(mMotionSets[mUnk5C], mNodeVariationList[mUnk5C], rate);
        }
        mUnk60 -= atn::RenderConfig::instance_->GetFrameStep();
    }

    if (mNodeVariationList[mUnk5C == 0].size() == 0 && mNodeVariationList[mUnk5C].size() == 0) {
        return;
    }
    const atn::ModelChunk* chunk = mModel->GetChunk();
    atn::static_vector<atn::ModelNodeVariation, 32> variations;
    for (unsigned int i = 0; i < mNodeVariationList[mUnk5C == 0].size(); i++) {
        atn::ModelNodeVariation variation = mNodeVariationList[mUnk5C == 0][i];
        variation.mTranslation *= mMotionSets[mUnk5C == 0].mUnk08;
        variation.mRotation *= mMotionSets[mUnk5C == 0].mUnk08;
        variation.mScale = Lerp(atn::Vector3(1.0f, 1.0f, 1.0f), variation.mScale, mMotionSets[mUnk5C == 0].mUnk08);
        variations.push_back(variation);
    }
    for (unsigned int i = 0; i < mNodeVariationList[mUnk5C].size(); i++) {
        atn::ModelNodeVariation variation = mNodeVariationList[mUnk5C][i];
        bool found = false;
        for (unsigned int j = 0; j < variations.size(); j++) {
            if (variations[j].mNameCrc == mNodeVariationList[mUnk5C][i].mNameCrc) {
                variation.mTranslation = Lerp(variations[j].mTranslation, variation.mTranslation, mMotionSets[mUnk5C].mUnk08);
                variation.mRotation = Lerp(variations[j].mRotation, variation.mRotation, mMotionSets[mUnk5C].mUnk08);
                variation.mScale = Lerp(variations[j].mScale, variation.mScale, mMotionSets[mUnk5C].mUnk08);
                variations[j] = variation;
                found = true;
                break;
            }
        }
        if (!found) {
            variation.mTranslation *= mMotionSets[mUnk5C].mUnk08;
            variation.mRotation *= mMotionSets[mUnk5C].mUnk08;
            variation.mScale = Lerp(atn::Vector3(1.0f, 1.0f, 1.0f), variation.mScale, mMotionSets[mUnk5C].mUnk08);
            variations.push_back(variation);
        }
    }
    for (int i = 0; i < chunk->mNodeCount; i++) {
        const atn::NodeChunk* node = chunk->mNodes[i];
        int nodeNo = node->mNodeNo;
        for (unsigned int j = 0; j < variations.size(); j++) {
            if (node->mNameCrc == variations[j].mNameCrc) {
                buffers[nodeNo].mFlags = 0;
                CompleteMotionBuffer(&buffers[nodeNo], node);
                buffers[nodeNo].mTranslation += variations[j].mTranslation;
                buffers[nodeNo].mRotation.Rotate(variations[j].mRotation);
                buffers[nodeNo].mScale *= variations[j].mScale;
                break;
            }
        }
    }
}

void CharaFaceControl::fn_8011E200(MotionSet& set, const atn::SimpleVector<atn::ModelNodeVariation>& variations,
                                   float rate) {
    if (!set.IsPlaying()) {
        return;
    }
    bool isBlink = rate >= 0.0f;
    if (!isBlink) {
        set.mUnk08 = MAX(0.0f, MIN(set.mUnk10, set.mUnk08 + set.mUnk0C));
    }
    atn::MotionBuffer* buffers = mModel->mMotionBuffers.GetData();
    atn::MotionBuffer buffer;
    const atn::ModelChunk* chunk = mModel->GetChunk();
    unsigned int head = atn::crc32("head");
    unsigned int neck = atn::crc32("neck");
    unsigned int leftEye = atn::crc32("eye_L");
    unsigned int rightEye = atn::crc32("eye_R");
    unsigned int leftEyelid = atn::crc32("eyelib_L");
    unsigned int rightEyelid = atn::crc32("eyelib_R");
    unsigned int leftLowerEyelid = atn::crc32("lowereyelib_L");
    unsigned int rightLowerEyelid = atn::crc32("lowereyelib_R");
    unsigned int hairBack = atn::crc32("hair_b");
    unsigned int hairBack1 = atn::crc32("hair_b1");
    unsigned int hairBack2 = atn::crc32("hair_b2");
    unsigned int hairBackLong = atn::crc32("hair_b_long");
    unsigned int hairFront = atn::crc32("hair_f");
    unsigned int hairFront1 = atn::crc32("hair_f1");
    unsigned int hairLeft = atn::crc32("hair_l");
    unsigned int hairLeftEnd = atn::crc32("hair_l_end");
    unsigned int hairRight = atn::crc32("hair_r");
    unsigned int hairRightEnd = atn::crc32("hair_r_end");
    for (unsigned int i = 0; i < set.mParts.size(); i++) {
        const MotionPart& part = set.mParts[i];
        // Blinking uses the motion after the one of the expression.
        const atn::Motion* motion = mModel->GetMotion(part.mUnk00 + isBlink);
        if (motion == 0) {
            continue;
        }
        float blend;
        if (rate > 0.0f) {
            blend = rate * part.mUnk04;
        } else {
            blend = set.mUnk08 * part.mUnk04;
        }
        bool isFull = fabsf(blend - 1.0f) < FLT_EPSILON && mUnk7C >= 0.999f;
        for (int j = 0; j < chunk->mNodeCount; j++) {
            const atn::NodeChunk* node = chunk->mNodes[j];
            int nodeNo = node->mNodeNo;
            if (rate > 0.0f && node->mNameCrc != leftEyelid && node->mNameCrc != rightEyelid &&
                node->mNameCrc != leftLowerEyelid && node->mNameCrc != rightLowerEyelid) {
                continue;
            }
            if (!set.mUnk1D && (node->mNameCrc == leftEye || node->mNameCrc == rightEye)) {
                continue;
            }
            if (!set.mUnk1E && (node->mNameCrc == neck || node->mNameCrc == head)) {
                continue;
            }
            if (!set.mUnk1F &&
                (node->mNameCrc == hairBack || node->mNameCrc == hairBack1 || node->mNameCrc == hairBack2 ||
                 node->mNameCrc == hairBackLong || node->mNameCrc == hairFront || node->mNameCrc == hairFront1 ||
                 node->mNameCrc == hairLeft || node->mNameCrc == hairLeftEnd || node->mNameCrc == hairRight ||
                 node->mNameCrc == hairRightEnd)) {
                continue;
            }
            if (part.mUnk08.size() != 0) {
                bool found = false;
                for (unsigned int k = 0; k < part.mUnk08.size(); k++) {
                    if (node->mNameCrc == part.mUnk08[k]) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    continue;
                }
            }
            static short lastFrame[9];
            memset(lastFrame, 0, sizeof(lastFrame));
            buffer.mFlags = 0;
            if (isFull) {
                if (!motion->CalcNodeByCrc(&buffers[nodeNo], node->mNameCrc, lastFrame, set.mUnk00)) {
                    if (node->mNameCrc == neck || node->mNameCrc == head) {
                        CompleteMotionBuffer(&buffers[nodeNo], node);
                        CompleteMotionBuffer(&buffer, node);
                        BlendMotionBuffer(&buffers[nodeNo], 1, &buffers[nodeNo], &buffer, blend);
                    }
                }
            } else {
                bool isHead = node->mNameCrc == neck || node->mNameCrc == head;
                float nodeBlend = isHead ? blend * mUnk7C : blend;
                if (motion->CalcNodeByCrc(&buffer, node->mNameCrc, lastFrame, set.mUnk00)) {
                    CompleteMotionBuffer(&buffers[nodeNo], node);
                    CompleteMotionBuffer(&buffer, node);
                    BlendMotionBuffer(&buffers[nodeNo], 1, &buffers[nodeNo], &buffer, nodeBlend);
                } else if (node->mNameCrc == neck || node->mNameCrc == head) {
                    CompleteMotionBuffer(&buffers[nodeNo], node);
                    CompleteMotionBuffer(&buffer, node);
                    BlendMotionBuffer(&buffers[nodeNo], 1, &buffers[nodeNo], &buffer, nodeBlend);
                }
            }
        }
    }
    if (!isBlink) {
        set.mUnk00 += set.mUnk04;
    }
    if (set.mUnk08 <= 0.0f) {
        set.mUnk1C = false;
    }
}

void CharaFaceControl::SetMotion(int motionNo, bool eyes, bool neck, bool hair, float maxBlend, float blend) {
    if (mMotionSets[mUnk5C].IsPlaying()) {
        if (motionNo == mMotionSets[mUnk5C].mParts[0].mUnk00) {
            return;
        }
        mMotionSets[mUnk5C].mUnk0C = 0.0f;
        mUnk5C = mUnk5C == 0;
    }
    MotionPart part;
    part.mUnk00 = motionNo;
    part.mUnk04 = 1.0f;
    mMotionSets[mUnk5C].mParts.Create(1, MEMORY_TAG_1);
    mMotionSets[mUnk5C].mParts[0] = part;
    mMotionSets[mUnk5C].mUnk00 = 0.0f;
    mMotionSets[mUnk5C].mUnk04 = 1.0f;
    mMotionSets[mUnk5C].mUnk08 = blend;
    mMotionSets[mUnk5C].mUnk0C = 0.1f;
    mMotionSets[mUnk5C].mUnk10 = maxBlend;
    mMotionSets[mUnk5C].mUnk1C = true;
    mMotionSets[mUnk5C].mUnk1D = eyes;
    mMotionSets[mUnk5C].mUnk1E = neck;
    mMotionSets[mUnk5C].mUnk1F = hair;
    mNodeVariationList[mUnk5C].clear();
}

void CharaFaceControl::SetMotionParts(const atn::SimpleArray<MotionPart>& parts, bool eyes, bool neck, float maxBlend, float blend) {
    if (mMotionSets[mUnk5C].IsPlaying()) {
        if (mMotionSets[mUnk5C].mParts[0].mUnk00 == parts[0].mUnk00) {
            return;
        }
        mMotionSets[mUnk5C].mUnk0C = 0.0f;
        mUnk5C = mUnk5C == 0;
    }
    mMotionSets[mUnk5C].mParts = parts;
    mMotionSets[mUnk5C].mUnk00 = 0.0f;
    mMotionSets[mUnk5C].mUnk04 = 1.0f;
    mMotionSets[mUnk5C].mUnk08 = blend;
    mMotionSets[mUnk5C].mUnk0C = 0.1f;
    mMotionSets[mUnk5C].mUnk10 = maxBlend;
    mMotionSets[mUnk5C].mUnk1C = true;
    mMotionSets[mUnk5C].mUnk1D = eyes;
    mMotionSets[mUnk5C].mUnk1E = neck;
    mNodeVariationList[mUnk5C].clear();
}

void CharaFaceControl::fn_8011EDE0(int fade) {
    if (fade) {
        if (mMotionSets[mUnk5C].IsPlaying()) {
            mMotionSets[mUnk5C].mUnk0C = -0.1f;
        }
    } else {
        mMotionSets[mUnk5C == 0].mUnk1C = false;
        mMotionSets[mUnk5C].mUnk1C = false;
    }
}

void CharaFaceControl::StartBlink(float a, float b, float frames, float fadeIn, float fadeOut) {
    mUnk70 = a;
    mUnk74 = b;
    mUnk64 = fadeOut;
    mUnk68 = fadeIn;
    if (fabsf(frames) < FLT_EPSILON) {
        mUnk6C = mUnk64 + mUnk68;
    } else {
        mUnk6C = frames;
    }
    mUnk60 = mUnk6C;
}

void CharaFaceData::LoadRequest(const char* name) {
    mMotionParts.Destroy();
    mFile.LoadRequest(name);
}

int CharaFaceData::IsLoading() {
    if (mMotionParts.size() == 0) {
        if (mFile.IsLoading()) {
            return 1;
        }
        atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
        int motionNum = 0;
        int variationNum = 0;
        do {
            const char* cell = csv.GetNextCell();
            if (cell[0] != '\0' && cell[0] != ';') {
                if (strcmp(cell, "MOTION") == 0) {
                    motionNum++;
                } else if (strcmp(cell, "NODE_EDIT") == 0) {
                    variationNum++;
                }
            }
        } while (csv.NextLine());
        if (motionNum > 0) {
            mMotionParts.Create(motionNum, MEMORY_TAG_1);
        }
        if (variationNum > 0) {
            mNodeVariations.resize(variationNum);
        }

        int motionNo = 0;
        int variationNo = 0;
        csv.Reset();
        do {
            const char* cell = csv.GetNextCell();
            if (cell[0] != '\0' && cell[0] != ';') {
                if (strcmp(cell, "MOTION") == 0) {
                    CharaFaceControl::MotionPart& part = mMotionParts[motionNo++];
                    part.mUnk00 = db::GetMotionIdFromMotionName(csv.GetNextCell());
                    if (part.mUnk00 >= 0) {
                        part.mUnk04 = atn::atof(csv.GetNextCell());
                        std::vector<unsigned int> nodes;
                        while (true) {
                            if (csv.GetNextCell()[0] == '\0') {
                                break;
                            }
                            nodes.push_back(atn::crc32(cell));
                        }
                        if (!nodes.empty()) {
                            part.mUnk08.Create(nodes.size(), MEMORY_TAG_1);
                            for (unsigned int i = 0; i < nodes.size(); i++) {
                                part.mUnk08[i] = nodes[i];
                            }
                        }
                    }
                } else if (strcmp(cell, "NODE_EDIT") == 0) {
                    mNodeVariations[variationNo++].fn_80089EE4(csv);
                }
            }
        } while (csv.NextLine());
        mFile.Release();
    }
    return 0;
}
