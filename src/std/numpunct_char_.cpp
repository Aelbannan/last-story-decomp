#include "std/basic_string.h"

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

template <class CharT>
class numpunct;

template <>
class numpunct<char> : public locale::facet {
public:
    virtual ~numpunct();
    virtual char do_decimal_point() const;
    virtual char do_thousands_sep() const;
    virtual string do_grouping() const;
    virtual string do_truename() const;
    virtual string do_falsename() const;

    string grouping() const;

private:
    char mDecimalPoint;
    char mThousandsSep;
    string mGrouping;
    string mTrueName;
    string mFalseName;
};

numpunct<char>::~numpunct() {}

char numpunct<char>::do_decimal_point() const { return mDecimalPoint; }

char numpunct<char>::do_thousands_sep() const { return mThousandsSep; }

string numpunct<char>::do_grouping() const { return mGrouping; }

string numpunct<char>::do_truename() const { return mTrueName; }

string numpunct<char>::do_falsename() const { return mFalseName; }

}  // namespace std

namespace std {

template <class CharT>
class ctype;

template <>
class ctype<char> : public locale::facet {
public:
    string widen(const string& s) const;
};

string ctype<char>::widen(const string& s) const {
    return s;
}

}  // namespace std

std::string fn_80243514(const char* s) {
    return s;
}

namespace std {

string numpunct<char>::grouping() const {
    return do_grouping();
}

}  // namespace std
