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

    ~_MsgString() {
        _MsgString* self = this;
        if (self != 0) {
            if (self->rep != 0) {
                self->rep->release();
            }
        }
    }
};

}  // namespace detail

class runtime_error : public exception {
public:
    virtual ~runtime_error();
    virtual const char* what() const;

private:
    detail::_MsgString message;
};


runtime_error::~runtime_error() {}

const char* runtime_error::what() const { return message.data; }

}  // namespace std
