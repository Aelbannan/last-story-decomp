#ifndef BOOST_SCOPED_PTR_HPP
#define BOOST_SCOPED_PTR_HPP

namespace boost {

template <typename T>
inline void checked_delete(T* x) {
    delete x;
}

template <typename T>
class scoped_ptr {
public:
    explicit scoped_ptr(T* p = 0) : px(p) {}
    ~scoped_ptr() { boost::checked_delete(px); }

    T& operator*() const { return *px; }
    T* operator->() const { return px; }
    T* get() const { return px; }

private:
    scoped_ptr(const scoped_ptr&);
    scoped_ptr& operator=(const scoped_ptr&);

    T* px;
};

}  // namespace boost

#endif  // BOOST_SCOPED_PTR_HPP
