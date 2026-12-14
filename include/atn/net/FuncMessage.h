#ifndef ATN_NET_FUNC_MESSAGE_H
#define ATN_NET_FUNC_MESSAGE_H

namespace atn {
namespace net {

// Stateless base of 64 MP::func_* multiplayer message classes (auto_03_80500738_text:
// 197 trivial 8-byte getter functions!).
// sizeof(FuncMessage) == 4 (vtable pointer only).
// Vtable has 6 slots (verified from build/SLSEXJ/rtti.json + build/mp_func_messages_spec.json):
//   slot 0: virtual int GetMessageId() const    (8B, sequential IDs 0..63, 64/64)
//   slot 1: virtual int GetPayloadSize() const  (8B, payload byte size, 64/64)
//   slot 2: virtual void Serialize(dst, src)  (92B at 0x805006C4, inherited by 63/64)
//   slot 3: virtual int Deserialize(dst, arg, cursor, mode) (148B at 0x80500630, inherited by 63/64)
//   slot 4: virtual int GetFlag() const         (8B, 0/1 flag, 64/64)
//   slot 5: virtual bool VFunc05(a, b) const  (8B at 0x80500628, inherited by 60/64)
class FuncMessage {
public:
    virtual int GetMessageId() const;
    virtual int GetPayloadSize() const;
    virtual void Serialize(unsigned char* dst, const unsigned char* src);
    virtual int Deserialize(unsigned char* dst, unsigned char* arg, unsigned char** cursor, unsigned int mode);
    virtual int GetFlag() const;
    virtual bool VFunc05(const unsigned char* a, const unsigned char* b) const;
};

} // namespace net
} // namespace atn

#endif // ATN_NET_FUNC_MESSAGE_H
