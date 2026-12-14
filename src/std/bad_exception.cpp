namespace std {

class exception {
public:
    exception() {}
};

class bad_exception : public exception {
public:
    virtual ~bad_exception();
    virtual const char* what() const;
};

bad_exception::~bad_exception() {}

const char* bad_exception::what() const { return "bad_exception"; }

}  // namespace std
