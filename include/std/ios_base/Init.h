#ifndef STD_IOS_BASE_INIT_H
#define STD_IOS_BASE_INIT_H

namespace std {
namespace ios_base {

// Counted initialiser of the narrow standard streams; <iostream> puts one in every file.
class Init {
public:
    Init();   // 0x8068B770
    ~Init();  // 0x8068BC30
};

// Same for the wide standard streams. The library's own name is not known.
class WideInit {
public:
    WideInit();   // 0x8068BD60
    ~WideInit();  // 0x8068C240
};

}  // namespace ios_base

static ios_base::Init sStreamInit;
static ios_base::WideInit sWideStreamInit;

}  // namespace std

#endif  // STD_IOS_BASE_INIT_H
