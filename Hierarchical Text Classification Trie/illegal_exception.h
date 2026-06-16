#include <exception>
using namespace std;

//illegal_exception class, thrown when command contains uppercase letters
class illegal_exception : public exception {

    public:
    illegal_exception() {}

};