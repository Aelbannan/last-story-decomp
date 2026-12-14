#pragma once
#ifndef EQUIPITEMDATA_H
#define EQUIPITEMDATA_H

struct EquipMatrix {
    float mElements[12];
};

struct EquipEntry {
    EquipMatrix mMatrix;
};

struct EquipEntryHolder {
    char mPadding[0x3C];
    EquipEntry* mArray;
};

struct EquipPart {
    char mPadding[8];
};

class EquipItemData {
public:
    virtual void applyMatrix();
    virtual void refresh();

private:
    EquipPart mPart;
    EquipMatrix mMatrix;
    char mPadding3C[0x1C];
    float mMaxScale;
    char mPadding5C[0x1C8];
    int* mTable;
    char mPadding228[0x1AC];
    EquipEntryHolder* mHolder;
    int mIndex;
    int mFlags;
    float mScaleX;
    float mScaleY;
    float mScaleZ;
};

#endif  // EQUIPITEMDATA_H
