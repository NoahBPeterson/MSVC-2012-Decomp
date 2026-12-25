// build: ltcg /O2
// RdrReadProc (reader.obj): reads one function: makes its tagFUNC and an empty flow graph, turns its IL into tuples, and
// runs the passes that belong to the reader.
extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" __declspec(dllimport) void __cdecl free(void *);
extern "C" __declspec(dllimport) void *__stdcall InterlockedPushEntrySList(void *head, void *entry);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
extern char g_103f9978[];                               // MEMALLO::FreedPools
char *getmem(unsigned pool, unsigned size);
enum tagMEMPOOL { MP_HEAP = 0, MP_FUNCTION = 3, MP_CONTEXTS = 28 };
void freemem(tagMEMPOOL pool);
__declspec(noreturn) void assert(const unsigned short *file, int line);
extern const unsigned short g_1002a820[];                 // L"...\\reader.c"
#define READER_C g_1002a820

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator const T &() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe, WpaBUPass, NoCodeGenPass;

class TupleType {
public:
    union {
        unsigned bits;                                  // bits 0..11: the size, 12..16: the base type
        struct { unsigned short size_ : 12, base_ : 4; };
        struct { unsigned size32 : 12, base32 : 5; };
    };
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType() {}
    __forceinline TupleType(int base, unsigned short size) { bits = (size & 0xfff) | (base << 12); }
    __forceinline unsigned short size() const { return size_; }   // masked twice
};

class BottomUpInformation {                             // at 0x50 of the call graph node
    char field_0[0x3b];
    unsigned char bit0 : 1, rest : 7;                   // 0x3b
    bool CanWriteRealValue();
    friend struct CallGraphNode;
public:
    void set_hasNoIEEE(bool);
};
#pragma pack(push, 1)
struct CallGraphNode {
    char field_0[0x50];
    BottomUpInformation bottomUp;                       // 0x50
    char field_8c[0xb3 - 0x8c];
    unsigned char flags_b3;                             // 0xb3
    char field_b4[0xf4 - 0xb4];
    unsigned short equivs, startEquivs;                 // 0xf4, 0xf6
    __forceinline void set_bit0(bool value) { if (bottomUp.CanWriteRealValue()) bottomUp.bit0 = value; }
};
class Tuple;
struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;                                  // 0x20
    char field_24[0x11];
    unsigned char kind;                                 // 0x35
    char field_36;
    Tuple *label;                                       // 0x37
    unsigned bits_0 : 17, isThunk : 1, bits_18 : 3, bit_21 : 1, bits_22 : 10;   // 0x3b
    char field_3f[0x58 - 0x3f];
    CallGraphNode *node;                                // 0x58
    union {
        unsigned flags_5c;                              // 0x5c
        struct { unsigned b0 : 8, b8 : 1, b9 : 1, b10 : 1, b11 : 21; };
    };
    unsigned field_60;
    unsigned codeOffset;                                // 0x64
    unsigned symbolOffset;                              // 0x68
    char field_6c[0xae - 0x6c];
    unsigned flags_ae;                                  // 0xae
};
#pragma pack(pop)

struct tagBLOCK;
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    char field_14[4];
    Tuple *prev;                                        // 0x18
    unsigned operandFlags;                              // 0x1c
    unsigned short line, field_22;                      // 0x20
    tagSYMBOL *sym;                                     // 0x24
    __forceinline Tuple(unsigned char k) : kind(k) {}
    static void Free(Tuple *);
};
class BlockTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagBLOCK *block;                                    // 0x28
    char field_2c[8];
    __forceinline BlockTuple() : Tuple(0x19) {}
};
class LabelTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_28;
    tagSYMBOL *symbol;                                  // 0x2c
    char field_30[0x10];
    __forceinline LabelTuple() : Tuple(0x1a) {}
};
struct ParameterInfo { char field_0[8]; unsigned flags; };
struct ParameterTuple { char field_0[0x3c]; ParameterInfo *info; };

struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    tagBLOCK *prev;                                     // 0x04
    char field_8[0x14];
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char field_24[0xb8 - 0x24];
    int number;                                         // 0xb8
    char field_bc[2];
    short field_be, field_c0;                           // 0xbe, 0xc0
    char field_c2[0xe0 - 0xc2];
};
struct tagFLOWGRAPH {
    tagBLOCK *first, *last;                             // 0x00
    int field_8, field_c;
    unsigned pool;                                      // 0x10
    unsigned blockSize;                                 // 0x14
    int field_18;
    tagBLOCK *freeBlocks;                               // 0x1c
    int field_20;
    char field_24[0x10];
};
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
    void *field_4;
    tagFLOWGRAPH *graph;                                // 0x08
    char field_c[0xc];
    char *labels;                                       // 0x18
    char field_1c[0xc];
    char *locBlk;                                       // 0x28
    char field_2c[0x1c];
    int field_48;                                       // 0x48
    char field_4c[0x98];
    unsigned e4_0 : 3, e4_3 : 1, e4_4 : 1, e4_5 : 1, e4_6 : 1, e4_7 : 1, e4_8 : 1, e4_9 : 12, e4_21 : 1, e4_22 : 1, e4_23 : 1,
             e4_24 : 1, e4_25 : 1, e4_26 : 1, e4_27 : 1, e4_28 : 4;            // 0xe4
    unsigned e8_0 : 1, e8_1 : 1, e8_2 : 1, e8_3 : 1, e8_4 : 10, e8_14 : 1, e8_15 : 16, e8_31 : 1;   // 0xe8
    char field_ec[0x20];
};
struct tagILMAP { char *current; unsigned base; unsigned field_8; };
struct tagFILEMAPLIST;
struct tagOBJMAPLIST;
struct tagMOD {
    char field_0[0x254];
    tagFILEMAPLIST *files;                              // 0x254
    tagOBJMAPLIST *objects;                             // 0x258
    char field_25c[0xc];
    tagILMAP symbolMap;                                 // 0x268
    tagILMAP codeMap;                                   // 0x274
    char field_280[0x394 - 0x280];
    unsigned m0 : 12, m12 : 1, m13 : 1, m14 : 18;       // 0x394
    unsigned char flags_398;                            // 0x398
};
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head;
};
struct Scope { int field_0; Scope *first; Scope *parent; };

// What the reader keeps for the exception regions while it reads a function.
namespace std {
struct __declspec(dllimport) _Container_base12 {
    _Container_base12();
    struct _Container_proxy *_Myproxy;
};
struct _Container_proxy {
    __forceinline _Container_proxy() : _Mycont(0), _Myfirstiter(0) {}
    const _Container_base12 *_Mycont;
    void *_Myfirstiter;
};
}
struct Deque : std::_Container_base12 {
    __forceinline Deque() : map(0), mapSize(0), offset(0), size(0)
    {
        std::_Container_proxy *p = (std::_Container_proxy *)getmem(MP_CONTEXTS, sizeof(std::_Container_proxy));
        _Myproxy = p;
        ::new(p) std::_Container_proxy;
        _Myproxy->_Mycont = this;
    }
    void *map;
    unsigned mapSize, offset, size;
};
struct Vector {
    void *first, *last, *end;
    __forceinline Vector() { first = 0; last = 0; end = 0; }
};
struct ReaderContext {
    Vector regions;                                     // 0x00
    Deque pending;                                      // 0x0c
    tagFUNC *func;                                      // 0x20
    bool field_24;                                      // 0x24
    tagILMAP *map;                                      // 0x28
    __forceinline ReaderContext(tagFUNC *f, tagILMAP *m) : func(f), map(m) { field_24 = false; }
    __forceinline void *operator new(unsigned size, tagMEMPOOL pool) throw() { return getmem(pool, size); }
};

struct PoolBlock { PoolBlock *next; unsigned size; };
struct Pool { PoolBlock *first; unsigned field_4, field_8, field_c, field_10; };
struct PoolState {
    Pool pools[47];                                     // 0x08
    char field_3ac[0x448 - 47 * 0x14];
    unsigned field_448[47], field_504[47], field_5c0[47];
};
struct PlainType {                                      // a TupleType without constructors, for a thread variable
    union {
        unsigned bits;
        struct { unsigned short size_ : 12, base_ : 4; };
        struct { unsigned size32 : 12, base32 : 5; };
    };
    __forceinline void operator=(const TupleType &type) { bits = type.bits; }
    __forceinline unsigned short size() const { unsigned short n = size_; __assume(n <= 0xfff); return n; }
};
// The thread block of the compiler from offset 8 on; the numbers count from its start.
struct ThreadState {
    PoolState memory;                                   // 0x8
    char field_684[0x7cc - 0x684];
    Tuple *freeBlocks;                                  // 0x7cc: free BlockTuples
    char field_7d0[0x7fc - 0x7d0];
    Tuple *freeLabels;                                  // 0x7fc: free LabelTuples
    char field_800[0x850 - 0x800];
    tagMOD *module;                                     // 0x850
    char field_854[0xdc48 - 0x854];
    int field_dc48;                                     // 0xdc48
    char field_dc4c[0xdc50 - 0xdc4c];
    int field_dc50;                                     // 0xdc50
    char field_dc54[0xdca0 - 0xdc54];
    PlainType type_dca0;                                // 0xdca0
    PlainType type_dca4;                                // 0xdca4
    char field_dca8[0xdcac - 0xdca8];
    int field_dcac;                                     // 0xdcac
    int field_dcb0;                                     // 0xdcb0
    char field_dcb4[0xdcb8 - 0xdcb4];
    int field_dcb8;                                     // 0xdcb8
    int line;                                           // 0xdcbc: the current line
    char field_dcc0[0xdcd0 - 0xdcc0];
    tagFUNC *func;                                      // 0xdcd0: the function that is read
    int field_dcd4;                                     // 0xdcd4
    char field_dcd8[0xdcf4 - 0xdcd8];
    int field_dcf4;                                     // 0xdcf4
    char field_dcf8[0xdd00 - 0xdcf8];
    int field_dd00;                                     // 0xdd00
    char field_dd04[0xdd2c - 0xdd04];
    int field_dd2c;                                     // 0xdd2c
    int field_dd30;                                     // 0xdd30
    int isEntryHelper;                                  // 0xdd34
    char field_dd38[0xf5f8 - 0xdd38];
    int field_f5f8;                                     // 0xf5f8
    char field_f5fc[0xf704 - 0xf5fc];
    char *labels;                                       // 0xf704
    char field_f708[0x1073c - 0xf708];
    int field_1073c;                                    // 0x1073c
    char field_10740[0x108bc - 0x10740];
    Scope *scope;                                       // 0x108bc
    int field_108c0;                                    // 0x108c0
    char field_108c4[0x108c8 - 0x108c4];
    Tuple *endLabel;                                    // 0x108c8: the label of the function's end
    unsigned char field_108cc;                          // 0x108cc
    char field_108cd[0x108d8 - 0x108cd];
    int field_108d8;                                    // 0x108d8
    ReaderContext *context;                             // 0x108dc
    char field_108e0[0x108e8 - 0x108e0];
    tagTUPSTACK *freeStacks;                            // 0x108e8: free stack entries
    char field_108ec[0x11580 - 0x108ec];
    int field_11580;                                    // 0x11580
    int field_11584;                                    // 0x11584
    char field_11588[0x123f4 - 0x11588];
    int field_123f4;                                    // 0x123f4
};
struct ThreadBlock { char field_0[8]; ThreadState state; };
__declspec(thread) ThreadBlock tls_0;
#define tls_8 tls_0.state
extern TupleType g_103ea4b0;

struct RefCounting {
private:
    static void __fastcall RemoveParameterBirthIfRequested(Tuple *);
    friend tagFUNC *__fastcall RdrReadProc(tagSYMBOL *);
};
namespace MoCOM { void OptimizeFunction(tagFUNC *); }
namespace InterProceduralExceptionOptimization { bool OptimizeFunction(tagFUNC *); }
int is_entrypoint_helper(tagSYMBOL *, int);
void LinResetInfo();
tagILMAP *ModGetILMap(tagILMAP *, tagFILEMAPLIST *, tagOBJMAPLIST *, int);
tagILMAP *ModGetPchData(tagMOD *);
void getsym(tagILMAP *, tagFUNC *);
tagSYMBOL *newlabel();
Tuple *RdrGetTuples(tagILMAP *, tagFUNC *, tagTUPSTACK **, Tuple *, int, int);
void RtcEmitInitialization();
unsigned SymGetMaxEquivClassCount();
void RdrFinalCleanup(tagFUNC *, Tuple *, int *, int);
void RdrGenerateThunk(tagFUNC *, void (*)(tagFUNC *, Tuple *));
void WvmMdMakeUnmanagedThunk(tagFUNC *, Tuple *);
void RdrSetLocBlk(tagFUNC *);
void PogoGenerateThunk(tagFUNC *);
long PogoFgComputeChecksum(tagFUNC *);
void WpaGenConstGlobInfoUse(tagFUNC *);
void WpaGenConstParamInfoUse(tagFUNC *);
void WpaGenRangeParamInfoUse(tagFUNC *);
void WpaMemorizeParamInfo(tagFUNC *);
void ECGDevirtualizeFunction(tagFUNC *);

// Values read through a reference are read again at each use; the lists of a module are never null.
static __forceinline tagMOD *const &ModuleRef() { tagMOD *const &m = tls_8.module; return m; }
static __forceinline tagOBJMAPLIST *Objects(tagMOD *m) { tagOBJMAPLIST *list = m->objects; __assume(list != 0); return list; }
static __forceinline tagFILEMAPLIST *Files(tagMOD *m) { tagFILEMAPLIST *list = m->files; __assume(list != 0); return list; }
static __forceinline Scope *const &ScopeRef() { Scope *const &c = tls_8.scope; return c; }
static __forceinline const int &DepthRef() { const int &d = tls_8.field_108d8; return d; }
static __forceinline BottomUpInformation *BottomUp(CallGraphNode *n) { __assume(n != 0); return &n->bottomUp; }

// Stand-ins for the callee's body and for its other caller (link-time code generation sees both): the address of
// noIEEE is written through but not kept, and the last argument is not always 0.
void CleanUpTuples(tagFUNC *, Tuple *, int);
bool HasIEEE(tagFUNC *);
__declspec(noinline) void RdrFinalCleanup(tagFUNC *f, Tuple *first, int *noIEEE, int later)
{
    CleanUpTuples(f, first, later);
    if (HasIEEE(f))
        *noIEEE = 0;
}
void OtherCleanup(tagFUNC *f, Tuple *first, int *noIEEE) { RdrFinalCleanup(f, first, noIEEE, 1); }

// freemem (0x10065f50), inlined for one pool.
static __forceinline void FreePool(int pool)
{
    PoolBlock *prev = 0;
    PoolBlock *first = tls_8.memory.pools[pool].first;
    for (PoolBlock *p = first; p;) {
        PoolBlock *next = p->next;
        if (p->size > 0xff8) {
            if (prev)
                prev->next = next;
            else
                first = next;
            free(p);
        } else {
            prev = p;
        }
        p = next;
    }
    if (prev) {
        while (first) {
            PoolBlock *next = first->next;
            InterlockedPushEntrySList(g_103f9978, first);
            first = next;
        }
    }
    tls_8.memory.pools[pool].first = 0;
    tls_8.memory.pools[pool].field_8 = 0;
    tls_8.memory.pools[pool].field_4 = 0;
    tls_8.memory.pools[pool].field_10 = 0;
    tls_8.memory.pools[pool].field_c = 0;
    tls_8.memory.field_448[pool] = 0;
    tls_8.memory.field_504[pool] = 0;
    tls_8.memory.field_5c0[pool] = 0;
}

// Site: one copy for each kind of tuple, because each has a profile of its own.
template<class T, int Site> static __forceinline T *AllocateTuple(Tuple *&list)
{
    Tuple *p = list;
    if (p) {
        list = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (Tuple *)getmem(MP_HEAP, sizeof(T));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) T;
}
static __forceinline BlockTuple *MakeBlock()
{
    BlockTuple *t = AllocateTuple<BlockTuple, 0>(tls_8.freeBlocks);
    t->opcode = 0x591;
    t->line = 0;
    return t;
}
static __forceinline Tuple *MakeLabel(tagSYMBOL *sym)
{
    LabelTuple *t = AllocateTuple<LabelTuple, 1>(tls_8.freeLabels);
    t->symbol = sym;
    t->opcode = 0x590;
    sym->label = t;
    t->line = 0;
    return t;
}
static __forceinline void InsertListAfter(Tuple *where, Tuple *list)
{
    Tuple *next = where->next;
    where->next = list;
    list->prev = where;
    if (next) {
        Tuple *last = list;
        while (Tuple *t = last->next)
            last = t;
        last->next = next;
        next->prev = last;
    }
}

static __forceinline tagFLOWGRAPH *MakeFlowGraph(unsigned pool)
{
    tls_8.field_dc50 = 0;
    tls_8.field_dc48 = 0;
    tagFLOWGRAPH *g = (tagFLOWGRAPH *)getmem(pool, sizeof(tagFLOWGRAPH));
    g->first = 0;
    g->last = 0;
    g->field_8 = 0;
    g->field_c = 0;
    g->pool = pool;
    g->blockSize = sizeof(tagBLOCK);
    g->field_18 = 0x38;
    g->freeBlocks = 0;
    g->field_20 = 0;
    return g;
}
static __forceinline tagBLOCK *const &LastBlock(tagFLOWGRAPH *g) { tagBLOCK *const &b = g->last; return b; }
static __forceinline tagBLOCK *AppendBlock(tagFLOWGRAPH *g)
{
    tagBLOCK *b = g->freeBlocks;
    if (b) {
        g->freeBlocks = b->next;
        memset(b, 0, g->blockSize);
    } else {
        b = (tagBLOCK *)getmem(g->pool, g->blockSize);
    }
    b->prev = LastBlock(g);
    if (g->first)
        LastBlock(g)->next = b;
    else
        g->first = b;
    g->last = b;
    return b;
}
// The graph of a function that has one block from `first` to `last`.
static __forceinline void BuildNullFlowGraph(tagFUNC *f, Tuple *first, Tuple *last)
{
    tagFLOWGRAPH *g = MakeFlowGraph(tls_8.field_dd30 ? 8 : 3);
    f->graph = g;
    tagBLOCK *b = AppendBlock(g);
    b->first = first;
    b->last = last;
    b->number = -1;
    b->field_be = 0;
    b->field_c0 = -1;
    ((BlockTuple *)first)->block = b;
    if (b->prev)
        b->prev->last = first;
}

// @ 0x10126e20 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,68,16,69,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,70,37,38,39,40,67,41,42,43,44,45,46,47,48,49,50,80,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,71,72,74,75,76,78,79,112,36,15,17,81,93,101,103,104,105,106,77,73,82,83,88,110,111,109,108,96,97,98,87,84,107,94,95,99,100,89,92,90,91,85,86,102/118,119,120,121,122,123,124,125,113,114,115,116,126,127,128,117,129; frame align on; prio t2436 58; reg _b8$1#1 eax; reg t2321#1 eax; reg t2388#1 esi; copyprop L130#10 off; order 13 13 < 14 < 15 < 16 < 17 < 18 < 19 < 20 < 21; conv ?CanWriteRealValue@BottomUpInformation@@AAE_NXZ dead=0; conv ?RdrGenerateThunk@@YIXPAUtagFUNC@@P6IX0PAVTuple@@@Z@Z dead=1; conv ?set_hasNoIEEE@BottomUpInformation@@QAEX_N@Z dead=1; counts entry=5060300 fill L4#1=3964500/1095800 L13#1=5040040/20260 L14#1=5050179/10121 L17#1=5050179/10121 L18#1=5050179/10121 L20#1=0/5060300 L20#2=5060300/0 L22#1=5050179/10121 L23#1=5050179/10121 L37#1=5060300/0 L42#1=5050179/10121 L43#1=10121/0 L51#1=364536/4685643 L52#1=4676272/9371 L62#1=5040079/10100 L69#1=4948072/6614728 @151=102107 @152=4948072 L73#1=5040079/10100 L91#1=10100/5040079 L91#2=4826941/213138 L91#3=212712/426 L94#1=10100/5040079 L98#1=5040079/10100 L102#1=364536/4685643 L102#2=9371/4676272 L102#3=4676272/0 L108#1=5040079/10100 L108#2=10080/20 L114#1=3956570/1093609 L117#1=13395/1080214 L119#1=1091422/2187 L124#1=5040079/13327770 @355=10100 @356=5040079 L128#1=3956570/1093609 L131#1=5040079/10100 L136#1=10100/5040079 L137#1=5029999/10080 L146#2=4666919/9353 L148#1=5029999/10080 L150#1=3948657/1091422 L156#1=5050179/0; lines docs/forced/10126e20.txt
tagFUNC *__fastcall RdrReadProc(tagSYMBOL *sym)
{
    tagTUPSTACK *stack = 0;

    if (!tls_8.field_dd30)
        tls_8.isEntryHelper = is_entrypoint_helper(sym, 0);

    tagFUNC *f = (tagFUNC *)getmem(MP_HEAP, sizeof(tagFUNC));
    tls_8.func = f;
    f->symbol = sym;
    f->labels = getmem(MP_HEAP, 0x1000);
    int b8 = sym->b8;                                   // through a variable: else one shift instead of two
    f->e4_21 = b8;
    f->e4_23 = sym->flags_5c & 0x200 ? 1 : 0;
    f->e4_26 = sym->field_20 & 0x1000 ? 1 : 0;
    int b10 = sym->b10;
    f->e4_24 = b10;
    f->e4_27 = sym->flags_5c & 0x80000 ? 1 : 0;
    f->e4_3 = sym->flags_5c & 0x200000 ? 1 : 0;
    f->e4_5 = tls_8.module->m13;
    if (FWvmSafe || (tls_8.module->flags_398 & 4))
        f->e8_14 = 1;
    f->e8_1 = sym->flags_5c & 0x8000 ? 1 : 0;
    if (tls_8.module->m12)
        f->locBlk = getmem(MP_HEAP, 0x18);
    tls_8.field_dcac = 1;
    tls_8.field_dcb0 = 0;
    tls_8.line = 0;
    LinResetInfo();
    f->field_48 = 0;
    tls_8.field_dcb8 = 0;

    Tuple *first = MakeBlock();
    Tuple *last = MakeBlock();
    InsertListAfter(first, last);
    BuildNullFlowGraph(f, first, last);

    if (sym->flags_ae & 0x400) {
        PogoGenerateThunk(f);
        return f;
    }
    int isThunk = sym->isThunk;
    if (isThunk) {
        if (tls_8.module->flags_398 & 1)
            assert(READER_C, 0x103);
        RdrGenerateThunk(f, WvmMdMakeUnmanagedThunk);
        return f;
    }

    CallGraphNode *node = f->symbol->node;
    tls_8.field_11584 = 0;
    if (node) {
        if (WpaBUPass)
            node->startEquivs = node->equivs;
        else
            tls_8.field_11584 = node->equivs;
    }
    tls_8.field_11580 = 0;
    tls_8.scope = (Scope *)getmem(MP_HEAP, sizeof(Scope));

    tagILMAP map;
    const tagILMAP *source;
    if (sym->flags_5c & 1)
        source = ModGetPchData(tls_8.module);
    else
        source = ModGetILMap(&ModuleRef()->symbolMap, Files(tls_8.module), Objects(ModuleRef()), 1);
    map = *source;
    map.current = (char *)(sym->symbolOffset + map.base);
    getsym(&map, f);
    while (tls_8.scope->parent)
        tls_8.scope = ScopeRef()->parent;
    tls_8.scope = tls_8.scope->first;
    tls_8.field_108c0 = 0;
    if (sym->flags_5c & 1)
        source = ModGetPchData(tls_8.module);
    else
        source = ModGetILMap(&ModuleRef()->codeMap, Files(tls_8.module), Objects(ModuleRef()), 2);
    map = *source;
    map.current = (char *)(sym->codeOffset + map.base);
    tls_8.field_dd2c = 1;

    char *labels = tls_8.labels;
    tls_8.labels = f->labels;
    tagSYMBOL *end = newlabel();
    tls_8.labels = labels;
    tls_8.endLabel = MakeLabel(end);
    ((LabelTuple *)tls_8.endLabel)->symbol->kind = 0x1f;
    tls_8.field_108cc = 0;
    tls_8.type_dca0 = g_103ea4b0;
    tls_8.type_dca4 = TupleType(4, tls_8.type_dca0.size());
    tls_8.field_108d8 = 0;
    if (f->e8_1 || (f->e4_21 && tls_8.field_123f4))
        f->e4_5 = 0;

    tls_8.context = new(MP_CONTEXTS) ReaderContext(f, &map);
    RdrGetTuples(&map, f, &stack, first, -1, 1);
    tls_8.field_dcb0 = 0;
    tls_8.line = 0;
    if (tls_8.field_dcd4)
        RtcEmitInitialization();
    tls_8.type_dca0 = TupleType(1, tls_8.type_dca0.size());
    tls_8.type_dca4 = TupleType(2, tls_8.type_dca0.size());
    if (tls_8.field_dcf4 && !FWvmSafe && SymGetMaxEquivClassCount() > 10000) {
        tls_8.field_dd00 = 1;
        tls_8.field_dcf4 = 0;
    }
    int noIEEE = 1;
    RdrFinalCleanup(f, first, &noIEEE, 0);
    if (tls_8.field_108d8 && DepthRef() > 16) {
        if (!(f->symbol->flags_5c & 0x40000) && !f->e4_6)
            assert(READER_C, 0x195);
        f->e8_3 = 1;
    }

    if (!tls_8.field_dd30) {
        if (noIEEE)
            BottomUp(sym->node)->set_hasNoIEEE(true);
        bool value = !f->e4_7;
        sym->node->set_bit0(value);
        if (NoCodeGenPass)
            sym->bit_21 = !f->e4_8;
    }
    tls_8.field_dcb0 = 0;
    tls_8.line = 0;
    while (tls_8.freeStacks) {
        Tuple::Free(tls_8.freeStacks->head);
        tls_8.freeStacks = tls_8.freeStacks->next;
    }
    if (!tls_8.field_dd30)
        freemem((tagMEMPOOL)8);
    FreePool(MP_CONTEXTS);
    if (tls_8.module->m12)
        RdrSetLocBlk(f);
    tls_8.field_f5f8 = 0;
    tls_8.field_dd2c = 0;

    if (!NoCodeGenPass) {
        if (tls_8.module->flags_398 & 8) {
            for (Tuple *t = f->graph->first->first; t; t = t->next) {
                if (t->opcode == 0x579 && (((ParameterTuple *)t)->info->flags & 0x200))
                    RefCounting::RemoveParameterBirthIfRequested(t);
            }
        }
        WpaGenConstGlobInfoUse(f);
        MoCOM::OptimizeFunction(f);
        CallGraphNode *n = sym->node;
        if (n && (n->flags_b3 & 2))
            ECGDevirtualizeFunction(f);
        if (InterProceduralExceptionOptimization::OptimizeFunction(f))
            f->e8_31 = 1;
        if (!tls_8.field_dd30) {
            WpaGenConstParamInfoUse(f);
            WpaGenRangeParamInfoUse(f);
            WpaMemorizeParamInfo(f);
        }
    }
    if (tls_8.field_1073c)
        PogoFgComputeChecksum(f);
    return f;
}
