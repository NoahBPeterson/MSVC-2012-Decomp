// Vectoriser: a run-time test in front of a vector loop for the instruction set that it needs.
template <class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;

struct tagSYMBOL;
struct tagSYM;
struct tagFUNC;
class Tuple;

// The values of __isa_available in the C library. The names of the members are ours.
enum ISA_AVAILABILITY { ISA_X86 = 0, ISA_SSE2 = 1, ISA_SSE42 = 2, ISA_AVX = 3 };
enum POGOBRANCHTYPE { PogoBranchDefault, PogoBranchTaken, PogoBranchNotTaken, PogoBranchOther };
enum { OP_COMPARE = 0x53d, OP_BRANCH = 0x546 };

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;                  // 4
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                      // 0x1c
    char field_20[0xb0];
    __int64 count;                      // 0xd0: how often it ran, from the profile
};

struct tagPROBEINFO {
    char field_0[0x16];
    unsigned short flags;               // 0x16
    char field_18[8];
    __int64 taken;                      // 0x20
    __int64 count;                      // 0x28
};

class Tuple {
public:
    typedef void (*Inserter)(Tuple *, Tuple *);
    void *vtable;
    Tuple *next;                        // 4
    char field_8[0x1c];
    tagSYM *sym;                        // 0x24
    char field_28[0xc];
    Tuple *dst;                         // 0x34

    static tagBLOCK *FindBlock(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *target, Tuple *leaf, Tuple *compare,
                             Inserter, Tuple *where);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpCompare(unsigned long opcode, TupleType, Tuple *, Tuple *, Inserter, Tuple *where);
    static Tuple *MakeUserVar(tagSYMBOL *);
};

struct ArchExtensionSupport {           // what the command line lets the compiler use
    bool field_0, field_1, field_2;
    bool sse42;                         // 3
    bool avx;                           // 4
};
struct tagMOD {
    char field_0[0x360];
    ArchExtensionSupport arch;          // 0x360
};

extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) int tls_1073c;        // 2: a profile is in use
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> IsaAvailableSymbol;
extern TupleType g_103f38a0;            // a 4-byte integer

unsigned SSSetPASIndex(tagSYMBOL *, unsigned index);
tagBLOCK *VNF_InsertStmtBlock(tagFUNC *, tagBLOCK *, Tuple *);
tagPROBEINFO *PogoSetBranchInfo(Tuple *, POGOBRANCHTYPE, unsigned);
void PogoSetBranchProb(Tuple *);

// The original reads the module again for each flag. The reference keeps the two reads apart (docs/codegen.md, "Reading
// fields"); the assertion on the address gives both flags one shared displacement, as in cgintrin/packing.cpp.
static __forceinline const ArchExtensionSupport *Arch()
{
    tagMOD *&module = tls_850;
    const ArchExtensionSupport *arch = &module->arch;
    __assume(arch != 0);
    return arch;
}

// Puts a test of __isa_available in front of the vector loop, with a branch to the scalar one, unless the options
// already promise the instruction set that the vector loop needs.
// @ 0x101b1280 forced 0,2,4,5,13,6,12,1,3/7,8,9,10,11; frame align pad
bool VECT_IsaRuntimeChecks(tagFUNC *func, Tuple *loop, Tuple *scalarLoop, ISA_AVAILABILITY needed)
{
    ISA_AVAILABILITY known = ISA_SSE2;
    bool sse42 = Arch()->sse42;
    if (sse42)
        known = ISA_SSE42;
    bool avx = Arch()->avx;
    if (avx)
        known = ISA_AVX;
    if (needed <= known)
        return false;

    tagBLOCK *block = Tuple::FindBlock(loop);
    tagBLOCK *test = VNF_InsertStmtBlock(func, block, block->marker->next);
    Tuple *available = Tuple::MakeUserVar(IsaAvailableSymbol.value);
    SSSetPASIndex(available->sym->symbol, 1);
    Tuple *level = Tuple::MakeIntConst(g_103f38a0, needed);
    Tuple *compare = Tuple::MakeTmpCompare(OP_COMPARE, g_103f38a0, available, level, Tuple::InsertBefore, test->marker);
    Tuple *branch = Tuple::MakeBranch(OP_BRANCH, 3, scalarLoop, compare->dst, compare, Tuple::InsertBefore,
                                      test->marker);
    if (tls_1073c == 2) {
        tagPROBEINFO *info = PogoSetBranchInfo(branch, PogoBranchOther, 0);
        info->count = block->count;
        info->flags |= 0x10;
        info->taken = info->count > 0 ? 1 : 0;
        PogoSetBranchProb(branch);
    }
    return true;
}
