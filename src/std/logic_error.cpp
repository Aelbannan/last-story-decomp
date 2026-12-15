namespace std {

class exception {
public:
    exception() {}
};

namespace detail {

struct _MsgRep {
    int field0;
    int refcount;
    void release();
};

struct _MsgString {
    const char* data;
    _MsgRep* rep;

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

class logic_error : public exception {
public:
    virtual ~logic_error();
    virtual const char* what() const;

private:
    detail::_MsgString message;
};

logic_error::~logic_error() {}

const char* logic_error::what() const { return message.data; }

}  // namespace std
