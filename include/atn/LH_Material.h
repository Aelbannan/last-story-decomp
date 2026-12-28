#ifndef ATN_LH_MATERIAL_H
#define ATN_LH_MATERIAL_H

#include "atn/LoadHandle.h"
#include "std/vector.h"

namespace atn {

class Material;

class LH_Material : public LoadHandle {
public:
    virtual void LoadRequest(const char* name);

    // Members of LoadMaterial. The names are unknown.
    const std::vector<Material*>& fn_80474860() const;  // 0x80474860: the materials
    int fn_8047486C() const;                            // 0x8047486C: their number, 0 if there is no file
};

} // namespace atn

#endif // ATN_LH_MATERIAL_H
