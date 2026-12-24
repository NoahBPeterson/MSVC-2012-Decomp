// The C++ library's list of the facets to delete when the module goes away
// (locale0, the part linked into every module that uses the library's DLL).
#include <stdlib.h>

namespace std {

class _Facet_base {
public:
    virtual __thiscall ~_Facet_base();
    virtual void __thiscall _Incref();
    virtual _Facet_base *__thiscall _Decref();
};

// One registered facet.
struct _Fac_node {
    _Fac_node *_Next;
    _Facet_base *_Facptr;

    _Fac_node(_Fac_node *next, _Facet_base *facet) : _Next(next), _Facptr(facet) {}
    __thiscall ~_Fac_node();
};

// Its destructor empties the list.
struct _Fac_tidy_reg_t {
    __thiscall ~_Fac_tidy_reg_t();
};

void __cdecl _Facet_Register(_Facet_base *facet);

}

extern std::_Fac_node *g_10304248;              // the head of the list
extern std::_Fac_tidy_reg_t g_1030424c;         // the object that empties it at exit

// @ 0x101b45de exact
std::_Fac_node::~_Fac_node()
{
    delete _Facptr->_Decref();
}

// @ 0x101b45f3 exact
std::_Fac_tidy_reg_t::~_Fac_tidy_reg_t()
{
    while (g_10304248 != 0) {
        _Fac_node *node = g_10304248;
        g_10304248 = node->_Next;
        delete node;
    }
}

// @ 0x101b4617 exact
void __cdecl std::_Facet_Register(_Facet_base *facet)
{
    g_10304248 = new _Fac_node(g_10304248, facet);
}

// @ 0x102977e0 exact
void __cdecl sub_102977e0()
{
    g_1030424c.~_Fac_tidy_reg_t();
}

// @ 0x10255e60 exact
void __cdecl sub_10255e60()
{
    atexit(sub_102977e0);
}
