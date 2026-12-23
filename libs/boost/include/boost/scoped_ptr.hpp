#ifndef BOOST_SCOPED_PTR_HPP
#define BOOST_SCOPED_PTR_HPP

namespace boost {

template <typename T>
inline void checked_delete(T* x) {
    delete x;
}

// The boost class, written out for the members the game uses. sizeof 0x4.
template <typename T>
class scoped_ptr {
public:
    explicit scoped_ptr(T* p = 0) : px(p) {}
    ~scoped_ptr() { boost::checked_delete(px); }

    void reset(T* p = 0) { scoped_ptr<T>(p).swap(*this); }
    T& operator*() const { return *px; }
    T* operator->() const { return px; }
    T* get() const { return px; }

    typedef T* (scoped_ptr<T>::*unspecified_bool_type)() const;
    operator unspecified_bool_type() const { return px == 0 ? 0 : &scoped_ptr<T>::get; }
    bool operator!() const { return px == 0; }

    void swap(scoped_ptr<T>& b) {
        T* tmp = b.px;
        b.px = px;
        px = tmp;
    }

private:
    scoped_ptr(const scoped_ptr<T>&);
    scoped_ptr<T>& operator=(const scoped_ptr<T>&);

    T* px;  // +0x00
};

}  // namespace boost

#endif  // BOOST_SCOPED_PTR_HPP
