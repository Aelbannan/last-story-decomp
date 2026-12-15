extern "C" char* memcpy(char* dest, const char* src, unsigned int count);
extern "C" void ReleaseExtra__Q25Event14PoseExtraOwnerFv(char* ptr);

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

class ctype_base : public locale::facet {};

template <class CharT>
class ctype;

template <>
class ctype<char> : public ctype_base {
public:
    virtual ~ctype();
    virtual int do_tolower(char c) const;
    virtual const char* do_tolower(char* lo, const char* hi) const;
    virtual int do_toupper(char c) const;
    virtual const char* do_toupper(char* lo, const char* hi) const;
    virtual char do_narrow(char c, char dfault) const;
    virtual const char* do_narrow(const char* lo, const char* hi, char* dest,
                                  char dfault) const;
    virtual char do_widen(char c) const;
    virtual const char* do_widen(const char* lo, const char* hi, char dfault,
                                 char* dest) const;

private:
    char* classify_table;
    signed char* volatile toupper_table;
    signed char* volatile tolower_table;
    bool own_table;
};

ctype<char>::~ctype() {
    if (own_table) {
        ReleaseExtra__Q25Event14PoseExtraOwnerFv(classify_table);
    }
}

int ctype<char>::do_tolower(char c) const {
    unsigned char value = tolower_table[(unsigned char)c];
    return (signed char)value;
}

const char* ctype<char>::do_tolower(char* lo, const char* hi) const {
    while (lo < hi) {
        *(volatile char*)lo = ctype<char>::do_tolower(*lo);
        ++lo;
    }
    return hi;
}

int ctype<char>::do_toupper(char c) const {
    unsigned char value = toupper_table[(unsigned char)c];
    return (signed char)value;
}

const char* ctype<char>::do_toupper(char* lo, const char* hi) const {
    while (lo < hi) {
        *(volatile char*)lo = ctype<char>::do_toupper(*lo);
        ++lo;
    }
    return hi;
}

char ctype<char>::do_narrow(char c, char) const { return c; }

const char* ctype<char>::do_narrow(const char* lo, const char* hi, char* dest,
                                   char) const {
    memcpy(dest, lo, hi - lo);
    return hi;
}

char ctype<char>::do_widen(char c) const { return c; }

const char* ctype<char>::do_widen(const char* lo, const char* hi, char,
                                  char* dest) const {
    memcpy(dest, lo, hi - lo);
    return hi;
}

}  // namespace std
