// cg.obj and cinfo.obj: entry-list ordering and native entry symbols.
#include "fesymbol.h"
#include "func.h"
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

struct tagCALLGRAPHEDGE;
struct tagSEGINFO;
struct tagCINFO;
struct tagGLOBALSTATE;

#pragma pack(push, 1)
#pragma pack(pop)

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;           // 0x04
    char field_8[4];
    tagCALLGRAPHEDGE *callees;   // 0x0c
    void *field_10;              // 0x10
    void *field_14;              // 0x14
    char field_18[0xb7];         // 0x18
    unsigned field_cf;           // 0xcf
    char field_d3[0x29];         // 0xd3
    unsigned flags_fc;           // 0xfc
};
#pragma pack(pop)

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    char field_4[8];
    tagCALLGRAPHNODE *callee;    // 0x0c
    char field_10[4];
    unsigned char field_14;      // 0x14
};

// What a symbol's field_c points at (fields read at 0x5e and 0x62).
#pragma pack(push, 1)
struct tagSEGINFO {
    char field_0[0x5e];
    tagSEGINFO *field_5e;
    char field_62;
};
#pragma pack(pop)

// What a symbol's field_54 points at: the per-symbol cinfo record.
struct tagCINFO {
    tagSYMBOL *entry;            // 0x00
    char field_4[0xc];
    void *field_10;              // 0x10
};

class CallGraph {
public:
    void AssignTopologicalNodeIndices();
};

extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;
void __fastcall SsrSortInitializerEvalOrder(tagSYMBOL *, tagSYMBOL *);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// Appends a symbol to a list that is being rebuilt.
static __forceinline void AppendEntry(tagSYMBOL *sym, tagSYMBOL *&first, tagSYMBOL *&tail)
{
    tagSYMBOL **link;
    if (tail) {
        link = &tail->next_80;
        *link = sym;
    } else {
        first = sym;
        link = &first;
    }
    tail = sym;
    sym->prevLink = link;
}

static __forceinline unsigned HasAttribute10(tagSYMBOL *sym)
{
    unsigned set = (sym->attributes >> 10) & 1;
    __assume(sym != 0);
    return set;
}

// Whether a symbol calls something that has no place in the order yet.
static __forceinline int CallsUnplaced(tagCALLGRAPHNODE *node)
{
    for (tagCALLGRAPHEDGE *edge = node->callees; edge; edge = edge->next) {
        if (!(edge->field_14 & 1)) {
            tagCALLGRAPHNODE *callee = edge->callee;
            if (!(callee->flags_fc & 0xc) && !HasAttribute10(callee->symbol))
                return 1;
        }
    }
    return 0;
}

// @ 0x10136260 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,43,23,24,25,26,30,31,32,35,36,45,46,34,47,37,27,38/39,40,42,41,33,28,44,29; speed off; frame align pad; counts entry=10000 fill @3=0 @4=1 @5=1 @6=99 @13=1 @14=99 @25=99 @26=1 @29=3 @30=2 @33=1 @34=99 @41=9 @42=1 @45=3 @46=1 @53=99 @54=1 @57=2 @58=3 @61=9 @62=1 @65=0 @66=1 @69=9 @70=1 @77=999 @78=1 @81=0 @82=1; reg _p$1#2 ebx; lines docs/forced/10136260.txt
void __fastcall CgBottomUpOrder(int sort)
{
    tagSYMBOL *first = 0;
    tagSYMBOL *tail = 0;
    tagSYMBOL *first2 = 0;
    tagSYMBOL *tail2 = 0;

    // Symbols without a node come first; the others lose their marks.
    tagSYMBOL **link = &Eentry_list.value;
    tagSYMBOL **p = link;
    tagSYMBOL *sym;
    while ((sym = *p) != 0) {
        tagCALLGRAPHNODE *node = sym->node;
        p = &sym->next_80;
        if (node) {
            node->flags_fc &= ~0xc;
            link = p;
        } else {
            *link = *p;
            if (tail) {
                tail->next_80 = sym;
                sym->prevLink = &tail->next_80;
            } else {
                first = sym;
                sym->prevLink = &first;
            }
            tail = sym;
        }
    }

    do {
        tagSYMBOL **link = &Eentry_list.value;
        sym = *link;
        while (sym) {
            tagSYMBOL **p = &sym->next_80;
            tagSYMBOL *next = *p;
            tagCALLGRAPHNODE *node = sym->node;
            if (CallsUnplaced(node)) {
                link = p;
            } else {
                *link = next;
                node->flags_fc &= ~8;
                node->flags_fc |= 4;
                if (sym->flags & 0x400000) {
                    AppendEntry(sym, first2, tail2);
                    sym->field_8d &= ~4;
                } else if (tail && !PogoMasterFlag.value && node->field_cf > 0x6978) {
                    // A large function goes to the front.
                    sym->next_80 = first;
                    first->prevLink = &sym->next_80;
                    first = sym;
                } else {
                    AppendEntry(sym, first, tail);
                }
            }
            sym = next;
        }
    } while (Eentry_list.value);

    if (tail)
        tail->next_80 = 0;
    Eentry_list.value = first;
    if (first)
        first->prevLink = &Eentry_list.value;
    if (tail2)
        tail2->next_80 = 0;
    tagSYMBOL *list = first2;
    _ReadWriteBarrier();                         // keeps `list` a copy: the original has it in a register to the end
    if (list) {
        if (sort) {
            SsrSortInitializerEvalOrder(list, tail);
        } else if (Eentry_list.value) {
            tail->next_80 = list;
            first2->prevLink = &tail->next_80;
        } else {
            Eentry_list.value = list;
            list->prevLink = &Eentry_list.value;
        }
    }
    if (CallGraphInstance.value)
        CallGraphInstance.value->AssignTopologicalNodeIndices();
}

// ---- CiCreateNativeEntrySymbol (cinfo.obj) ---------------------------------------------------

extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char *, unsigned, const char *);

struct tagGLOBALSTATE {
    char field_0[0x394];
    unsigned field_394;         // 0x394
    unsigned char flags_398;    // 0x398
};

struct tagSYMTAB;
enum tagMEMPOOL { MEMPOOL_4 = 4 };
enum PutSymFlags { PUTSYM_DEFAULT = 0 };
template <class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<long> ExtNumber;
extern tagSYMTAB Symtab0;

extern "C" long __cdecl _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)

char *getmem(unsigned pool, unsigned size);
bool __stdcall ConvertDName(const char *name, char *out, unsigned machine);
tagSYMBOL *dupsym(tagSYMBOL *, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
void SsrSegmap(tagSYMBOL *, int);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
tagCALLGRAPHNODE *CgAddNode(tagSYMBOL *, int);
char *pstrconcatdup(const char *left, const char *right, int);
tagSYMBOL *CiChangeManagedEntryToUnmanaged(tagSYMBOL *sym, tagSYMBOL *entry, int flag);

tagSYMBOL *__fastcall CiCreateNativeEntrySymbol(tagSYMBOL *sym, int);

// ---- WvmCheckFunc (mdmiscw.obj) --------------------------------------------------------------

struct tagCILMETASCOPE;

extern AccessControlled<int, ValidateNoWorkerWrite> DeferredDiagnosticPragma;

extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned long,
                                                                  const char *, int, wchar_t *, int);
void warning(int, unsigned, const wchar_t *, ...);
void assert(const char *, unsigned);
int WvmGetUnsupportedMSIL(tagFUNC *func);
int WvmGetUnsupportedNativeFromMSIL(tagFUNC *func);
void WvmMessage(int flags, int code, tagSYMBOL *sym);
int GetWarnLevel(int code);
void SetUserWarningLevel(short mod, short level);
void ResetUserWarningLevel(short mod, short level);
void IMetaDeleteMethodDef(tagCILMETASCOPE *scope, int, int);
void RemoveOrPatchReloc(tagSYMBOL *, unsigned, int, int);

int __fastcall WvmCheckFunc(tagFUNC *func);

