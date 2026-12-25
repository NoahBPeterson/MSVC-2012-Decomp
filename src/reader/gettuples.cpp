// build: /O2
// RdrGetTuples (reader.obj): reads IL expressions from the front end and turns them into tuples on the reader's stack.

extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }

enum tagMEMPOOL { MP_HEAP = 0, MP_FUNCTION = 3, MP_CONTEXTS = 28 };
enum RDRFUNCTYPE { RFT_NORMAL = 0, RFT_CONSTRUCTOR = 1, RFT_VIRTUAL = 2, RFT_THUNK = 4 };
enum p1opcodes_e {
    P1_NOP = 1,
    P1_ADD = 2,
    P1_SUB = 3,
    P1_MUL = 4,
    P1_LSH = 5,
    P1_RSH = 6,
    P1_NEG = 8,
    P1_MOD = 9,
    P1_XOR = 10,
    P1_BAND = 11,
    P1_BOR = 12,
    P1_DIV = 13,
    P1_PREINC = 14,
    P1_ADDEQ = 15,
    P1_NOT = 0x1a,
    P1_ANDAND = 0x1b,
    P1_OROR = 0x1c,
    P1_EQ = 0x1f,
    P1_NE = 0x20,
    P1_LT = 0x21,
    P1_LE = 0x22,
    P1_GT = 0x23,
    P1_GE = 0x24,
    P1_NAME = 0x26,
    P1_FIELD = 0x27,
    P1_INDEX = 0x28,
    P1_LABEL = 0x29,
    P1_NOP_2A = 0x2a,
    P1_NOP_2B = 0x2b,
    P1_INDIR = 0x2c,
    P1_EXTRACT = 0x30,
    P1_ASSIGN = 0x32,
    P1_CONST = 0x33,
    P1_DEREF = 0x34,
    P1_POSTINC = 0x35,
    P1_POSTDEC = 0x36,
    P1_COMMA = 0x37,
    P1_BRTRUE = 0x38,
    P1_BRFALSE = 0x39,
    P1_GOTO = 0x3a,
    P1_SWITCH = 0x3b,
    P1_CASE = 0x3c,
    P1_CASERANGE = 0x3d,
    P1_CALL = 0x3e,
    P1_INTRIN = 0x40,
    P1_RETURN = 0x41,
    P1_QUESTION = 0x42,
    P1_NOP_43 = 0x43,
    P1_STMT = 0x44,
    P1_ENTRY = 0x46,
    P1_EXIT = 0x47,
    P1_EOEXPR = 0x4b,
    P1_ENDBLK = 0x4c,
    P1_PRAGMA = 0x4f,
    P1_SCOPESTART = 0x53,
    P1_SCOPEEND = 0x54,
    P1_ARG = 0x55,
    P1_FILENAME = 0x56,
    P1_ADDR = 0x59,
    P1_INSERT = 0x5a,
    P1_PUSHSTATE = 0x5c,
    P1_POPSTATE_A = 0x5d,
    P1_POPSTATE_B = 0x5e,
    P1_EXC_60 = 0x60,
    P1_EXC_61 = 0x61,
    P1_EXC_62 = 0x62,
    P1_ZERO = 0x66,
    P1_INTCONST = 0x67,
    P1_REFADDR = 0x68,
    P1_COND_MOVE = 0x77,
    P1_SUB_CHECK = 0x8b,
    P1_EH_BEGIN = 0x8d,
    P1_EH_END = 0x8e,
    P1_EH_8F = 0x8f,
    P1_EH_90 = 0x90,
    P1_CTOR = 0x99,
    P1_VIRTCALL = 0x9a,
    P1_TEMP = 0x9b,
    P1_THUNK = 0x9d,
    P1_CAST_CHK = 0xa0,
    P1_TEXTCONST = 0xa2,
    P1_SYMNAME = 0xb9,
    P1_NAME_BA = 0xba,
    P1_FUNC_SYM = 0xbb,
    P1_OVERFLOW = 0xbc,
    P1_CALL_BD = 0xbd
};

enum {
    TY_FLOAT = 5,
    TY_STRUCT = 6,
    TY_VECTOR = 7
};

enum {
    OP_INTCONST = 0x4f7,
    OP_CODEADDR = 0x506,
    OP_LOAD = 0x50d,
    OP_EXTRACT_F = 0x50f,
    OP_ASSIGN_TMP = 0x510,
    OP_VOL_ADDR = 0x511,
    OP_NEG = 0x516,
    OP_PREINC = 0x515,
    OP_ADDR = 0x517,
    OP_ADD = 0x52c,
    OP_SUB = 0x52d,
    OP_MUL = 0x52e,
    OP_MOD = 0x530,
    OP_BAND = 0x531,
    OP_BOR = 0x532,
    OP_DIV = 0x533,
    OP_LSH = 0x534,
    OP_RSH = 0x535,
    OP_XOR = 0x537,
    OP_SHIFT = 0x53d,
    OP_BRANCH = 0x546,
    OP_GOTO = 0x547,
    OP_CALL_SITE = 0x54d,
    OP_NOP = 0x54e,
    OP_EH_6D = 0x56d,
    OP_EH_6E = 0x56e,
    OP_EH_6F = 0x56f,
    OP_EH_73 = 0x573,
    OP_EH_74 = 0x574,
    OP_EXC_7A = 0x57a,
    OP_EXC_7D = 0x57d,
    OP_EXC_7E = 0x57e,
    OP_EH_86 = 0x586,
    OP_CAST_END = 0x58d,
    OP_CAST_BEGIN = 0x58e,
    OP_LABEL = 0x590,
    OP_EXIT = 0x593,
    OP_PRAGMA_START = 0x598,
    OP_PRAGMA_END = 0x599
};

enum {
    INTRIN_OVF = 0xbb6
};

struct tagILMAP;
struct tagRICHTYPE;
struct s_realt;
struct casenode_st;
class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned Size() const { return bits & 0xfff; }
    __forceinline unsigned short ShortSize() const { return (unsigned short)bits & 0xfff; }
    __forceinline bool operator==(const TupleType &other) const { return bits == other.bits; }
};

struct RichTypeEntry {
    char field_0[4];
    unsigned char kind;                                 // 0x04
    char field_5[0x0b];
    struct Inner {
        char field_0[9];
        struct Payload {
            char field_0[4];
            tagRICHTYPE *type;                          // 0x04
        } *ptr;                                         // 0x09
        int tag;                                        // 0x0d
    } *inner;                                           // 0x10
};

struct HashNode {
    HashNode *next;                                     // 0x00
    char field_4[4];
    unsigned key;                                       // 0x08
    tagRICHTYPE *value;                                 // 0x0c
};

struct HashBucket {
    HashNode *first;                                    // 0x00
    HashNode *last;                                     // 0x04
};

struct RichTypeMap {
    HashNode *head;                                     // 0x00
    char field_4[4];
    HashBucket *buckets;                                // 0x08
    char field_c[8];
    unsigned mask;                                      // 0x14
    unsigned maxIdx;                                    // 0x18

    struct Iterator {
        HashNode *node;
    };

    __declspec(noinline) Iterator *lower_bound(Iterator *out, const unsigned &key);
    __forceinline tagRICHTYPE *Find(unsigned key)
    {
        Iterator it;
        lower_bound(&it, key);
        if (it.node == head)
            return 0;
        return it.node->value;
    }
    __forceinline tagRICHTYPE *FindInline(unsigned key)
    {
        unsigned h = 0x811c9dc5u;
        const unsigned char *p = (const unsigned char *)&key;
        h = (h ^ p[0]) * 0x1000193u;
        h = (h ^ p[1]) * 0x1000193u;
        h = (h ^ p[2]) * 0x1000193u;
        h = (h ^ p[3]) * 0x1000193u;
        unsigned bucket = h & mask;
        if (bucket >= maxIdx)
            bucket -= ((mask >> 1) + 1);
        HashNode *cur = buckets[bucket].first;
        HashNode *end = (buckets[bucket].first == head) ? head : *(HashNode **)buckets[bucket].last;
        while (cur != end) {
            if (cur->key == key)
                return cur->value;
            cur = cur->next;
        }
        return 0;
    }
};

struct tagMOD {
    char field_0[0x354];
    int hasRichTypes;                                   // 0x354
    char field_358[0x396 - 0x358];
    unsigned char flags_396;                            // 0x396
    char field_397;
    unsigned char flags_398;                            // 0x398
    char field_399[0x3a0 - 0x399];
    RichTypeMap *richTypes;                             // 0x3a0
};

#pragma pack(push, 1)
struct CallGraphNode {
    char field_0[0xb3];
    unsigned char flags_b3;                             // 0xb3
};

struct tagSYMBOL {
    char field_0[0x08];
    int field_8;                                        // 0x08
    int field_c;                                        // 0x0c
    char field_10[0x20 - 0x10];
    unsigned flags_20;                                  // 0x20
    char field_24[0x30 - 0x24];
    tagRICHTYPE *richType;                              // 0x30
    unsigned char kind;                                 // 0x34
    char field_35[2];
    Tuple *label;                                       // 0x37
    char field_3b[4];
    int refCount;                                       // 0x3f
    unsigned char flags_42;                             // 0x42 (overlaps refCount end? padded to 0x43)
    char field_44[0x58 - 0x44];
    CallGraphNode *cgNode;                              // 0x58
};
#pragma pack(pop)

struct tagSYM {
    char field_0[8];
    unsigned char kind;                                 // 0x08
    unsigned char flags_9;                              // 0x09
    unsigned char flags_a;                              // 0x0a
    unsigned char flags_b;                              // 0x0b
    char field_c[0x18 - 0x0c];
    Tuple *def;                                         // 0x18
    char field_1c[0x30 - 0x1c];
    tagRICHTYPE *richType;                              // 0x30
    char field_34[4];
    unsigned flags_38;                                  // 0x38
};

struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
    char field_4[0x68 - 0x04];
    int field_68;                                       // 0x68
    char field_6c[0xe4 - 0x6c];
    unsigned flags_e4;                                  // 0xe4
    unsigned flags_e8;                                  // 0xe8
};

struct tagILTREE;
struct tagNODE {
    int op;                                             // 0x00
    unsigned typeBits;                                  // 0x04
    unsigned id;                                        // 0x08
    unsigned short flags;                               // 0x0c
    char field_e[2];
    unsigned size;                                      // 0x10
    char field_14[4];
    __int64 ival;                                       // 0x18
    char field_20[8];
    tagSYMBOL *sym;                                     // 0x28
    int field_2c;                                       // 0x2c
    unsigned char align;                                // 0x30
    char field_31[3];
    tagILTREE *tree;                                    // 0x34
    __forceinline TupleType Type() const { TupleType t; t.bits = typeBits; return t; }
};

struct tagILTREE {
    int op;                                             // 0x00
    tagILTREE *parent;                                  // 0x04
    tagNODE *node;                                      // 0x08
    tagILTREE *left;                                    // 0x0c
    tagILTREE *right;                                   // 0x10
    int field_14;                                       // 0x14
};

struct BranchList {
    int field_0;
    BranchList *next;                                   // 0x04
    int field_8[2];
    Tuple *branch;                                      // 0x10
    BranchList *tail;                                   // 0x14
};

struct ExcData {
    unsigned lo;                                        // 0x00
    tagSYMBOL *sym;                                     // 0x04
    int hi;                                             // 0x08
    char field_c[0x1c - 0x0c];
};

#pragma pack(push, 4)
struct casenode_st {
    casenode_st *next;                                  // 0x00
    char field_4[4];
    __int64 lo;                                         // 0x08
    __int64 hi;                                         // 0x10
    Tuple *label;                                       // 0x18
    char field_1c[0x48 - 0x1c];
};

struct Scope {
    int field_0;
    Scope *child;                                       // 0x04
    Scope *parent;                                      // 0x08
};

struct PoolBlock {
    PoolBlock *next;                                    // 0x00
    unsigned size;                                      // 0x04
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *__fastcall operator new(unsigned size, tagMEMPOOL pool);
public:
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char allocFlags;                           // 0x0e
    unsigned char condition;                            // 0x0f
    TupleType type;                                     // 0x10
    int field_14;                                       // 0x14
    Tuple *prev;                                        // 0x18
    unsigned operandFlags;                              // 0x1c
    unsigned short line;                                // 0x20
    unsigned short field_22;                            // 0x22
    union {
        tagSYM *sym;
        tagSYMBOL *symbol;
        unsigned char isEndPragma;
    };                                                  // 0x24
    union {
        __int64 ival;                                   // 0x28
        tagFUNC *func;
        unsigned long pragmaVal;
        struct {
            int field_28;
            tagSYMBOL *labelSym;                        // 0x2c
        };
    };
    union {
        Tuple *src;                                     // 0x30
        BranchList *branchList;                         // 0x30
    };
    Tuple *dst;                                         // 0x34
    int field_38;                                       // 0x38
    union {
        ExcData *exc;                                   // 0x3c
        Tuple *target;                                  // 0x3c
    };
    char field_40[0x48 - 0x40];

    static __forceinline void *operator new(unsigned, void *p) { return p; }
    __forceinline Tuple(unsigned char k) : kind(k) {}

    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static int CmpLeafs(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *CopyList(Tuple *);
    static __int64 FixIval(__int64, TupleType);
    static void Free(Tuple *);
    static void FreeList(Tuple *);
    static Tuple *GetListTail(Tuple *);
    static int HasVolatile(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeBlock();
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakeFloatConst(TupleType, s_realt *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakePragma(unsigned long);
    static Tuple *MakeTextConst(char *);
    static Tuple *MakeTmpIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short,
                                   void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUserAddr(tagSYMBOL *);
    static void MarkAsManagedPtrType(Tuple *);
    static void Remove(Tuple *, int);
    static __forceinline Tuple *NewTuple(unsigned char k, unsigned size)
    {
        return new (operator new(size, MP_HEAP)) Tuple(k);
    }
    static void Unlink(Tuple *);
    static Tuple *UseLeaf(Tuple *);
};
#pragma pack(pop)

struct tagTUPSTACK {
    tagTUPSTACK *next;                                  // 0x00
    Tuple *head;                                        // 0x04
    Tuple *tail;                                        // 0x08
    unsigned short flags;                               // 0x0c
    unsigned short field_e;                             // 0x0e
    Tuple *extra;                                       // 0x10
    tagTUPSTACK *prelist;                               // 0x14
    tagTUPSTACK *postlist;                              // 0x18
};

char *getmem(unsigned pool, unsigned size);

namespace std {
class __declspec(dllimport) _Lockit {
public:
    _Lockit(int);
    ~_Lockit();
};
struct ContainerBase;
struct ContainerProxy { ContainerBase *container; };
struct __declspec(dllimport) ContainerBase {
    ContainerProxy *proxy;
    void _Orphan_all();
};
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
template<class T> struct Vec : public _Container_base0 {
    T *first, *last, *end;
    __declspec(noinline) bool empty() const;
    __declspec(noinline) void _Xlen() const;
    __declspec(noinline) void _Reserve(unsigned count);
    static __declspec(noinline) void _Construct(T *dst, const T &val);
    __forceinline T &back() { return *(last - 1); }
    __forceinline void pop_back() { if (first != last) --last; }
    __forceinline void push_back(const T &val)
    {
        if (&val < last && first <= &val) {
            unsigned idx = (unsigned)(&val - first);
            if (last == end) _Reserve(1);
            _Construct(last, first[idx]);
        } else {
            if (last == end) _Reserve(1);
            if (last) *last = val;
        }
        ++last;
    }
    __forceinline void push_back_inline_reserve(const T &val)
    {
        if (&val < last && first <= &val) {
            unsigned idx = (unsigned)(&val - first);
            if (last == end) _Reserve(1);
            _Construct(last, first[idx]);
        } else {
            if (last == end) {
                unsigned sz = (unsigned)(last - first);
                if (0x3fffffffu - sz < 1)
                    _Xlen();
                unsigned cap = (unsigned)(end - first);
                unsigned need = sz + 1;
                unsigned next = (0x3fffffffu - (cap >> 1) < cap) ? 0 : (cap + (cap >> 1));
                if (next < need)
                    next = need;
                T *buf = (T *)getmem(MP_CONTEXTS, next * sizeof(T));
                for (unsigned i = 0; i < sz; ++i)
                    buf[i] = first[i];
                _Orphan_all();
                first = buf;
                last = buf + sz;
                end = buf + next;
            }
            if (last) *last = val;
        }
        ++last;
    }
};
template<class T> struct Deque : public ContainerBase {
    enum { BLOCK = 4 };
    T **map;
    unsigned mapSize, offset, size;
    __declspec(noinline) void _Growmap(unsigned count);
    __forceinline bool empty() const { return size == 0; }
    __forceinline T &back()
    {
        unsigned at = offset + size - 1;
        unsigned block = at / BLOCK;
        __assume(block < 0x40000000);
        return map[(mapSize - 1) & block][at % BLOCK];
    }
    __forceinline void pop_back()
    {
        if (size != 0 && --size == 0)
            offset = 0;
    }
    __forceinline void push_front(T val)
    {
        proxy->container->_Orphan_all();
        if ((offset % BLOCK) == 0 && mapSize <= (size + BLOCK) / BLOCK)
            _Growmap(1);
        offset &= (mapSize * BLOCK - 1);
        unsigned newOff = (offset == 0) ? (mapSize * BLOCK - 1) : (offset - 1);
        unsigned block = (newOff / BLOCK) & (mapSize - 1);
        if (!map[block])
            map[block] = (T *)getmem(MP_CONTEXTS, 0x10);
        map[block][newOff % BLOCK] = val;
        offset = newOff;
        ++size;
    }
};
}

class ILReader {
public:
    std::Vec<tagILTREE *> exprStack;                    // 0x00
    std::Deque<tagNODE *> unread;                       // 0x0c
    unsigned curOffset;                                 // 0x20
    unsigned char atEof;                                // 0x24
    char field_25[3];
    unsigned char **streamPos;                          // 0x28

    tagILTREE *RdrReadNextILExpression();
};

struct ReaderState {
    char field_8[0x230 - 8];
    PoolBlock *poolHead;                                // 0x230
    unsigned char *poolCur;                             // 0x234
    unsigned poolRem;                                   // 0x238
    unsigned char *poolAltCur;                          // 0x23c
    unsigned poolAltRem;                                // 0x240
    char field_244[0x76c - 0x244];
    Tuple *freeBranchList;                              // 0x76c
    char field_770[0x7ac - 0x770];
    Tuple *freeSmall;                                   // 0x7ac (0x2c)
    char field_7b0[0x7bc - 0x7b0];
    Tuple *freeMed;                                     // 0x7bc (0x30)
    char field_7c0[0x7fc - 0x7c0];
    Tuple *freeLabel;                                   // 0x7fc (0x40)
    char field_800[0x81c - 0x800];
    Tuple *freeBranch;                                  // 0x81c (0x48)
    char field_820[0x850 - 0x820];
    tagMOD *curMod;                                     // 0x850
    char field_854[0xdcb0 - 0x854];
    int field_dcb0;                                     // 0xdcb0
    char field_dcb4[0xdcbc - 0xdcb4];
    int line;                                           // 0xdcbc
    char field_dcc0[0xdce0 - 0xdcc0];
    int skipToArg;                                      // 0xdce0
    char field_dce4[0x1073c - 0xdce4];
    int pogoActive;                                     // 0x1073c
    char field_10740[0x108bc - 0x10740];
    Scope *scope;                                       // 0x108bc
    unsigned long curScopeId;                           // 0x108c0
    char field_108c4[0x108c8 - 0x108c4];
    Tuple *endLabel;                                    // 0x108c8
    unsigned char endLabelIsInsert;                     // 0x108cc
    char field_108cd[0x108d0 - 0x108cd];
    Tuple *ehParent;                                    // 0x108d0
    Tuple *ehTail;                                      // 0x108d4
    char field_108d8[0x108dc - 0x108d8];
    ILReader *reader;                                   // 0x108dc
    tagNODE *curNode;                                   // 0x108e0
    int curEntryVal;                                    // 0x108e4
    tagTUPSTACK *freeStacks;                            // 0x108e8
    casenode_st *caseList;                              // 0x108ec
    char field_108f0[0x1154c - 0x108f0];
    unsigned short *fileName;                           // 0x1154c
    int lineNum;                                        // 0x11550
    char field_11554[0x123f4 - 0x11554];
    int disableOverflow;                                // 0x123f4
};

struct ThreadBlock {
    char field_0[8];
    ReaderState state;
};

extern __declspec(thread) ThreadBlock tls_0;
#define tls_s tls_0.state

struct ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator const T &() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;
extern AccessControlled<int, ValidateNoWorkerWrite> SymbolRichTypesPopulated;

extern const unsigned short Expdat_nodeattrib[];
extern const unsigned char TupCCInverse[];
extern TupleType g_103ea4b0;                            // pointer
extern TupleType g_103ea4bc;                            // int
extern TupleType g_103ea4cc;                            // untyped
extern unsigned g_103e81d4;                             // default node type
extern const unsigned short g_100187b0[];               // node.cpp
extern const unsigned short g_1001a718[];               // vlines.c
extern const unsigned short g_1002a820[];               // reader.c

namespace MEMALLO { PoolBlock *GetPool(); }
namespace TypeSystem {
    class Builder {
    public:
        int ShouldBuildTypes(tagMOD *);
    };
    extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
    tagRICHTYPE *GetType(tagMOD *, unsigned);
}
unsigned long MapOpcode(unsigned long);

char *getmem(unsigned pool, unsigned size);
tagNODE *getattrib(tagILMAP *ilmap, p1opcodes_e op, tagFUNC *func, tagNODE *node);
void assert(const unsigned short *file, int line);
void fatal(int code, ...);
int iltype(TupleType);
int InDPStubProcessing();
tagSYMBOL *do_allotemp(tagFUNC *, unsigned long, int, int, int, int);
void GSMakeArrayPad(tagFUNC *);
void ECGAddUnsafeCastInvadingType(tagRICHTYPE *, tagRICHTYPE *, int, CallGraphNode *);
Tuple *SwGenSwitch(casenode_st *, Tuple *);
Tuple *PogoSwMakeSwitch(casenode_st *, Tuple *, Tuple *);
void SduMoveTreeBefore(Tuple *, Tuple *);
Tuple *SduRemoveNoEffect(Tuple *, int);
void SduRemoveTree(Tuple *);

void RdrAddCvts(Tuple **, TupleType, Tuple **);
void RdrAppendPostList(tagTUPSTACK *);
void RdrArgument(tagTUPSTACK *, tagNODE *);
void RdrAssign(tagTUPSTACK **, tagNODE *);
void RdrBinaryOp(tagTUPSTACK **, unsigned long, int);
void RdrCheckLongAddrAux(Tuple *, int);
void RdrCompareOps(tagTUPSTACK **, p1opcodes_e);
void RdrEmitPostList(tagTUPSTACK **, tagNODE *);
void RdrEndOfExpr(tagTUPSTACK *);
void RdrEntry(tagILMAP *, tagFUNC *, tagTUPSTACK **, tagNODE *, RDRFUNCTYPE);
Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
void RdrFindDevirtualizationParams(tagNODE *, tagRICHTYPE *&, long &, tagSYMBOL *&);
void RdrFreePostList(tagTUPSTACK *);
void RdrFreePreList(tagTUPSTACK *);
void RdrFreeTupStack(tagTUPSTACK *);
void RdrFunction(tagILMAP *, tagTUPSTACK **, tagNODE *, int, tagFUNC *, int, tagSYMBOL *, int, tagRICHTYPE *, long, tagSYMBOL *);
unsigned char RdrGetCondCode(tagTUPSTACK **);
void RdrInsertPrelist(tagTUPSTACK *);
tagTUPSTACK *RdrNewTupStack();
void RdrOpEq(tagTUPSTACK **, unsigned long, tagNODE *);
void RdrOpEqs(tagTUPSTACK **, tagNODE *);
void RdrOpField(tagTUPSTACK **, tagNODE *);
void RdrOpIndex(tagTUPSTACK **, tagNODE *);
void RdrOpName(tagTUPSTACK **, tagNODE *, tagFUNC *);
void RdrOpPushState(tagTUPSTACK **, tagNODE *);
void RdrOpThunkX(tagILMAP *, tagTUPSTACK **, int, tagFUNC *);
void RdrOverflowcheck(tagTUPSTACK **);
void RdrPragma(tagFUNC *, tagTUPSTACK **, tagNODE *, Tuple **);
void RdrPreHoistTuples(tagTUPSTACK *, Tuple *);
void RdrQuestionOp(tagTUPSTACK **, Tuple *, tagNODE *, int);
Tuple *RdrRegenTupVal(tagTUPSTACK *);
void RdrRemoveBaseComp(Tuple *);
void RdrReturn(tagFUNC *, tagTUPSTACK **, tagNODE *);
void RdrShortCircuit(tagTUPSTACK **, Tuple *, tagNODE *);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
void RdrTopStackMerge(tagTUPSTACK **, Tuple **, Tuple **, int);
Tuple *RdrTupStackGen(tagTUPSTACK *, Tuple *);
Tuple *RdrTupStackPop(tagTUPSTACK **);
void RdrTupStackPush(tagTUPSTACK **, Tuple *);
void RdrUnaryOp(tagTUPSTACK **, unsigned long);

static __forceinline unsigned char *AllocNodeMem(unsigned size)
{
    if (tls_s.poolAltRem >= size) {
        unsigned char *p = tls_s.poolAltCur;
        tls_s.poolAltCur = p + size;
        tls_s.poolAltRem -= size;
        return p;
    }
    if (tls_s.poolRem >= size) {
        unsigned char *p = tls_s.poolCur;
        tls_s.poolCur = p + size;
        tls_s.poolRem -= size;
        return p;
    }
    PoolBlock *blk = MEMALLO::GetPool();
    unsigned char *base = (unsigned char *)(blk + 1);
    if (tls_s.poolRem > (0x1000u - size - 8u)) {
        blk->next = tls_s.poolHead->next;
        tls_s.poolHead->next = blk;
        tls_s.poolAltRem = blk->size - size;
        memset(base, 0, blk->size & ~3u);
        tls_s.poolAltCur = base + size;
        return base;
    }
    blk->next = tls_s.poolHead;
    tls_s.poolHead = blk;
    tls_s.poolAltRem = tls_s.poolRem;
    tls_s.poolAltCur = tls_s.poolCur;
    tls_s.poolCur = base;
    tls_s.poolRem = blk->size - size;
    memset(base, 0, blk->size & ~3u);
    tls_s.poolCur += size;
    return base;
}

static __forceinline Tuple *AllocFreeTuple(Tuple *&list, unsigned size)
{
    Tuple *t = list;
    if (t) {
        list = t->next;
        memset(t, 0, size);
    } else {
        t = (Tuple *)getmem(MP_HEAP, size);
    }
    t->allocFlags |= 1;
    return t;
}

static __forceinline void PushNewStackTuple(tagTUPSTACK **pstack, Tuple *t)
{
    tagTUPSTACK *s = tls_s.freeStacks;
    if (s) {
        tls_s.freeStacks = s->next;
        s->next = 0;
        s->flags = 0;
        s->extra = 0;
        s->prelist = 0;
        s->postlist = 0;
        s->tail = s->head;
    } else {
        s = (tagTUPSTACK *)getmem(MP_HEAP, sizeof(tagTUPSTACK));
        s->head = Tuple::MakeBlock();
        s->tail = s->head;
    }
    Tuple *head = s->head;
    Tuple *next = head->next;
    head->next = t;
    t->prev = head;
    if (next) {
        Tuple *end = t;
        while (end->next)
            end = end->next;
        end->next = next;
        next->prev = end;
    }
    Tuple *last = t;
    while (last->next)
        last = last->next;
    s->tail = last;
    s->next = *pstack;
    *pstack = s;
}

static __forceinline void AppendTupleAfter(Tuple *where, Tuple *t)
{
    Tuple *next = where->next;
    where->next = t;
    t->prev = where;
    if (next) {
        Tuple *end = t;
        while (end->next)
            end = end->next;
        end->next = next;
        next->prev = end;
    }
}

static __forceinline void SetRichType(Tuple *t, tagNODE *node, tagMOD *mod, bool inlineFind = false)
{
    if (!mod->hasRichTypes)
        return;
    Tuple *target = ((1u << t->kind) & 0xffe) ? t : t->dst;
    RichTypeMap *map = mod->richTypes;
    tagRICHTYPE *rt = map ? (inlineFind ? map->FindInline(node->id) : map->Find(node->id)) : 0;
    if (rt && node->op == P1_CALL_BD) {
        RichTypeEntry *e = (RichTypeEntry *)rt;
        if (e->kind == 7)
            e = (RichTypeEntry *)e->inner;
        rt = (e->inner->tag == 1) ? e->inner->ptr->type : 0;
    }
    target->symbol = (tagSYMBOL *)rt;
}

static __forceinline void RecordUnsafeCast(tagFUNC *func, tagNODE *node, tagMOD *mod, int isPtr)
{
    if (!WpaBUPass.value || !mod->hasRichTypes)
        return;
    tagILTREE *lhs = node->tree->left;
    int lhsOp = lhs->op;
    if (lhsOp == P1_SYMNAME) {
        tagSYMBOL *s = (tagSYMBOL *)lhs->node;
        if (s && s->kind == 1 && ((s->flags_42 >> 1) & 7) == 3)
            isPtr = 1;
    }
    tagRICHTYPE *dst = TypeSystem::GetType(mod, node->id);
    tagRICHTYPE *src = TypeSystem::GetType(mod, lhs->node->id);
    if ((lhsOp == P1_NAME || lhsOp == P1_NAME_BA) && !src && SymbolRichTypesPopulated.value) {
        if (lhs->node->sym)
            src = lhs->node->sym->richType;
    }
    if (src && dst)
        ECGAddUnsafeCastInvadingType(dst, src, isPtr, func->symbol->cgNode);
}

static __forceinline tagNODE *ReadNextNode(tagILMAP *ilmap, tagFUNC *func)
{
    ILReader *rdr = tls_s.reader;
    if (rdr->unread.empty()) {
        rdr->exprStack._Orphan_all();
        rdr->exprStack.last = rdr->exprStack.first;
        tagNODE *node = (tagNODE *)AllocNodeMem(0x38);
        tagNODE *built = 0;
        if (!rdr->atEof) {
            unsigned char *p = *rdr->streamPos;
            unsigned char b = *p++;
            *rdr->streamPos = p;
            if (b == 0xff)
                fatal(1, g_100187b0, 0x82);
            if (b == 0x4d) {
                rdr->atEof = 1;
            } else {
                node->flags = 0;
                node->typeBits = g_103e81d4;
                built = getattrib(ilmap, (p1opcodes_e)b, func, node);
            }
        }
        rdr->unread.push_front(built);
        tagILTREE *tree = (tagILTREE *)AllocNodeMem(0x18);
        built->tree = tree;
        tree->node = built;
        tree->op = built->op;
        if (tree->op == P1_CASE) {
            if (!rdr->exprStack.empty())
                --rdr->exprStack.last;
        }
        if (tree->op == P1_CASERANGE) {
            if (!rdr->exprStack.empty())
                --rdr->exprStack.last;
        }
        unsigned arity = Expdat_nodeattrib[tree->op] & 3;
        switch (arity) {
        case 0:
            tree->left = rdr->exprStack.back();
            rdr->exprStack.pop_back();
            tree->left->parent = tree;
            tree->right = rdr->exprStack.back();
            rdr->exprStack.pop_back();
            tree->right->parent = tree;
            rdr->exprStack.push_back(tree);
            break;
        case 1:
            tree->left = rdr->exprStack.back();
            rdr->exprStack.pop_back();
            tree->left->parent = tree;
            rdr->exprStack.push_back(tree);
            break;
        case 2:
            rdr->exprStack.push_back_inline_reserve(tree);
            break;
        case 3: {
            tree->left = rdr->exprStack.back();
            rdr->exprStack.pop_back();
            tree->left->parent = tree;
            tagILTREE *sentinel = (tagILTREE *)AllocNodeMem(0x18);
            sentinel->op = 0x57;
            rdr->exprStack.push_back(sentinel);
            tagILTREE *nextTree = rdr->RdrReadNextILExpression();
            if (nextTree->op != P1_ENDBLK)
                fatal(1, g_100187b0, 0xe5);
            rdr->exprStack.push_back(nextTree);
            for (;;) {
                tagILTREE *arg = rdr->exprStack.back();
                rdr->exprStack.pop_back();
                if (!arg)
                    fatal(1, g_100187b0, 0xfa);
                if (arg->op == 0x57)
                    break;
                arg->parent = tree;
                tagILTREE *link = (tagILTREE *)AllocNodeMem(0x18);
                link->right = arg;
                link->left = tree->right;
                tree->right = link;
            }
            rdr->exprStack.push_back(tree);
            break;
        }
        default:
            fatal(1, g_100187b0, 0xff);
            break;
        }
        if (built->op == P1_EOEXPR || (Expdat_nodeattrib[built->op] & 0x1000))
            rdr->exprStack.pop_back();
    }
    tagNODE *node = rdr->unread.back();
    rdr->unread.pop_back();
    tls_s.curNode = node;
    return node;
}

// @ 0x10129be0 open 77% whole body (hot+cold, all 61 switch targets, 251/295 calls and 92/110 unique callees exact-count matched including getmem 23/23); diffs are PGO cold split, thin STL aliases, and +1 RdrFreePreList/RdrFreePostList/RdrTupStackPush
Tuple *RdrGetTuples(tagILMAP *ilmap, tagFUNC *func, tagTUPSTACK **pstack, Tuple *cur, int nest, int emitPragma)
{
    tagTUPSTACK *stack = *pstack;
    int done = 0;
    int funcKind = 0;
    tagSYMBOL *funcSym = 0;
    int isIndirectStore = 0;
    tagSYMBOL *ctorSym = 0;
    casenode_st *curCase = 0;
    tagSYMBOL *devirtCallSym = 0;
    tagRICHTYPE *devirtType = 0;
    long devirtOffset = -1;

    for (;;) {
        tagNODE *node = ReadNextNode(ilmap, func);
        int op = node->op;
        if (!(tls_s.skipToArg && op != P1_ARG) &&
            (Expdat_nodeattrib[op] & 0x8000) && stack && stack->postlist && op != P1_CALL_BD && op != P1_CALL)
            RdrEmitPostList(&stack, node);

        switch (op) {
        case P1_NOP:
        case P1_NOP_2A:
        case P1_NOP_2B:
        case P1_NOP_43:
            break;

        case P1_PRAGMA:
            RdrPragma(func, &stack, node, &cur);
            break;

        case P1_SYMNAME: {
            RdrOpName(&stack, node, func);
            RdrExtract(stack, node->Type(), node->size, node->flags, node->align);
            unsigned bt = node->Type().BaseType();
            if (bt == TY_STRUCT || bt == TY_VECTOR)
                tls_s.scope = (Scope *)node->size;
            tagMOD *mod = tls_s.curMod;
            if (mod->hasRichTypes) {
                Tuple *top = stack->tail;
                if (top->kind == 2 && (top->sym->flags_9 & 1)) {
                    Tuple *t = AllocFreeTuple(tls_s.freeMed, 0x30);
                    t->kind = 7;
                    t->opcode = OP_INTCONST;
                    t->type = g_103ea4bc;
                    t->ival = Tuple::FixIval((__int64)tls_s.curEntryVal, g_103ea4bc);
                    PushNewStackTuple(&stack, t);
                    RdrBinaryOp(&stack, OP_SUB, 0);
                }
            }
            SetRichType(stack->tail, node, tls_s.curMod, true);
            break;
        }

        case P1_NAME:
        case P1_NAME_BA:
            RdrOpName(&stack, node, func);
            break;

        case P1_CONST: {
            TupleType tt = node->Type();
            Tuple *c;
            if (tt.BaseType() == TY_FLOAT) {
                c = Tuple::MakeFloatConst(tt, (s_realt *)&node->ival);
            } else {
                c = AllocFreeTuple(tls_s.freeMed, 0x30);
                c->kind = 7;
                c->opcode = OP_INTCONST;
                c->type = tt;
                int shift = (8 - tt.Size()) << 3;
                unsigned bt = tt.BaseType();
                if (bt == 2 || bt == 4) {
                    c->ival = node->ival & (0xffffffffffffffffULL >> shift);
                } else {
                    c->ival = (node->ival << shift) >> shift;
                }
                if (node->flags & 0x1000)
                    Tuple::MarkAsManagedPtrType(c);
            }
            PushNewStackTuple(&stack, c);
            break;
        }

        case P1_ARG:
            RdrArgument(stack, node);
            if (tls_s.curMod->hasRichTypes) {
                Tuple *dst = stack->tail->dst;
                RichTypeMap *map = tls_s.curMod->richTypes;
                dst->symbol = (tagSYMBOL *)(map ? map->FindInline(node->id) : 0);
            }
            break;

        case P1_SCOPESTART:
            nest++;
            if (nest > 1) {
                tls_s.scope = tls_s.scope->child;
                Tuple *p = AllocFreeTuple(tls_s.freeMed, 0x30);
                p->kind = 0x16;
                p->opcode = OP_PRAGMA_START;
                p->line = 0;
                p->pragmaVal = *(unsigned long *)tls_s.scope;
                PushNewStackTuple(&stack, p);
            }
            break;

        case P1_SCOPEEND:
            if (nest > 1) {
                Tuple *p = AllocFreeTuple(tls_s.freeMed, 0x30);
                p->kind = 0x16;
                p->opcode = OP_PRAGMA_END;
                p->line = (unsigned short)tls_s.line;
                p->pragmaVal = *(unsigned long *)tls_s.scope;
                PushNewStackTuple(&stack, p);
                tls_s.scope = tls_s.scope->parent;
                tls_s.scope->child = tls_s.scope->child->child;
                if (tls_s.scope->child)
                    tls_s.scope->child->parent = tls_s.scope;
            }
            nest--;
            if (node->ival == 0)
                done = 1;
            break;

        case P1_ENDBLK:
            done = 1;
            break;

        case P1_INTRIN:
        case P1_CALL:
        case P1_CALL_BD:
            if (op == P1_INTRIN) {
                int num = (int)stack->tail->ival;
                if (num <= 0x6c3) {
                    if (num == 0x5fd) {
                        func->flags_e8 |= 0x1800000;
                    } else if (num < 0x5fd) {
                        switch (num) {
                        case 0xd8:
                            func->flags_e4 |= 0x1000;
                            if ((tls_s.curMod->flags_396 & 1) && !func->field_68) {
                                if (!(func->symbol->flags_20 & 0x10000000))
                                    GSMakeArrayPad(func);
                            }
                            break;
                        case 0xdb:
                        case 0x11e:
                        case 0x14c:
                            func->flags_e4 |= 0x800;
                            break;
                        }
                    } else {
                        switch (num) {
                        case 0x5fe: case 0x5ff: case 0x600: case 0x601:
                        case 0x602: case 0x604: case 0x605: case 0x606: case 0x607:
                            func->flags_e8 |= 0x800000;
                            break;
                        case 0x65b: case 0x65c:
                            func->flags_e8 |= 0x2000000;
                            break;
                        case 0x6c2: case 0x6c3:
                            func->flags_e8 |= 0x100;
                            break;
                        }
                    }
                }
            }
            RdrFunction(ilmap, &stack, node, nest, func, funcKind, funcSym, (int)ctorSym, devirtType, devirtOffset, devirtCallSym);
            funcSym = 0;
            SetRichType(stack->tail, node, tls_s.curMod);
            if (funcKind == 2) {
                devirtType = 0;
                devirtOffset = -1;
                devirtCallSym = 0;
            }
            funcKind = 0;
            break;

        case P1_EOEXPR:
            RdrEndOfExpr(stack);
            break;

        case P1_EXTRACT:
        case P1_INSERT: {
            RdrExtract(stack, node->Type(), node->size, node->flags, node->align);
            if (op == P1_INSERT) {
                Tuple *top = stack->tail;
                Tuple *target = ((1u << top->kind) & 0xffe) ? top : top->dst;
                target->operandFlags |= 0x200;
            }
            unsigned bt = node->Type().BaseType();
            if (bt == TY_STRUCT || bt == TY_VECTOR)
                tls_s.scope = (Scope *)node->size;
            SetRichType(stack->tail, node, tls_s.curMod);
            if (op == P1_EXTRACT)
                RecordUnsafeCast(func, node, tls_s.curMod, 0);
            break;
        }

        case P1_LABEL: {
            Tuple *lbl = node->sym->label;
            if (!lbl)
                lbl = Tuple::MakeLabel(node->sym);
            if (tls_s.ehParent) {
                lbl->flags |= 2;
                if (!tls_s.ehTail) {
                    tls_s.ehTail = lbl;
                    tls_s.ehParent->target = lbl;
                } else {
                    tls_s.ehTail->next = lbl;
                    lbl->prev = tls_s.ehTail;
                    tls_s.ehTail = lbl;
                }
            } else {
                PushNewStackTuple(&stack, lbl);
            }
            break;
        }

        case P1_INDIR:
        case P1_DEREF: {
            Tuple *top = stack->tail;
            if (top->kind != 0x11) {
                unsigned bt = node->Type().BaseType();
                if ((bt == 1 || bt == 2 || bt == 4) && bt != 3 && bt != 4)
                    RdrCheckLongAddrAux(top, 0);
            }
            Tuple *dst = RdrTopStackDst(stack, 0, node->Type());
            if (((dst->flags & 0x80) || (((1u << dst->kind) & 6) && (dst->sym->flags_a & 0x40))) && !(node->flags & 0x1000)) {
                Tuple *u = Tuple::MakeTmpUnary(OP_EXTRACT_F, node->Type(), dst, Tuple::InsertListAfter, stack->tail);
                stack->tail = u;
                dst = u->dst;
            } else {
                RdrAddCvts(&dst, node->Type(), &stack->tail);
                if (!(dst->operandFlags & 0x40))
                    AppendTupleAfter(stack->tail, dst);
            }
            SetRichType(stack->tail, node, tls_s.curMod);
            RecordUnsafeCast(func, node, tls_s.curMod, 0);
            break;
        }

        case P1_CTOR:
            funcKind = 1;
            if (tls_s.curMod->hasRichTypes)
                ctorSym = (tagSYMBOL *)node->ival;
            break;

        case P1_ASSIGN:
            RdrAssign(&stack, node);
            if (isIndirectStore) {
                Tuple *top = stack->tail;
                if (top->opcode == OP_ASSIGN_TMP && top->dst->kind == 2)
                    top->dst->sym->flags_b |= 1;
            }
            break;

        case P1_GOTO: {
            tagSYMBOL *sym = node->sym;
            Tuple *lbl = sym->label;
            if (!lbl) {
                lbl = AllocFreeTuple(tls_s.freeLabel, 0x40);
                lbl->kind = 0x1a;
                lbl->opcode = OP_LABEL;
                lbl->labelSym = sym;
                sym->label = lbl;
                lbl->line = 0;
            }
            Tuple *br = AllocFreeTuple(tls_s.freeBranch, 0x48);
            br->kind = 0x11;
            br->condition |= 1;
            br->opcode = OP_GOTO;
            br->condition &= 0xe0;
            if (lbl->kind == 0x1a) {
                BranchList *bl = (BranchList *)AllocFreeTuple(tls_s.freeBranchList, 0x1c);
                ((Tuple *)bl)->kind = 0x1c;
                bl->branch = br;
                if (!lbl->branchList) {
                    lbl->branchList = bl;
                    bl->tail = bl;
                } else {
                    lbl->branchList->tail->next = bl;
                    lbl->branchList->tail = bl;
                }
                lbl->labelSym->refCount++;
                Tuple *addr = AllocFreeTuple(tls_s.freeSmall, 0x2c);
                addr->kind = 4;
                addr->opcode = OP_CODEADDR;
                addr->symbol = lbl->labelSym;
                lbl = addr;
            }
            Tuple *used = Tuple::UseLeaf(lbl);
            br->src = used;
            if (used) {
                if (((1u << used->kind) & 0x60) && !(used->operandFlags & 0x8000))
                    Tuple::AppendSrcMemRefRegs(br, used);
                for (Tuple *p = used->next; p; p = p->next) {
                    if (((1u << p->kind) & 0x60) && !(p->operandFlags & 0x8000))
                        Tuple::AppendSrcMemRefRegs(br, p);
                }
            }
            br->line = (unsigned short)tls_s.line;
            PushNewStackTuple(&stack, br);
            break;
        }

        case P1_FIELD:
            RdrOpField(&stack, node);
            SetRichType(stack->tail, node, tls_s.curMod);
            break;

        case P1_ENTRY:
            RdrEntry(ilmap, func, &stack, node, (RDRFUNCTYPE)funcKind);
            funcKind = 0;
            tls_s.curEntryVal = (int)ctorSym;
            ctorSym = 0;
            break;

        case P1_EXIT: {
            Tuple *ex = AllocFreeTuple(tls_s.freeSmall, 0x2c);
            ex->kind = 0x18;
            ex->opcode = OP_EXIT;
            ex->func = func;
            ex->line = (unsigned short)tls_s.line;
            tagTUPSTACK *s = RdrNewTupStack();
            AppendTupleAfter(s->tail, ex);
            s->tail = ex;
            s->next = stack;
            stack = s;
            if (tls_s.endLabelIsInsert)
                Tuple::InsertBefore(tls_s.endLabel, s->tail);
            else
                Tuple::Free(tls_s.endLabel);
            tls_s.curScopeId = 0;
            break;
        }

        case P1_FILENAME: {
            tls_s.fileName = (unsigned short *)node->sym->field_8;
            tls_s.lineNum = node->sym->field_c;
            unsigned short *fn = tls_s.fileName;
            unsigned len = 0;
            while (fn[len])
                len++;
            if (len >= 0x104)
                assert(g_1001a718, 0x74);
            tls_s.field_dcb0 = 0;
            tls_s.line = 0;
            break;
        }

        case P1_ADD: RdrBinaryOp(&stack, OP_ADD, 0); break;
        case P1_SUB: RdrBinaryOp(&stack, OP_SUB, 0); break;
        case P1_MUL: RdrBinaryOp(&stack, OP_MUL, 0); break;
        case P1_LSH: RdrBinaryOp(&stack, OP_LSH, 0); break;
        case P1_RSH: RdrBinaryOp(&stack, OP_RSH, 0); break;
        case P1_MOD: RdrBinaryOp(&stack, OP_MOD, 0); break;
        case P1_XOR: RdrBinaryOp(&stack, OP_XOR, 0); break;
        case P1_BAND: RdrBinaryOp(&stack, OP_BAND, 0); break;
        case P1_BOR: RdrBinaryOp(&stack, OP_BOR, 0); break;
        case P1_DIV: RdrBinaryOp(&stack, OP_DIV, 0); break;

        case P1_TEMP: {
            int it = iltype(node->Type());
            if ((node->flags & 0x1000) && (tls_s.curMod->flags_398 & 2))
                it = 0xc;
            unsigned bt = node->Type().BaseType();
            unsigned sz = (bt == TY_STRUCT || bt == TY_VECTOR) ? node->size : node->Type().Size();
            tagSYMBOL *sym = do_allotemp(func, it, sz, node->align, node->flags & 0x2000, node->field_2c);
            if (InDPStubProcessing())
                sym->field_c = (int)node->id;
            RichTypeMap *map = tls_s.curMod->richTypes;
            sym->richType = map ? map->Find(node->id) : 0;
            Tuple *ua = Tuple::MakeUserAddr(sym);
            tagTUPSTACK *s = RdrNewTupStack();
            AppendTupleAfter(s->tail, ua);
            Tuple *last = ua;
            while (last->next) last = last->next;
            s->tail = last;
            s->next = stack;
            stack = s;
            break;
        }

        case P1_ZERO: {
            Tuple *z = Tuple::MakeIntConst(g_103ea4bc, 0);
            tagTUPSTACK *s = RdrNewTupStack();
            AppendTupleAfter(s->tail, z);
            Tuple *last = z;
            while (last->next) last = last->next;
            s->tail = last;
            s->next = stack;
            stack = s;
            break;
        }

        case P1_EQ: case P1_NE: case P1_LT: case P1_LE: case P1_GT: case P1_GE:
            RdrCompareOps(&stack, (p1opcodes_e)op);
            break;

        case P1_STMT: {
            if (funcKind > 0) {
                tagTUPSTACK *s = stack;
                stack = s->next;
                s->next = stack->next;
                stack->next = s;
            }
            RdrEndOfExpr(stack);
            if (stack->prelist)
                RdrInsertPrelist(stack);
            Tuple *blk = Tuple::MakeBlock();
            Tuple *end = RdrTupStackGen(stack, blk);
            if (blk->next) {
                Tuple *ins = blk->next;
                Tuple *after = stack->head->next;
                stack->head->next = ins;
                ins->prev = stack->head;
                if (after) {
                    Tuple *p = ins;
                    while (p->next) p = p->next;
                    p->next = after;
                    after->prev = p;
                }
                stack->tail = end;
            } else {
                stack->tail = stack->head;
            }
            Tuple::Free(blk);
            if (stack->postlist)
                RdrAppendPostList(stack);
            Tuple *list = stack->head->next;
            if (list)
                list->prev = 0;
            tagTUPSTACK *prev = stack->next;
            RdrFreeTupStack(stack);
            stack = prev;
            if (list) {
                tagTUPSTACK *s = RdrNewTupStack();
                AppendTupleAfter(s->tail, list);
                Tuple *p = list;
                while (p->next) p = p->next;
                s->tail = p;
                s->next = stack->prelist;
                stack->prelist = s;
            }
            break;
        }

        case P1_INDEX:
            RdrOpIndex(&stack, node);
            break;

        case P1_POPSTATE_A:
        case P1_POPSTATE_B: {
            Tuple *ex = Tuple::MakeExcept((op == P1_POPSTATE_A) ? OP_EXC_7A : (OP_EXC_7A + 1), g_103ea4bc);
            ExcData *ed = (ExcData *)getmem(MP_HEAP, sizeof(ExcData));
            ex->exc = ed;
            ed->lo = (unsigned)node->ival;
            ed->hi = node->field_2c;
            RdrTupStackPush(&stack, ex);
            break;
        }

        case P1_PUSHSTATE:
            RdrOpPushState(&stack, node);
            break;

        case P1_VIRTCALL:
            funcKind = 2;
            if (TypeSystem::builder.value) {
                if (TypeSystem::builder.value->ShouldBuildTypes(tls_s.curMod)) {
                    CallGraphNode *cg = func->symbol->cgNode;
                    if (cg && WpaBUPass.value && !(cg->flags_b3 & 2))
                        RdrFindDevirtualizationParams(node, devirtType, devirtOffset, devirtCallSym);
                }
            } else if (tls_s.curMod->hasRichTypes) {
                devirtCallSym = node->tree->left->node->sym;
            }
            break;

        case P1_INTCONST:
            RdrTupStackPush(&stack, Tuple::MakeIntConst(g_103ea4bc, node->ival));
            break;

        case P1_ADDEQ: case 0x10: case 0x11: case 0x12: case 0x13:
        case 0x15: case 0x16: case 0x17: case 0x18: case 0x19:
            RdrOpEqs(&stack, node);
            break;

        case P1_RETURN:
            RdrReturn(func, &stack, node);
            break;

        case P1_QUESTION:
            RdrQuestionOp(&stack, cur, node, 0);
            break;

        case P1_POSTINC:
        case P1_POSTDEC: {
            unsigned long opc = (op == P1_POSTINC) ? OP_ADD : OP_SUB;
            Tuple *orig = RdrTupStackPop(&stack);
            Tuple *regen = RdrRegenTupVal(stack);
            RdrTupStackPush(&stack->postlist, regen);
            if (stack->flags & 4) {
                stack->extra->flags = (unsigned char)stack->flags;
                if (stack->extra)
                    stack->extra->src = Tuple::CopyList(stack->extra);
            }
            RdrTupStackPush(&stack->postlist, orig);
            RdrOpEq(&stack->postlist, opc, node);
            RdrExtract(stack, node->Type(), node->size, node->flags, node->align);
            stack->flags |= 0x20;
            break;
        }

        case P1_BRTRUE:
        case P1_BRFALSE: {
            Tuple *lbl = node->sym->label;
            if (!lbl) {
                lbl = Tuple::NewTuple(0x1a, 0x40);
                lbl->opcode = MapOpcode(OP_LABEL);
                lbl->labelSym = node->sym;
                node->sym->label = lbl;
                lbl->line = 0;
            }
            unsigned char cc = RdrGetCondCode(&stack);
            if (op == P1_BRFALSE)
                cc = TupCCInverse[cc];
            Tuple *dst = RdrTopStackDst(stack, 1, g_103ea4cc);
            dst->operandFlags &= 0xfffc3fff;
            Tuple *br = Tuple::MakeBranch(OP_BRANCH, cc, lbl, dst, dst->sym->def, Tuple::InsertListAfter, stack->tail);
            br->condition = (unsigned char)((br->condition & ~0x20) | ((dst->operandFlags & 1) << 5));
            dst->operandFlags &= ~1u;
            if (op == P1_BRFALSE)
                br->condition ^= 0x20;
            stack->tail = br;
            break;
        }

        case P1_THUNK:
            RdrOpThunkX(ilmap, &stack, nest, func);
            break;

        case P1_CASERANGE: {
            Tuple *hi = RdrTupStackPop(&stack);
            casenode_st *cn = (casenode_st *)getmem(MP_FUNCTION, sizeof(casenode_st));
            curCase->next = cn;
            curCase = cn;
            cn->hi = hi->ival;
            cn->lo = hi->ival;
            cn->label = node->sym->label;
            Tuple::Free(hi);
            break;
        }

        case P1_ANDAND:
        case P1_OROR: {
            int isMerge = (stack->flags & 1) && ((stack->flags & 2) ? (op == P1_ANDAND) : (op == P1_OROR));
            Tuple *saved = isMerge ? stack->extra : 0;
            tagTUPSTACK *s = stack;
            stack = s->next;
            s->next = stack->next;
            stack->next = s;
            RdrShortCircuit(&stack, saved, node);
            if (!isMerge) {
                s = stack;
                Tuple *saved2 = s->extra;
                stack = s->next;
                s->next = stack->next;
                stack->next = s;
                RdrShortCircuit(&stack, saved2, node);
                if (saved2 != stack->extra)
                    Tuple::InsertListAfter(saved2, stack->extra, 0);
                stack->extra = 0;
                Tuple *a, *b;
                RdrTopStackMerge(&stack, &a, &b, 1);
                stack->extra = saved2;
            }
            break;
        }

        case P1_ADDR: {
            Tuple *top = RdrTopStackDst(stack, 0, g_103ea4cc);
            if (!stack->head->next) {
                Tuple::InsertListAfter(stack->tail, top, 0);
                stack->tail = top;
            } else {
                if (Tuple::HasVolatile(top)) {
                    Tuple *v = Tuple::MakeTmpUnary(OP_VOL_ADDR, top->type, top, Tuple::InsertListAfter, stack->tail);
                    stack->tail = v;
                    top = v->dst;
                }
                stack->tail = Tuple::MakeTmpUnary(OP_ADDR, top->type, top, Tuple::InsertListAfter, stack->tail);
            }
            break;
        }

        case P1_EXC_60:
        case P1_EXC_62: {
            unsigned long opc = (op == P1_EXC_60) ? OP_EXC_7D : (OP_EXC_7D + 2);
            Tuple *ex = Tuple::MakeExcept(opc, g_103ea4bc);
            ex->exc = (ExcData *)getmem(MP_HEAP, sizeof(ExcData));
            RdrTupStackPush(&stack, ex);
            break;
        }

        case P1_EXC_61: {
            Tuple *ex = Tuple::MakeExcept(OP_EXC_7E, g_103ea4bc);
            ExcData *ed = (ExcData *)getmem(MP_HEAP, sizeof(ExcData));
            ex->exc = ed;
            ed->lo = (unsigned)node->ival;
            if (node->ival)
                node->sym->flags_42 |= 0x80;
            ed->sym = node->sym;
            ed->hi = node->field_2c;
            RdrTupStackPush(&stack, ex);
            break;
        }

        case P1_NOT: {
            if (stack->flags & 1) {
                stack->flags ^= 2;
            } else {
                unsigned char cc = RdrGetCondCode(&stack);
                Tuple *br = stack->tail->dst;
                br->operandFlags = (br->operandFlags & ~0x3c000u) | ((unsigned)TupCCInverse[cc] << 14);
                br->operandFlags ^= 1u;
            }
            break;
        }

        case P1_NEG:
            RdrUnaryOp(&stack, OP_NEG);
            break;

        case P1_COMMA: {
            Tuple *a = RdrTupStackPop(&stack);
            Tuple *b = RdrTupStackPop(&stack);
            stack->extra = a;
            Tuple::InsertListAfter(a, b, 0);
            stack->flags |= (node->size ? 0x100 : 4);
            break;
        }

        case P1_SWITCH: {
            Tuple *swVal = RdrTopStackDst(stack, 0, g_103ea4cc);
            Tuple *tmp = Tuple::MakeTmpVar(swVal->type);
            stack->tail = Tuple::MakeUnary(OP_ASSIGN_TMP, swVal->type, tmp, swVal, Tuple::InsertListAfter, stack->tail);
            unsigned short savedLine = (unsigned short)tls_s.line;
            Tuple *body = Tuple::MakeBlock();
            tagTUPSTACK *sub = 0;
            Tuple *end = RdrGetTuples(ilmap, func, &sub, body, nest, 0);
            Tuple *after = body->next;
            Tuple::Free(body);
            after->prev = 0;
            unsigned short prevLine = (unsigned short)tls_s.line;
            tls_s.line = savedLine;
            Tuple *sw;
            if (tls_s.pogoActive)
                sw = PogoSwMakeSwitch(tls_s.caseList, after, stack->tail);
            else
                sw = SwGenSwitch(tls_s.caseList, stack->tail);
            stack->tail = sw;
            Tuple::InsertListAfter(stack->tail, after, 0);
            stack->tail = end;
            tls_s.line = prevLine;
            curCase = 0;
            tls_s.caseList = 0;
            break;
        }

        case P1_CASE: {
            Tuple *val = RdrTupStackPop(&stack);
            Tuple::Free(val);
            casenode_st *cn = (casenode_st *)getmem(MP_FUNCTION, sizeof(casenode_st));
            curCase = cn;
            tls_s.caseList = cn;
            cn->label = node->sym->label;
            break;
        }

        case P1_OVERFLOW: {
            if (tls_s.disableOverflow) {
                RdrOverflowcheck(&stack);
            } else {
                Tuple::Free(RdrTupStackPop(&stack));
                if (!(stack->flags & 0x80)) {
                    Tuple *top = RdrTopStackDst(stack, 0, g_103ea4cc);
                    Tuple *ov = top->sym->def;
                    Tuple *l1 = Tuple::MakeTmpUnary(OP_LOAD, ov->type, ov->src, Tuple::InsertListAfter, stack->tail);
                    Tuple *l2 = Tuple::MakeTmpUnary(OP_LOAD, ov->type, ov->src->next, Tuple::InsertListAfter, l1);
                    Tuple *l3 = Tuple::MakeTmpUnary(OP_LOAD, ov->type, Tuple::MakeIntConst(g_103ea4bc, ov->opcode),
                                                    Tuple::InsertListAfter, l2);
                    Tuple *res = Tuple::MakeTmpIntrinsic(OP_LOAD, ov->type, l1->dst, l2->dst, l3->dst, 0,
                                                         INTRIN_OVF, Tuple::InsertListAfter, l3);
                    stack->tail = res;
                    Tuple::Remove(ov, 0);
                }
            }
            break;
        }

        case P1_PREINC:
            RdrUnaryOp(&stack, OP_PREINC);
            break;

        case P1_EH_BEGIN: {
            Tuple *b = Tuple::MakeExcept(OP_EH_73, g_103ea4bc);
            RdrPreHoistTuples(stack, b);
            Tuple *top = RdrTopStackDst(stack, 0, g_103ea4cc);
            RdrAddCvts(&top, g_103ea4bc, &stack->tail);
            Tuple *e = Tuple::MakeExcept(OP_EH_74, g_103ea4bc);
            Tuple::AppendSrc(e, top);
            Tuple::InsertListAfter(stack->tail, e, 0);
            stack->tail = e;
            break;
        }

        case P1_EH_END: {
            if (func->flags_e8 & 2) {
                Tuple *ex = Tuple::MakeExcept(OP_EH_86, g_103ea4bc);
                ex->exc = (ExcData *)getmem(MP_HEAP, sizeof(ExcData));
                RdrTupStackPush(&stack, ex);
            } else {
                RdrTupStackPush(&stack, Tuple::MakeExcept(OP_EH_6F, g_103ea4bc));
            }
            break;
        }

        case P1_EH_8F:
            RdrTupStackPush(&stack, Tuple::MakeExcept(OP_EH_6D, g_103ea4bc));
            break;

        case P1_EH_90:
            RdrTupStackPush(&stack, Tuple::MakeExcept(OP_EH_6E, g_103ea4bc));
            break;

        case P1_FUNC_SYM:
            funcSym = node->sym;
            funcKind = 4;
            break;

        case P1_COND_MOVE: {
            Tuple *val = RdrTupStackPop(&stack);
            if (!val->ival) {
                Tuple::Free(val);
            } else {
                RdrTupStackPush(&stack, RdrRegenTupVal(stack));
                tagTUPSTACK *s = stack;
                stack = s->next;
                s->next = stack->next;
                stack->next = s;
                RdrTupStackPush(&stack, Tuple::MakeIntConst(stack->tail->type, 0));
                RdrBinaryOp(&stack, OP_SHIFT, 0);
                Tuple *br = stack->tail->dst;
                br->operandFlags = (br->operandFlags & ~0x38000u) | 0x4000;
                tagTUPSTACK *saved = stack->postlist;
                stack->postlist = 0;
                s = stack;
                stack = s->next;
                s->next = stack->next;
                stack->next = s;
                RdrTupStackPush(&stack, val);
                RdrBinaryOp(&stack, OP_ADD, 0);
                RdrTupStackPush(&stack, Tuple::MakeIntConst(g_103ea4bc, 0));
                RdrQuestionOp(&stack, 0, 0, 0);
                stack->postlist = saved;
            }
            break;
        }

        case P1_REFADDR: {
            RdrBinaryOp(&stack, OP_ADD, 1);
            Tuple *dst = stack->tail->dst;
            dst->sym->flags_38 |= 1;
            if (((dst->type.bits ^ g_103ea4b0.bits) & 0xfff) != 0) {
                RdrAddCvts(&dst, g_103ea4b0, &stack->tail);
            } else {
                Tuple *def = dst->sym->def;
                def->type = g_103ea4b0;
                Tuple::ChangeLeafType(def, g_103ea4b0);
            }
            break;
        }

        case P1_SUB_CHECK: {
            RdrBinaryOp(&stack, OP_SUB, 1);
            Tuple *top = stack->tail;
            if (top->opcode == OP_SUB && top->src->kind == 7)
                RdrRemoveBaseComp(top);
            break;
        }

        case P1_CAST_CHK: {
            int hasPost = stack->postlist ? 1 : 0;
            int found = 0;
            for (Tuple *p = stack->head->next; p; p = p->next) {
                if (p->kind == 0x14) {
                    found = 1;
                    break;
                }
            }
            if (found || hasPost == 1) {
                RdrFreePreList(stack);
                RdrFreePostList(stack);
                if (stack->extra) {
                    Tuple::FreeList(stack->extra);
                    stack->extra = 0;
                }
                stack->flags = 0;
                Tuple::FreeList(stack->head->next);
                stack->head->next = 0;
                stack->tail = stack->head;
                break;
            }
            Tuple *dst = RdrTopStackDst(stack, 0, g_103ea4cc);
            if (!dst || !((1u << dst->kind) & 6) || dst->sym->kind != 3 || dst->sym->def) {
                RdrFreePreList(stack);
                RdrFreePostList(stack);
            } else {
                Tuple *top = stack->tail;
                if (top->kind == 0x19 && stack->prelist && stack->prelist->tail->kind == 0x1a) {
                    Tuple *prev = stack->prelist->tail->prev;
                    if (prev->opcode == OP_ASSIGN_TMP && !Tuple::CmpLeafs(prev->dst, top)) {
                        Tuple *z = prev->src;
                        if (z->kind == 7 && z->ival == 0 && prev->prev->kind == 0x1a) {
                            Tuple *label = prev->prev;
                            Tuple *scan = stack->prelist->head->next;
                            int ok = 1;
                            while (scan) {
                                if (scan->kind == 0x11) {
                                    if (scan->target || scan->opcode == OP_CALL_SITE ||
                                        (scan->opcode > 0x5bb && scan->opcode < 0x71d &&
                                         scan->opcode != 0x627 && scan->opcode != 0x63f &&
                                         scan->opcode != 0x6ae && scan->opcode != 0x6af)) {
                                        if (scan->src->symbol->label != label) {
                                            ok = 0;
                                            break;
                                        }
                                    }
                                }
                                scan = scan->next;
                            }
                            if (ok) {
                                Tuple *curScan = stack->prelist->head->next;
                                Tuple *blk = Tuple::MakeBlock();
                                RdrTupStackPush(&stack, blk);
                                while (curScan) {
                                    Tuple *nxt = curScan->next;
                                    if (curScan->kind == 0x11 &&
                                        (curScan->target || curScan->opcode == OP_CALL_SITE ||
                                         (curScan->opcode > 0x5bb && curScan->opcode < 0x71d &&
                                          curScan->opcode != 0x627 && curScan->opcode != 0x63f &&
                                          curScan->opcode != 0x6ae && curScan->opcode != 0x6af))) {
                                        Tuple::Unlink(curScan);
                                        RdrTupStackPush(&stack, curScan);
                                        SduMoveTreeBefore(curScan, curScan->target);
                                        unsigned char cc = curScan->condition & 0x1f;
                                        Tuple *cp = Tuple::Copy(curScan->prev->dst, MP_HEAP);
                                        Tuple::InsertBefore(curScan, cp);
                                        Tuple *prev2 = curScan->prev;
                                        prev2->operandFlags = (prev2->operandFlags & ~0x3c000u) | ((unsigned)cc << 14);
                                        stack->tail = prev2;
                                        Tuple::Unlink(curScan);
                                        Tuple::Free(curScan);
                                        RdrTupStackPush(&stack, Tuple::MakeIntConst(g_103ea4bc, 1));
                                        RdrTupStackPush(&stack, Tuple::MakeIntConst(g_103ea4bc, 0));
                                        RdrQuestionOp(&stack, 0, 0, 1);
                                        Tuple *argDst = RdrTopStackDst(stack, 0, g_103ea4cc);
                                        Tuple *cb = Tuple::MakeExcept(OP_CAST_BEGIN, node->Type());
                                        Tuple::AppendSrc(cb, argDst);
                                        Tuple::InsertListAfter(stack->tail, cb, 0);
                                        stack->tail = cb;
                                        Tuple *ce = Tuple::MakeExcept(OP_CAST_END, g_103ea4bc);
                                        Tuple *ceBlk = Tuple::MakeBlock();
                                        ce->target = ceBlk;
                                        Tuple::InsertListAfter(ceBlk, stack->head->next, 0);
                                        stack->head->next = ce;
                                        ce->prev = stack->head;
                                        stack->tail = ce;
                                        Tuple *a, *b;
                                        RdrTopStackMerge(&stack, &a, &b, 1);
                                    }
                                    curScan = nxt;
                                }
                                RdrFreePreList(stack);
                                RdrFreePostList(stack);
                                Tuple::FreeList(stack->head->next);
                                stack->tail = stack->head;
                                RdrTupStackPop(&stack);
                                dst = 0;
                            }
                        }
                    }
                }
            RdrFreePreList(stack);
            RdrFreePostList(stack);
            if (dst) {
                    Tuple *cb = Tuple::MakeExcept(OP_CAST_BEGIN, node->Type());
                    Tuple::AppendSrc(cb, dst);
                    Tuple::InsertListAfter(stack->tail, cb, 0);
                    stack->tail = cb;
                    Tuple *ce = Tuple::MakeExcept(OP_CAST_END, g_103ea4bc);
                    Tuple *ceBlk = Tuple::MakeBlock();
                    ce->target = ceBlk;
                    Tuple::InsertListAfter(ceBlk, stack->head->next, 0);
                    stack->head->next = ce;
                    ce->prev = stack->head;
                    stack->tail = ce;
                    if (dst->kind == 7 && dst->ival == 0) {
                        Tuple *br = Tuple::MakeBranch(OP_BRANCH, 0, 0, 0, (Tuple *)tls_s.curScopeId,
                                                      Tuple::InsertListAfter, stack->tail);
                        stack->tail = br;
                        tls_s.endLabelIsInsert = 1;
                    }
                }
            }
            for (tagILTREE *t = node->tree->parent; t; t = t->parent) {
                if (t->op == P1_QUESTION) {
                    Tuple::InsertListAfter(stack->tail, Tuple::MakeIntConst(g_103ea4bc, 0), 0);
                    break;
                }
            }
            break;
        }

        case P1_TEXTCONST:
            RdrTupStackPush(&stack, Tuple::MakeTextConst((char *)node->ival));
            break;

        default:
            assert(g_1002a820, 0xed1);
            break;
        }

        if (op == P1_INDIR) {
            unsigned bt = node->Type().BaseType();
            isIndirectStore = (bt == 3 || bt == 4) ? 1 : 0;
        } else {
            isIndirectStore = 0;
        }

        if (op == P1_EOEXPR || (Expdat_nodeattrib[op] & 0x1000)) {
            if (done)
                break;
            if (!stack)
                continue;
            if (tls_s.curScopeId && emitPragma) {
                Tuple *p = Tuple::MakePragma(OP_PRAGMA_START);
                p->pragmaVal = tls_s.curScopeId;
                p->isEndPragma = 1;
                Tuple::InsertListAfter(cur, p, 0);
                cur = p;
            }
            tagTUPSTACK *pre = stack->prelist;
            while (pre) {
                cur = RdrTupStackGen(pre, cur);
                RdrTupStackPop(&pre);
            }
            stack->prelist = 0;
            Tuple *body = stack->tail;
            if (stack->flags & 0x20) {
                SduRemoveTree(body);
                body = Tuple::GetListTail(stack->head);
            } else {
                body = SduRemoveNoEffect(body, 0);
                if ((body->flags & 1) && body->opcode == OP_NOP) {
                    Tuple *prev = body->prev;
                    if (((1u << prev->kind) & 0xffe) && prev->kind == 6)
                        SduRemoveNoEffect(prev, 0);
                }
            }
            stack->tail = body;
            if (stack->head->next) {
                Tuple *list = stack->head->next;
                Tuple *after = cur->next;
                cur->next = list;
                list->prev = cur;
                if (after) {
                    Tuple *p = list;
                    while (p->next) p = p->next;
                    p->next = after;
                    after->prev = p;
                }
                cur = stack->tail;
                stack->head->next = 0;
                stack->tail = stack->head;
            }
            tagTUPSTACK *post = stack->postlist;
            while (post) {
                cur = RdrTupStackGen(post, cur);
                RdrTupStackPop(&post);
            }
            stack->postlist = 0;
            if (stack->head->next)
                stack->head->next->prev = 0;
            tagTUPSTACK *nextStack = stack->next;
            if (stack->extra)
                Tuple::FreeList(stack->extra);
            stack->head->next = 0;
            stack->tail = stack->head;
            stack->next = tls_s.freeStacks;
            tls_s.freeStacks = stack;
            stack = nextStack;
            if (tls_s.curScopeId && emitPragma) {
                Tuple *p = Tuple::MakePragma(OP_PRAGMA_END);
                p->pragmaVal = tls_s.curScopeId;
                p->isEndPragma = 1;
                Tuple::InsertListAfter(cur, p, 0);
                cur = p;
                tls_s.curScopeId = 0;
            }
        } else if (done) {
            break;
        }
    }

    *pstack = stack;
    return cur;
}
