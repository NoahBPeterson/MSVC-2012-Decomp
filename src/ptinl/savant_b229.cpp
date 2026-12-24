// Functions of ptinl.obj, emit.obj and imeta.obj.
// build: /EHs-c- /GS
#include "tuple.h"

struct tagARC;
struct tagBLOCK;
struct tagBV;
struct tagSYM;

struct FlowGraph {
    tagBLOCK *first;                // 00
};

struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;               // 08
};

struct tagARC {
    tagARC *nextOutgoing;           // 00
    tagARC *nextIncoming;           // 04
    tagBLOCK *source;               // 08
    tagBLOCK *sink;                 // 0c
};

struct tagBLOCK {
    tagBLOCK *next;                 // 00
    tagBLOCK *prev;                 // 04
    tagARC *incoming;               // 08
    tagARC *outgoing;               // 0c
    char field_10[8];
    unsigned flags;                 // 18
    Tuple *first;                   // 1c
    Tuple *last;                    // 20
    char field_24[0x20];
    tagBV *field_44;                // 44
};

// The symbol behind a register or temporary operand.
struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 08
    char field_9[3];
    tagSYM *equiv;                  // 0c
    char field_10[0x10];
    unsigned field_20;              // 20: the bit of this register in a set
};

// A bit vector: a pool byte after the bit count.
struct tagBV {
    int field_0;
    unsigned char field_4;          // 04: the pool it was allocated from
};

enum { Entry = 1 };
enum tagMEMPOOL { BvPool = 9 };

tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvOr(tagBV *to, tagBV *with);
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvFree(tagBV *bv);
unsigned char __fastcall SbvCmp(tagBV *a, tagBV *b);
void __fastcall SbvCopy(tagBV *to, tagBV *from);
void __fastcall PtInlSetLocalMemSet(Tuple *t, tagBV *set);

// For each remainder entry, collects the registers its instructions reach, then
// propagates the sets along the edges until nothing changes.
// @ 0x1017d850 forced 0,18,21,22,1,2,3,9,10,11,12,23,24,19,25,26,27,20,28,29,30,33,34,4,5,6,7,14,15,16,17,35,37,38,39,36,40,42,43,41,44,59,60,46,47,52,53,54,48,49,50,51,58,73,74,66,13,63,64,45,31,32,61,62,65,55,56,57,71,72,67,68,69,70/8; counts entry=1000 fill L69#1=1000/1 L46#1=3/1; speed off
void __fastcall PtInlComputeReachingAddresses(tagFUNC *func)
{
    tagBLOCK *block;
    for (block = func->graph->first; block; block = block->next) {
        if (!(block->flags & Entry))
            continue;
        tagBV *reaches = BvAllocPbv(BvPool);
        reaches->field_4 = BvPool;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                unsigned char leafKind = leaf->kind;
                __assume(leaf != 0);
                if (leafKind != 3)
                    continue;
                tagSYM *sym = leaf->sym;
                unsigned char kind = sym->kind;
                if (kind == 4 || kind == 3 || kind == 5 || kind == 6)
                    SbvSetBit(reaches, sym->equiv->field_20);
            }
        }
        block->field_44 = reaches;
    }

    tagBV *set = BvAllocPbv(BvPool);
    set->field_4 = BvPool;
    int changed;
    do {
        changed = 0;
        for (block = func->graph->first; block; block = block->next) {
            if (!(block->flags & Entry))
                continue;
            SbvFreeList(set);
            for (tagARC *arc = block->incoming; arc; arc = arc->nextIncoming) {
                if (block->flags & Entry)
                    SbvOr(set, block->field_44);
            }
            SbvOr(set, block->field_44);
            if (!SbvCmp(set, block->field_44)) {
                SbvCopy(block->field_44, set);
                changed = 1;
            }
        }
    } while (changed);

    for (block = func->graph->first; block; block = block->next) {
        if (!(block->flags & Entry))
            continue;
        SbvFreeList(set);
        for (tagARC *arc = block->incoming; arc; arc = arc->nextIncoming) {
            tagBLOCK *pred = arc->source;
            if (pred->flags & Entry)
                SbvOr(set, pred->field_44);
        }
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            unsigned char kind = t->kind;
            t->field_2c = 0;
            if (kind == 0xe || kind == 0x12) {
                PtInlSetLocalMemSet(t, set);
            }
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                unsigned char leafKind = leaf->kind;
                if (leafKind == 3) {
                    tagSYM *sym = leaf->sym->equiv;
                    if (sym->kind == 4 || sym->kind == 3 || sym->kind == 5 || sym->kind == 6)
                        SbvSetBit(set, sym->field_20);
                } else if (leafKind > 4 && leafKind <= 6) {
                    PtInlSetLocalMemSet(t, set);
                }
            }
            for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
                if (leaf->kind >= 5 && leaf->kind <= 6)
                    PtInlSetLocalMemSet(t, set);
            }
        }
    }
    SbvFree(set);
}

// ---------------------------------------------------------------------------
// emit.obj: the start of object emission.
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
template<class T> struct _Tree_node;
template<bool B, class Types> class _Tree_alloc;
template<class T, class A> class _Tree_alloc<false, _Tree_base_types<T, A> > {
public:
    _Tree_node<T> *head;
    unsigned size;
    _Tree_alloc(const A &);
};
template<class Traits> class _Tree
    : public _Tree_alloc<false, _Tree_base_types<typename Traits::value_type, typename Traits::allocator_type> > {
    typedef _Tree_alloc<false, _Tree_base_types<typename Traits::value_type, typename Traits::allocator_type> > Mybase;
public:
    _Tree() : Mybase(typename Traits::allocator_type()) {}
    ~_Tree() { _Tidy(); }
    void _Tidy();
};
template<class K, class V, class C, class A, bool B> class _Tmap_traits {
public:
    typedef pair<const K, V> value_type;
    typedef A allocator_type;
};
template<class K, class V, class C, class A> class map : public _Tree<_Tmap_traits<K, V, C, A, false> > {
};
}

class IdScopeManager {
public:
    class LessGuid {};
    void PopulateIdScope(std::map<_GUID, tagMOD *, LessGuid, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > > *);
};

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
};

typedef void (__fastcall *ObjCallback)();

extern AccessControlled<ObjCallback, ValidateNoWorkerWrite> dbg_entry, pdb_end, obj_entry, obj_entryend,
    obj_initfunc, obj_mbyte, obj_setcurrent, obj_startcode, obj_stopcode, obj_fixup, obj_fixfaroffset48,
    obj_fix2faroffsets48, obj_fixTokenOffset, obj_fixoffset32nb, pob_end, pob_initrec, pob_comment,
    pob_outputsymbol, pob_funcptrreloc, pob_tokenfuncptrreloc;
extern AccessControlled<int, ValidateNoWorkerWrite> Msdos, Obj_name, P2IsCOM, CilToObjPass, Ltcg;
extern AccessControlled<char *, ValidateNoWorkerWrite> DGroupName;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) void *tls_854;
extern char g_10016768[], g_10027ae8[], g_10016770[];
extern const unsigned short g_10016688[];

void __fastcall enop_v();
void __fastcall enop_ul_psym_us();
void __fastcall enop_psym_psym_i_u();
long __fastcall enop_pinitil_psym_psym_i();
void __fastcall ob_nopsymbol();
void __fastcall sub_1011d7e0();
void __fastcall sub_100fdf80();
void __fastcall coff_initfunc();
void __fastcall CoffWriteMbyte();
void __fastcall coff_setsection();
void __fastcall CoffStartChecksum();
void __fastcall CoffStopChecksum();
void __fastcall coff_fixup();
void __fastcall coff_fixfaroffset48();
void __fastcall coff_fix2faroffsets48();
void __fastcall coff_fixTokenOffset();
void __fastcall coff_end();
void __fastcall coff_initrec();
void __fastcall coff_comment();
void __fastcall coff_symbol();
void __fastcall coff_funcptrreloc();
void __fastcall coff_tokenfuncptrreloc();
void __fastcall coff_start();
void __fastcall DbgInitModuleDebugInfo(tagMOD *);
void __fastcall DbgInitIdScopeManager(tagMOD *);
void __fastcall obj_add_comments();
tagILMAP *__fastcall ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
void __fastcall process_initil(tagILMAP *);
void __fastcall IlOpen(tagILMAP *, char *);
void __fastcall IlClose(tagILMAP *);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

// @ 0x100ffe40 open 51% layout: the profile puts the Obj_name==0 path at the end; ours falls into it, and the frame is not 8-aligned
void obj_start()
{
    DGroupName.value = Msdos.value ? g_10016768 : g_10027ae8;
    if (!Obj_name.value) {
        obj_entryend.value = enop_v;
        obj_setcurrent.value = enop_v;
        obj_fixoffset32nb.value = enop_v;
        obj_fixfaroffset48.value = enop_v;
        dbg_entry.value = enop_v;
        pdb_end.value = enop_v;
        obj_entry.value = enop_v;
        obj_initfunc.value = enop_v;
        obj_mbyte.value = enop_v;
        obj_fixup.value = enop_ul_psym_us;
        obj_fix2faroffsets48.value = enop_psym_psym_i_u;
        obj_fixTokenOffset.value = enop_ul_psym_us;
        obj_startcode.value = enop_v;
        obj_stopcode.value = enop_v;
        pob_end.value = enop_v;
        pob_initrec.value = (ObjCallback)enop_pinitil_psym_psym_i;
        pob_funcptrreloc.value = enop_psym_psym_i_u;
        pob_tokenfuncptrreloc.value = enop_psym_psym_i_u;
        pob_comment.value = enop_v;
        pob_outputsymbol.value = ob_nopsymbol;
        return;
    }
    dbg_entry.value = sub_1011d7e0;
    pdb_end.value = sub_100fdf80;
    obj_entry.value = enop_v;
    obj_entryend.value = enop_v;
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

    if (!P2IsCOM.value) {
        tls_850 = ModListHead.value;
        while (tls_850) {
            tls_854 = tls_850->context;
            if (tls_850->flags_388 & 2)
                obj_add_comments();
            tls_850 = tls_850->next;
        }
    }

    coff_start();
    tls_850 = ModListHead.value;
    while (tls_850) {
        tls_854 = tls_850->context;
        if ((tls_850->flags_388 & 2) && !CilToObjPass.value) {
            DbgInitModuleDebugInfo(tls_850);
            if (tls_850->flags_394 & 0x1000) {
                if (!(tls_850->flags_388 & 4)) {
                    if (Ltcg.value) {
                        process_initil(ModGetILMap(&tls_850->ilmap, tls_850->field_254, tls_850->field_258, 4));
                    } else {
                        tagILMAP *map = ModGetILMap(&tls_850->ilmap, tls_850->field_254, tls_850->field_258, 4);
                        IlOpen(map, g_10016770);
                        map = ModGetILMap(&tls_850->ilmap, tls_850->field_254, tls_850->field_258, 4);
                        if (!map->start)
                            assert(g_10016688, 0x825);
                        process_initil(ModGetILMap(&tls_850->ilmap, tls_850->field_254, tls_850->field_258, 4));
                        IlClose(ModGetILMap(&tls_850->ilmap, tls_850->field_254, tls_850->field_258, 4));
                    }
                }
            }
            DbgInitIdScopeManager(tls_850);
        }
        tls_850 = tls_850->next;
    }

    std::map<_GUID, tagMOD *, IdScopeManager::LessGuid, UTCPoolAllocator<4, std::pair<_GUID, tagMOD *> > > map;
    for (tls_850 = ModListHead.value; tls_850; tls_850 = tls_850->next) {
        tls_854 = tls_850->context;
        if ((tls_850->flags_388 & 2) && !CilToObjPass.value)
            tls_850->idScope->PopulateIdScope(&map);
    }
}

// ---------------------------------------------------------------------------
// imeta.obj: the strong assembly name of a metadata scope.
struct ASSEMBLYMETADATA {
    unsigned short usMajorVersion;  // 00
    unsigned short usMinorVersion;  // 02
    unsigned short usBuildNumber;   // 04
    unsigned short usRevisionNumber; // 06
    unsigned short *szLocale;       // 08
    unsigned long cbLocale;         // 0c
    unsigned long *rProcessor;      // 10
    unsigned long ulProcessor;      // 14
    void *rOS;                      // 18
    unsigned long ulOS;             // 1c
};

struct IMetaAssemblyImport {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetAssemblyProps(unsigned assembly, const void **publicKey, unsigned *publicKeyLen,
                                            unsigned *hashAlgId, unsigned short *name, unsigned nameLen,
                                            unsigned *nameOut, ASSEMBLYMETADATA *meta, unsigned *flags) = 0;
    virtual long __stdcall GetAssemblyRefProps(unsigned ref, const void **publicKey, unsigned *publicKeyLen,
                                               unsigned short *name, unsigned nameLen, unsigned *nameOut,
                                               ASSEMBLYMETADATA *meta, const void **hashValue,
                                               unsigned *hashValueLen, unsigned *refFlags) = 0;
};

struct tagCILMETASCOPE {
    char field_0[0x20];
    IMetaAssemblyImport *assembly;  // 20
};

extern unsigned short *g_103f9994;   // the buffer for the locale of the assembly
extern unsigned g_103f9998;          // its capacity, in wide characters
extern unsigned short g_1001a880[];  // "neutral"
extern unsigned short g_1001a890[];  // the format with a public key token
extern unsigned short g_1001a900[];  // the format with a public key
extern unsigned short g_1003a8c8[];  // ", ProcessorArchitecture=..."

namespace LegacyActivationShim {
unsigned int __fastcall StrongNameTokenFromPublicKey(unsigned char *, unsigned long,
                                                     unsigned char **, unsigned long *);
void __fastcall StrongNameFreeBuffer(unsigned char *);
}

char *__fastcall getmem(unsigned pool, unsigned size);
int __fastcall sub_1013d6d0(void *buffer, unsigned long size, unsigned short *out);
extern "C" __declspec(dllimport) int __cdecl _snwprintf_s(unsigned short *, unsigned, unsigned,
                                                         const unsigned short *, ...);
extern "C" __declspec(dllimport) int __cdecl wcsncpy_s(unsigned short *, unsigned, const unsigned short *, unsigned);
extern "C" __declspec(dllimport) int __cdecl wcscat_s(unsigned short *, unsigned, const unsigned short *);


