namespace std {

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
    int flags;
    int length;
    char* data;

    _NPString(const _NPString& other) {
        if (((unsigned int)other.flags >> 31) == 0) {
            length = other.length;
            flags = other.flags;
            data = other.data;
        } else {
            flags = 0;
            length = 0;
            data = 0;
            _M_reserve(other.length);
            unsigned char copied = 0;
            _M_construct(0, 0, other.data, other.data + other.length, &copied);
        }
    }

    void _M_reserve(int count);
    void _M_construct(int first, int second, const char* begin, const char* end,
                      unsigned char* flag);

    ~_NPString() {
        if (((unsigned int)flags >> 31) != 0) {
            delete data;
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
