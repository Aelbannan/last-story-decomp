namespace std {

class exception {
public:
    exception() {}
};

namespace tr1 {
namespace detail {

// The counters of a shared_ptr, see <stdexcept>.
class shared_ptr_deleter_common {
public:
    void release();
};

}  // namespace detail
}  // namespace tr1

namespace detail {

struct _MsgString {
    const char* data;
    tr1::detail::shared_ptr_deleter_common* rep;

    ~_MsgString() throw() {
        _MsgString* self = this;
        if (self != 0) {
            if (self->rep != 0) {
                self->rep->release();
            }
        }
    }
};

}  // namespace detail

namespace ios_base {

class failure : public exception {
public:
    virtual ~failure();
    virtual const char* what() const;

private:
    detail::_MsgString message;
};

failure::~failure() {}

const char* failure::what() const { return message.data; }

}  // namespace ios_base

}  // namespace std

extern "C" void fn_8068B60C() {}
