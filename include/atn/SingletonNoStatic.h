#ifndef ATN_SINGLETON_NO_STATIC_H
#define ATN_SINGLETON_NO_STATIC_H

namespace atn {

// Empty base known from RTTI (atn::SingletonNoStatic<MP::PacketPackMP>).
template <typename T>
class SingletonNoStatic {};

}  // namespace atn

#endif  // ATN_SINGLETON_NO_STATIC_H
