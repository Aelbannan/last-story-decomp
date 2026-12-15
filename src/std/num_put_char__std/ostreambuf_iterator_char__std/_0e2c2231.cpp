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

class ios_base;

template <class CharT>
class char_traits;

template <class CharT, class Traits>
class ostreambuf_iterator;

template <class CharT, class OutputIterator>
class num_put;

template <>
class num_put<char, ostreambuf_iterator<char, char_traits<char> > >
    : public locale::facet {
public:
    typedef ostreambuf_iterator<char, char_traits<char> > OutIter;

    virtual ~num_put();
    virtual OutIter do_put(OutIter out, ios_base& stream, char fill,
                           bool value) const;
    virtual OutIter do_put(OutIter out, ios_base& stream, char fill,
                           long value) const;
    virtual OutIter do_put(OutIter out, ios_base& stream, char fill,
                           unsigned long value) const;
    virtual OutIter do_put(OutIter out, ios_base& stream, char fill,
                           double value) const;
    virtual OutIter do_put(OutIter out, ios_base& stream, char fill,
                           int* value) const;
    virtual OutIter do_put(OutIter out, ios_base& stream, char fill,
                           char value) const;
    virtual OutIter do_put(OutIter out, ios_base& stream, char fill,
                           const char* value) const;
    virtual OutIter do_put(OutIter out, ios_base& stream, char fill,
                           const int* value) const;
};

num_put<char, ostreambuf_iterator<char, char_traits<char> > >:: ~num_put() {}

}  // namespace std


struct NumPutDispatch {
    virtual ~NumPutDispatch();
    virtual int slot0();
    virtual int slot1();
    virtual int slot2();
    virtual int slot3();
    virtual int slot4();
    virtual int slot5();
    virtual int slot6(int* value, int arg, char fill);
};

extern "C" int fn_8023F5A4(NumPutDispatch* obj, const int* value, int arg, int fill) {
    int copy = *value;
    return obj->slot6(&copy, arg, (char)fill);
}
