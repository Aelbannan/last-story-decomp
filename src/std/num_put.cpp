#include "std/num_put.h"

#include "std/ostream.h"

// These are the weak functions that the linker kept from EffectManager.cpp: the thunks of that file stand right after
// the static initializer of this range (0x80243700). The function that wrote to a stream there was removed; the only
// calls left are in GameEventScript.cpp.
namespace std {

template basic_ostream<char, char_traits<char> >& basic_ostream<char, char_traits<char> >::operator<<(int);

}  // namespace std
