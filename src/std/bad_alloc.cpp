extern "C" const char lbl_80793C0C[];

namespace std {

class exception {
public:
    exception() {}
};

class bad_alloc : public exception {
public:
    virtual ~bad_alloc();
    virtual const char* what() const;
};

bad_alloc::~bad_alloc() {}

const char* bad_alloc::what() const { return lbl_80793C0C; }

}  // namespace std
