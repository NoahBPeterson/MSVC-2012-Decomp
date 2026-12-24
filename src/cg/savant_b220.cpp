// cg.obj and cinfo.obj: entry-list ordering and native entry symbols.

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

struct tagCALLGRAPHEDGE;
struct tagSEGINFO;
struct tagCINFO;
struct tagGLOBALSTATE;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    char *name;                  // 0x04
    tagGLOBALSTATE *field_8;     // 0x08
    tagSEGINFO *field_c;         // 0x0c
    char field_10[8];            // 0x10
    tagSYMBOL *field_18;         // 0x18
    int field_1c;                // 0x1c
    unsigned flags;              // 0x20
    unsigned field_24;           // 0x24
    unsigned field_28;           // 0x28
    char field_2c[8];            // 0x2c
    unsigned char field_34;      // 0x34
    char field_35;               // 0x35
    unsigned char field_36;      // 0x36
    char field_37[4];            // 0x37
    unsigned attributes;         // 0x3b
    char field_3f[0x15];         // 0x3f
    tagCINFO *cinfo;             // 0x54
    struct tagCALLGRAPHNODE *node; // 0x58
    unsigned field_5c;           // 0x5c
    char field_60[0x20];         // 0x60
    tagSYMBOL *next;             // 0x80
    tagSYMBOL **prevLink;        // 0x84
    unsigned field_88;           // 0x88
    char field_8c;               // 0x8c
    unsigned char field_8d;      // 0x8d
    char field_8e[4];            // 0x8e
    tagSYMBOL *entryData;        // 0x92
    char field_96[8];            // 0x96
    unsigned field_9e;           // 0x9e
    char field_a2[4];            // 0xa2
    unsigned field_a6;           // 0xa6
    char field_aa[8];            // 0xaa
    unsigned field_b2;           // 0xb2
};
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
        link = &tail->next;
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
        p = &sym->next;
        if (node) {
            node->flags_fc &= ~0xc;
            link = p;
        } else {
            *link = *p;
            if (tail) {
                tail->next = sym;
                sym->prevLink = &tail->next;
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
            tagSYMBOL **p = &sym->next;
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
                    sym->next = first;
                    first->prevLink = &sym->next;
                    first = sym;
                } else {
                    AppendEntry(sym, first, tail);
                }
            }
            sym = next;
        }
    } while (Eentry_list.value);

    if (tail)
        tail->next = 0;
    Eentry_list.value = first;
    if (first)
        first->prevLink = &Eentry_list.value;
    if (tail2)
        tail2->next = 0;
    tagSYMBOL *list = first2;
    _ReadWriteBarrier();                         // keeps `list` a copy: the original has it in a register to the end
    if (list) {
        if (sort) {
            SsrSortInitializerEvalOrder(list, tail);
        } else if (Eentry_list.value) {
            tail->next = list;
            first2->prevLink = &tail->next;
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
struct tagTLSBlock {
    char field_0[0x848];
    tagGLOBALSTATE *state;       // 0x848
};

struct tagSYMTAB;
enum tagMEMPOOL { MEMPOOL_4 = 4 };
enum PutSymFlags { PUTSYM_DEFAULT = 0 };
template <class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<long> ExtNumber;
extern tagSYMTAB Symtab0;

extern "C" long __cdecl _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)

extern __declspec(thread) char tls_8[];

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
extern char g_10016380[];        // the "__t2m@" prefix

tagSYMBOL *__fastcall CiCreateNativeEntrySymbol(tagSYMBOL *sym, int);

// ---- WvmCheckFunc (mdmiscw.obj) --------------------------------------------------------------

struct tagFUNC {
    tagSYMBOL *symbol;
};
struct tagCILMETASCOPE;
struct MdTls {
    char field_0[0x848];
    tagGLOBALSTATE *field_850;   // 0x850
    char field_854[0xdd24 - 0x854];
    tagSYMBOL *field_dd24;       // 0xdd24
    char field_dd28[0x12410 - 0xdd28];
    int field_12410;             // 0x12410
    char field_12414[4];
    unsigned field_12418;        // 0x12418
};

extern AccessControlled<int, ValidateNoWorkerWrite> DeferredDiagnosticPragma;
extern char g_100177cc[];
extern char g_1003b308[];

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

