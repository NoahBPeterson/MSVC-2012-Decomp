// build: /Zc:wchar_t- /O2
// Initialisers of globals-persistent.obj's globals, and the destructors of its two error categories that run at exit.
// The compiler makes these from the definitions of the globals; none has a public name, so they carry their addresses.
#include <stdlib.h>
#include <iterator>
#include <locale>
#include <new>
#include <string>
#include <system_error>

typedef std::num_put<char, std::back_insert_iterator<std::string> > NarrowNumPut;
typedef std::num_put<unsigned short, std::back_insert_iterator<std::basic_string<unsigned short> > > WideNumPut;

class rwlock;
extern rwlock *ErrorReportingLock;
struct ILinkNotify2;
class InitLinkNotify;
template <class T, rwlock *&Lock, class Init> class SingletonPtr {
public:
    T volatile value;
};
extern SingletonPtr<ILinkNotify2 *, ErrorReportingLock, InitLinkNotify> pLinkNotify;

void __cdecl sub_10297860();
void __cdecl sub_10297870();

// @ 0x102964c0 exact
void sub_102964c0()
{
    atexit(sub_10297860);
}

// @ 0x102964d0 exact
void sub_102964d0()
{
    atexit(sub_10297870);
}

// @ 0x102964e0 exact
void sub_102964e0()
{
    new (&NarrowNumPut::id) std::locale::id;
}

// @ 0x102964f0 exact
void sub_102964f0()
{
    new (&WideNumPut::id) std::locale::id;
}

// @ 0x10296500 exact
void sub_10296500()
{
    pLinkNotify.value = 0;
}

// @ 0x10297860 exact
void __cdecl sub_10297860()
{
    typedef std::_Generic_error_category Category;
    std::_Error_objects<int>::_Generic_object.Category::~Category();
}

// @ 0x10297870 exact
void __cdecl sub_10297870()
{
    typedef std::_System_error_category Category;
    std::_Error_objects<int>::_System_object.Category::~Category();
}
