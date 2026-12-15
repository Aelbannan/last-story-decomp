#ifndef ATN_LOADHANDLE_H
#define ATN_LOADHANDLE_H

namespace atn {

class LoadCore;

// Abstract base of the 13 atn::LH_* asset load handle classes.
// Confirmed RSO methods (docs/lastworld_tools_symbols.txt):
//   LoadHandle(), ~LoadHandle(), IsLoading() const, GetName() const,
//   Copy(LoadHandle*), Release(), GetState() const
// The base slot-1 entry is null (pure): each derived class implements
// the request that creates its LoadCore-series counterpart.
class LoadHandle {
public:
    LoadHandle();
    virtual ~LoadHandle();
    virtual void VFunc01(const char* name) = 0;

    bool IsLoading() const;
    const char* GetName() const;
    void Copy(LoadHandle* other);
    void Release();
    int GetState() const;

protected:
    LoadCore* mCore; // +0x04
};

} // namespace atn

#endif // ATN_LOADHANDLE_H
