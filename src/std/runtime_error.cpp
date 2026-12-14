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
