// build: /Zc:wchar_t- /O2
// Variables of globals-persistent.obj, with the functions that set them up and those that destroy the two error categories.
// They live as long as the DLL is loaded: so not startup.h, which has the start-up functions run at each call of the compiler
// and registers the destructors with c2's own OurAtExit.
#include <iterator>
#include <locale>
#include <string>
#include <system_error>

class rwlock;
extern rwlock *ErrorReportingLock;
struct ILinkNotify2;
class InitLinkNotify;
template <class T, rwlock *&Lock, class Init> class SingletonPtr {
public:
    T volatile value;
    SingletonPtr() { value = 0; }
};

// @ 0x102964c0 exact
// @ 0x10297860 exact
template std::_Generic_error_category std::_Error_objects<int>::_Generic_object;

// @ 0x102964d0 exact
// @ 0x10297870 exact
template std::_System_error_category std::_Error_objects<int>::_System_object;

// @ 0x102964e0 exact
template std::locale::id std::num_put<char, std::back_insert_iterator<std::string> >::id;

// @ 0x102964f0 exact
template std::locale::id std::num_put<unsigned short, std::back_insert_iterator<std::basic_string<unsigned short> > >::id;

// @ 0x10296500 exact
SingletonPtr<ILinkNotify2 *, ErrorReportingLock, InitLinkNotify> pLinkNotify;
