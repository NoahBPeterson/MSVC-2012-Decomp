// build: ltcg /EHs-c-
// obj_start of emit.obj: chooses the functions that write the object file and starts it.
#include "tuple.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagFUNC;
struct tagSYMBOL;
struct DATABUF;
struct comment;
struct initil;
struct tagMOD;
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagILMAP {
    char *start;                   // 00
    char *cur;                     // 04
    int end;                       // 08
};
class IdScopeManager;
struct tagMOD {
    tagMOD *next;                  // 00
    void *context;                 // 04
    char field_8[0x254 - 8];
    tagFILEMAPLIST *field_254;      // 254
    tagOBJMAPLIST *field_258;       // 258
    char field_25c[0x28c - 0x25c];
    tagILMAP ilmap;                // 28c
    char field_298[0x2c8 - 0x298];
    IdScopeManager *idScope;       // 2c8
    char field_2cc[0x388 - 0x2cc];
    unsigned char flags_388;       // 388
    char field_389[0x394 - 0x389];
    unsigned flags_394;            // 394
};

struct _GUID {
    unsigned long a;
    unsigned short b, c;
    unsigned char d[8];
};

template<int Pool, class T> class UTCPoolAllocator {
};

namespace std {
template<class A, class B> struct pair {
    A first;
    B second;
};
template<class T, class A> struct _Tree_base_types;
template<class T, class V> struct _Tree_node;
template<bool B, class Types> class _Tree_alloc;
template<class T, class A> class _Tree_alloc<false, _Tree_base_types<T, A> > {
public:
    _Tree_node<T, void *> *head;
    unsigned size;
    _Tree_alloc(const A &);
    _Tree_node<T, void *> *_Buyheadnode();
};
// Outside the class, so that it stays a call; the caller then pushes ecx for the allocator nobody reads.
template<class T, class A> _Tree_alloc<false, _Tree_base_types<T, A> >::_Tree_alloc(const A &)
{
    head = 0;
    size = 0;
    head = _Buyheadnode();
}
template<class Traits> class _Tree
    : public _Tree_alloc<false, _Tree_base_types<typename Traits::value_type, typename Traits::allocator_type> > {
    typedef _Tree_alloc<false, _Tree_base_types<typename Traits::value_type, typename Traits::allocator_type> > Mybase;
public:
    __forceinline _Tree() : Mybase(typename Traits::allocator_type()) {}
    __forceinline ~_Tree() { _Tidy(); }
protected:
    void _Tidy();
};
template<class K, class V, class C, class A, bool B> class _Tmap_traits {
public:
    typedef pair<const K, V> value_type;
    typedef A allocator_type;
};
template<class K, class V, class C, class A> class map : public _Tree<_Tmap_traits<K, V, C, A, false> > {
public:
    __forceinline map() {}
    __forceinline ~map() {}
};
}

class IdScopeManager {
public:
    struct LessGuid {};
    void PopulateIdScope(std::map<_GUID, tagMOD *, LessGuid, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > > *);
};

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
};

extern AccessControlled<void (__fastcall *)(tagFUNC *), ValidateNoWorkerWrite> dbg_entry;
extern AccessControlled<void (__fastcall *)(), ValidateNoWorkerWrite> pdb_end, pob_end, obj_startcode, obj_stopcode;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *, DATABUF *), ValidateNoWorkerWrite> obj_entry;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> obj_entryend, obj_setcurrent,
    pob_outputsymbol;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *, int), ValidateNoWorkerWrite> obj_initfunc;
extern AccessControlled<void (__fastcall *)(const char *, unsigned), ValidateNoWorkerWrite> obj_mbyte;
extern AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *, unsigned short), ValidateNoWorkerWrite> obj_fixup;
extern AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *), ValidateNoWorkerWrite> obj_fixfaroffset48,
    obj_fixoffset32nb;
extern AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *, tagSYMBOL *, DATABUF *), ValidateNoWorkerWrite>
    obj_fix2faroffsets48;
extern AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *, unsigned char), ValidateNoWorkerWrite>
    obj_fixTokenOffset;
extern AccessControlled<long (__fastcall *)(initil *, tagSYMBOL *, tagSYMBOL *, int), ValidateNoWorkerWrite> pob_initrec;
extern AccessControlled<void (__fastcall *)(comment *), ValidateNoWorkerWrite> pob_comment;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *, tagSYMBOL *, int, unsigned), ValidateNoWorkerWrite>
    pob_funcptrreloc, pob_tokenfuncptrreloc;
extern AccessControlled<int, ValidateNoWorkerWrite> Msdos, P2IsCOM, CilToObjPass, Ltcg;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Obj_name;
extern AccessControlled<char *, ValidateNoWorkerWrite> DGroupName;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
// The compiler's thread-local state. The standalone link puts this definition at offset 0 of the thread's block, so the
// offsets in the block are the original's.
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;                // 850
    void *context;                 // 854
};
__declspec(thread) ThreadState tls_0;
extern char g_10016768[], g_10027ae8[], g_10016770[];
extern const unsigned short g_10016688[];

// One empty function for each type of callback. The linker of the original put those with the same code at one address.
void __fastcall enop_v();
void __fastcall enop_func(tagFUNC *);
void __fastcall enop_psym(tagSYMBOL *);
void __fastcall enop_psym_pbuf(tagSYMBOL *, DATABUF *);
void __fastcall enop_psym_pc_i_l(tagSYMBOL *, int);
void __fastcall enop_pc_ui(const char *, unsigned);
void __fastcall enop_ul_psym(unsigned long, tagSYMBOL *);
void __fastcall enop_ul_psym_us(unsigned long, tagSYMBOL *, unsigned short);
void __fastcall enop_ul_psym_bool(unsigned long, tagSYMBOL *, unsigned char);
void __fastcall enop_ul_psym_psym_pbuf(unsigned long, tagSYMBOL *, tagSYMBOL *, DATABUF *);
void __fastcall enop_psym_psym_i_u(tagSYMBOL *, tagSYMBOL *, int, unsigned);
long __fastcall enop_pinitil_psym_psym_i(initil *, tagSYMBOL *, tagSYMBOL *, int);
void __fastcall enop_pcomment(comment *);
void __fastcall ob_nopsymbol(tagSYMBOL *);

void __fastcall sub_1011d7e0(tagFUNC *);
void __fastcall sub_100fdf80();
void __fastcall coff_entry(tagSYMBOL *, DATABUF *);
void __fastcall coff_entryend(tagSYMBOL *);
void __fastcall coff_initfunc(tagSYMBOL *, int);
void __fastcall CoffWriteMbyte(const char *, unsigned);
void __fastcall coff_setsection(tagSYMBOL *);
void __fastcall CoffStartChecksum();
void __fastcall CoffStopChecksum();
void __fastcall coff_fixup(unsigned long, tagSYMBOL *, unsigned short);
void __fastcall coff_fixfaroffset48(unsigned long, tagSYMBOL *);
void __fastcall coff_fix2faroffsets48(unsigned long, tagSYMBOL *, tagSYMBOL *, DATABUF *);
void __fastcall coff_fixTokenOffset(unsigned long, tagSYMBOL *, unsigned char);
void __fastcall coff_end();
long __fastcall coff_initrec(initil *, tagSYMBOL *, tagSYMBOL *, int);
void __fastcall coff_comment(comment *);
void __fastcall coff_symbol(tagSYMBOL *);
void __fastcall coff_funcptrreloc(tagSYMBOL *, tagSYMBOL *, int, unsigned);
void __fastcall coff_tokenfuncptrreloc(tagSYMBOL *, tagSYMBOL *, int, unsigned);
void __fastcall coff_start();
extern "C" void __fastcall DbgInitModuleDebugInfo(tagMOD *);
extern "C" void __fastcall DbgInitIdScopeManager(tagMOD *);
void __fastcall obj_add_comments();
tagILMAP *__fastcall ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
void __fastcall process_initil(tagILMAP *);
void __fastcall IlOpen(tagILMAP *, char *);
void __fastcall IlClose(tagILMAP *);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

// The module being written: read again at every use, which the compiler keeps because of the assertion.
static __forceinline tagMOD *Module()
{
    tagMOD *mod = tls_0.module;
    __assume(mod != 0);
    return mod;
}

static __forceinline void SetContext()
{
    tls_0.context = Module()->context;
    _ReadWriteBarrier();
}

static __forceinline tagILMAP *CurrentILMap()
{
    return ModGetILMap(&Module()->ilmap, Module()->field_254, Module()->field_258, 4);
}

// @ 0x100ffe40 forced 0,2,5,6,7,8,9,10,11,12,25,26,13,14,15,17,18,19,20,27,16,21,4,22,23,24,28,29,30,31,32,1/3,33; counts entry=1000 fill; speed off; frame align on
void obj_start()
{
    char *group = g_10016768;
    if (!Msdos.value)
        group = g_10027ae8;
    DGroupName.value = group;
    if (Obj_name.value) {
        dbg_entry.value = sub_1011d7e0;
        pdb_end.value = sub_100fdf80;
        obj_entry.value = coff_entry;
        obj_entryend.value = coff_entryend;
        obj_initfunc.value = coff_initfunc;
        obj_mbyte.value = CoffWriteMbyte;
        obj_setcurrent.value = coff_setsection;
        obj_startcode.value = CoffStartChecksum;
        obj_stopcode.value = CoffStopChecksum;
        obj_fixup.value = coff_fixup;
        obj_fixfaroffset48.value = coff_fixfaroffset48;
        obj_fix2faroffsets48.value = coff_fix2faroffsets48;
        obj_fixTokenOffset.value = coff_fixTokenOffset;
        pob_end.value = coff_end;
        pob_initrec.value = coff_initrec;
        pob_comment.value = coff_comment;
        pob_outputsymbol.value = coff_symbol;
        pob_funcptrreloc.value = coff_funcptrreloc;
        pob_tokenfuncptrreloc.value = coff_tokenfuncptrreloc;
    } else {
        dbg_entry.value = enop_func;
        pdb_end.value = enop_v;
        obj_entry.value = enop_psym_pbuf;
        obj_entryend.value = enop_psym;
        obj_initfunc.value = enop_psym_pc_i_l;
        obj_mbyte.value = enop_pc_ui;
        obj_setcurrent.value = enop_psym;
        obj_fixup.value = enop_ul_psym_us;
        obj_fixoffset32nb.value = enop_ul_psym;
        obj_fixfaroffset48.value = enop_ul_psym;
        obj_fix2faroffsets48.value = enop_ul_psym_psym_pbuf;
        obj_fixTokenOffset.value = enop_ul_psym_bool;
        obj_startcode.value = enop_v;
        obj_stopcode.value = enop_v;
        pob_end.value = enop_v;
        pob_initrec.value = enop_pinitil_psym_psym_i;
        pob_funcptrreloc.value = enop_psym_psym_i_u;
        pob_tokenfuncptrreloc.value = enop_psym_psym_i_u;
        pob_comment.value = enop_pcomment;
        pob_outputsymbol.value = ob_nopsymbol;
        return;
    }

    if (!P2IsCOM.value) {
        for (tls_0.module = ModListHead.value; tls_0.module; tls_0.module = Module()->next) {
            SetContext();
            if (Module()->flags_388 & 2)
                obj_add_comments();
        }
    }

    coff_start();
    for (tls_0.module = ModListHead.value; tls_0.module; tls_0.module = Module()->next) {
        SetContext();
        if ((Module()->flags_388 & 2) && !CilToObjPass.value) {
            DbgInitModuleDebugInfo(tls_0.module);
            if (Module()->flags_394 & 0x1000) {
                if (Ltcg.value) {
                    if (!(Module()->flags_388 & 4))
                        process_initil(CurrentILMap());
                } else {
                    IlOpen(CurrentILMap(), g_10016770);
                    if (!CurrentILMap()->start)
                        assert(g_10016688, 0x825);
                    process_initil(CurrentILMap());
                    IlClose(CurrentILMap());
                }
            }
            DbgInitIdScopeManager(tls_0.module);
        }
    }

    std::map<_GUID, tagMOD *, IdScopeManager::LessGuid, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > > map;
    for (tls_0.module = ModListHead.value; tls_0.module; tls_0.module = Module()->next) {
        SetContext();
        if ((Module()->flags_388 & 2) && !CilToObjPass.value)
            Module()->idScope->PopulateIdScope(&map);
    }
}

extern "C" void __fastcall DbgGenerateDebugInfoForFunc(tagFUNC *);

// @ 0x1011d7e0 exact
void __fastcall sub_1011d7e0(tagFUNC *f)
{
    DbgGenerateDebugInfoForFunc(f);
}
