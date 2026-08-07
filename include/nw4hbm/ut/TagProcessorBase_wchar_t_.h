// Auto-generated scaffold for nw4hbm::ut::TagProcessorBase<wchar_t>
// primary vtable: 0x8079A6B0  (3 virtuals)
// base:    unknown
#pragma once
#ifndef SCAFFOLD_NW4HBM_UT_TAGPROCESSORBASE_WCHAR_T_
#define SCAFFOLD_NW4HBM_UT_TAGPROCESSORBASE_WCHAR_T_

namespace nw4hbm {
    namespace ut {
        class Rect;
    }  // namespace ut
}  // namespace nw4hbm
namespace nw4hbm {
    namespace ut {
        template <class T> class PrintContext;
    }  // namespace ut
}  // namespace nw4hbm

namespace nw4hbm {
namespace ut {
class TagProcessorBase_wchar_t_ {
public:
    virtual ~TagProcessorBase_wchar_t_();  // slot 0 0x805DAD20
    virtual int Process(unsigned short p0, nw4hbm::ut::PrintContext<wchar_t>* p1);  // slot 1 0x805DAD60
    virtual void CalcRect(nw4hbm::ut::Rect* p0, unsigned short p1, nw4hbm::ut::PrintContext<wchar_t>* p2);  // slot 2 0x805DAEC0
};
}  // namespace ut
}  // namespace nw4hbm

#endif  // SCAFFOLD_NW4HBM_UT_TAGPROCESSORBASE_WCHAR_T_
