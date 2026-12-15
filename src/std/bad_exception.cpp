extern const char lbl_807BBFFC[];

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

const char* bad_exception::what() const { return lbl_807BBFFC; }

}  // namespace std
