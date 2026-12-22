namespace std {

class type_info {
public:
    const char* name;
};

extern "C" int strcmp(const char* left, const char* right);
namespace detail {

template <class T>
struct default_delete {
    void operator()(T* p) const { delete p; }
};

template <class T>
struct default_delete<T[]> {
    T* ptr;
    void operator()(T* p) const { delete[] p; }
};

}  // namespace detail

namespace tr1 {
namespace detail {

class shared_ptr_deleter_common {
public:
    virtual ~shared_ptr_deleter_common() {}
    virtual char* __get_deleter(const type_info& ti);
    virtual void __dispose();

protected:
    int* field_4;
    int* field_8;
};

template <class T, class D>
class shared_ptr_deleter : public shared_ptr_deleter_common {
public:
    virtual ~shared_ptr_deleter();
    virtual char* __get_deleter(const type_info& ti);
    virtual void __dispose();

private:
    D deleter;
};

template <class T, class D>
shared_ptr_deleter<T, D>::~shared_ptr_deleter() {}

template <class T, class D>
char* shared_ptr_deleter<T, D>::__get_deleter(const type_info& ti) {
    bool equal = strcmp(ti.name, typeid(D).name) == 0;
    if (equal) {
        return (char*)&deleter;
    }
    return 0;
}

template <class T, class D>
void shared_ptr_deleter<T, D>::__dispose() {
    deleter(deleter.ptr);
}
template class shared_ptr_deleter<char, std::detail::default_delete<char[]> >;

struct DeleterBlock {
    char* ptr;
};

extern "C" DeleterBlock* dtor_8001A3A4(DeleterBlock* block, int flag) {
    if (block != 0) {
        char* ptr = block->ptr;
        if (ptr != 0) {
            delete[] ptr;
        }
        if (flag > 0) {
            delete block;
        }
    }
    return block;
}

}  // namespace detail
}  // namespace tr1

}  // namespace std
