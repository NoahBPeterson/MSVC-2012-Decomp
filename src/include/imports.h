#pragma once
// Functions of the C++ library that c2 calls straight through the import table. The library's headers do not declare them
// dllimport, and the compiler refuses to declare operator new and delete that way: in the original it was the link that
// turned the calls into these. So here they are the entries of the import table themselves, under the names that those have.
#pragma warning(disable: 4483)          // about __identifier

#define imported_new __identifier("_imp_??2@YAPAXI@Z")
#define imported_delete __identifier("_imp_??3@YAXPAX@Z")
#define imported_OrphanAll0 __identifier("_imp_?_Orphan_all@_Container_base0@std@@QAEXXZ")
#define imported_OrphanAll12 __identifier("_imp_?_Orphan_all@_Container_base12@std@@QAEXXZ")
#define imported_WideStreambuf __identifier("_imp_??0?$basic_streambuf@GU?$char_traits@G@std@@@std@@IAE@XZ")

extern "C" {
extern void *(__cdecl *const imported_new)(unsigned);
extern void (__cdecl *const imported_delete)(void *);
extern void (__thiscall *const imported_OrphanAll0)(const void *);              // of a vector or string
extern void (__thiscall *const imported_OrphanAll12)(const void *);             // of a deque
extern void (__thiscall *const imported_WideStreambuf)(void *);                 // the constructor, basic_streambuf<unsigned short>()
}
