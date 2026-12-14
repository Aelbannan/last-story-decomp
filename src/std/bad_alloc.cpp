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

const char* bad_alloc::what() const { return "bad_alloc"; }

}  // namespace std
