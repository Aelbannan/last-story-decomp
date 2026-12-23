namespace std {

struct random_access_iterator_tag {};

class locale {
public:
    class facet {
    public:
        virtual ~facet() {}

    protected:
        unsigned int refcount;
    };
};

namespace detail {
struct _NPString {
    union {
        struct {
            unsigned int flags;
            int length;
            char* data;
        } mHeap;
        struct {
            unsigned char lengthByte;
            char buffer[11];
        } mInline;
    };

    _NPString(const _NPString& other) {
        if (((unsigned int)other.mHeap.flags >> 31) == 0) {
            mHeap.length = other.mHeap.length;
            mHeap.flags = other.mHeap.flags;
            mHeap.data = other.mHeap.data;
        } else {
            mHeap.flags = 0;
            mHeap.length = 0;
            mHeap.data = 0;
            _M_reserve(other.mHeap.length);
            std::random_access_iterator_tag tag;
            _M_construct(0, 0, other.mHeap.data, other.mHeap.data + other.mHeap.length, tag);
        }
    }

    void _M_reserve(int count);
    void _M_construct(int first, int second, const char* begin, const char* end,
                      std::random_access_iterator_tag tag);

    ~_NPString() {
        if (((unsigned int)mHeap.flags >> 31) != 0) {
            delete mHeap.data;
        }
    }
};

}  // namespace detail

template <class CharT>
class numpunct;

template <>
class numpunct<char> : public locale::facet {
public:
    virtual ~numpunct();
    virtual char do_decimal_point() const;
    virtual char do_thousands_sep() const;
    virtual detail::_NPString do_grouping() const;
    virtual detail::_NPString do_truename() const;
    virtual detail::_NPString do_falsename() const;

private:
    char decimal_point;
    char thousands_sep;
    detail::_NPString grouping;
    detail::_NPString truename;
    detail::_NPString falsename;
};

numpunct<char>::~numpunct() {}

char numpunct<char>::do_decimal_point() const { return decimal_point; }

char numpunct<char>::do_thousands_sep() const { return thousands_sep; }

detail::_NPString numpunct<char>::do_grouping() const { return grouping; }

detail::_NPString numpunct<char>::do_truename() const { return truename; }

detail::_NPString numpunct<char>::do_falsename() const { return falsename; }

}  // namespace std

extern "C" int strlen(const char*);

namespace std {
class NumpunctBase {
public:
    virtual ~NumpunctBase();
    virtual detail::_NPString v3();
    virtual detail::_NPString v4();
    virtual detail::_NPString v5();
};
}

namespace std {
namespace detail {

extern "C" void fn_80241C20(_NPString* out, _NPString* unused, const _NPString* src) {
    if (((unsigned int)src->mHeap.flags >> 31) == 0) {
        out->mHeap.flags = src->mHeap.flags;
        out->mHeap.length = src->mHeap.length;
        out->mHeap.data = src->mHeap.data;
    } else {
        out->mHeap.flags = 0;
        out->mHeap.length = 0;
        out->mHeap.data = 0;
        out->_M_reserve(src->mHeap.length);
        std::random_access_iterator_tag tag;
        out->_M_construct(0, 0, src->mHeap.data, src->mHeap.data + src->mHeap.length,
                          tag);
    }
}

extern "C" void fn_80243514(_NPString* out, const char* str, _NPString* unused) {
    out->mHeap.flags = 0;
    out->mHeap.length = 0;
    out->mHeap.data = 0;
    int len = strlen(str);
    out->_M_reserve(len);
    std::random_access_iterator_tag tag;
    out->_M_construct(0, 0, str, str + len, tag);
}

extern "C" _NPString fn_802435A8(NumpunctBase* obj) {
    return obj->v5();
}

}  // namespace detail
}  // namespace std
