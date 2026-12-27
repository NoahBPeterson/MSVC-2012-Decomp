// build: /Zc:wchar_t-
// The deepest evaluation stack reached from one instruction of a managed function on.
struct tagSYM;
struct tagSYMBOL;
struct tagREGION;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct LabelInfo;

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;                             // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *target;                                  // 0x18: of a switch case, its label
    void *block;
    int line;
    union {                                         // 0x24
        tagSYM *sym;
        struct { unsigned char visited, level; };
    };
    Tuple *evaluated;                               // 0x28: of a block, what it leaves on the stack
    LabelInfo *labelInfo;                           // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;
    int field_38;
    Tuple *condSetters;                             // 0x3c
    Tuple *cases;                                   // 0x40

    static int HasBranchLabel(Tuple *t);
    static Tuple *FindPrev(Tuple *t, unsigned char kind);
};

#pragma pack(push, 1)
struct tagSYM { char field_0[0x37]; Tuple *label; };
struct LabelInfo { char field_0[0x3b]; int level; };        // the stack level at the label
struct tagSYMBOL {
    int field_0;
    unsigned short *name;                           // 4
    char field_8[0x33];
    unsigned base : 5;                              // 0x3b: the base type of what the function returns
    unsigned field_3b : 27;
};
#pragma pack(pop)

struct tagFUNC { tagSYMBOL *symbol; };
struct tagMOD { int field_0; unsigned short *name; char field_8[0x380]; unsigned char flags; };

extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) tagFUNC *tls_dccc;        // the function being compiled
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_12850;            // the stack level the search started from

__declspec(noreturn) void assert(const unsigned short *, int);
__declspec(noreturn) void __cdecl fatal(int, ...);
__declspec(noreturn) void __cdecl fatal_sz(int, ...);
unsigned short *SSGetUnameW(tagSYMBOL *);
int WvmFuncReturnsByRef(tagSYMBOL *);
int WvmGetStackLevelAfterInstruction(Tuple *t, int level);

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define IS_MSIL(op) ((op) > 0x5bb && (op) < 0x71d)

static __forceinline bool IsMsil(unsigned op)
{
    if (op <= 0x5bb)
        return false;
    if (op >= 0x71d)
        return false;
    return true;
}
static __forceinline bool IsUnconditional(unsigned op)
{
    return op == 0x627 || (op != 0x54d && (!IsMsil(op) || op == 0x63f || op == 0x6ae || op == 0x6af));
}

// The assertion after the read keeps the byte in a register of its own (docs/codegen.md, "Reading fields").
static __forceinline unsigned char IsVisited(Tuple *t)
{
    unsigned char visited = t->visited;
    __assume(t != 0);
    return visited;
}

// @ 0x100efeb0 forced 0,1,2,3,4,5,11,9,12,15,38,48,49,50,53,37,54,55,89,51,52,64,13,14,16,17,23,26,27,28,29,30,31,32,33,34,35,36~,79,84,56,94,6,10,18,21,22,61,39,46,47,40,41,42,45,43,44,85,86,87,7,8~,57,62,63,88/19,20,24,25,93,58,59,60,65,66,67,68,69,70,71,91,72,73,74,75,76,77,78,80,81,82,83,90,92; prio t first
int WvmGetMaxStackLevelRecurse(Tuple *t, int level)
{
    tagFUNC *func = tls_dccc;
    int deepest = level;
    for (; t; t = t->next) {
        if (IS_MSIL(t->opcode)) {
            t->level = (unsigned char)level;
            level = WvmGetStackLevelAfterInstruction(t, level);
            deepest = MAX(deepest, level);
        } else {
            switch (t->opcode) {
            case 0x549: case 0x54d: case 0x54e: case 0x551: case 0x56d: case 0x56e: case 0x56f:
            case 0x571: case 0x572: case 0x573: case 0x574: case 0x578: case 0x579: case 0x57a:
            case 0x57d: case 0x57e: case 0x57f: case 0x581: case 0x586: case 0x589: case 0x58b:
                break;
            case 0x54a: case 0x570: case 0x575: case 0x587: case 0x58c:
                if (level != 0)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x436);
                if (tls_850->flags & 4) {
                    t->visited = 1;
                    return deepest;
                }
                break;
            case 0x54b: case 0x54c:
                level = 0;
                break;
            default:
                if (t->flags & 1)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x442);
                break;
            }
        }
        unsigned char kind = t->kind;
        if (kind == 0x1a) {
            if (IsVisited(t))
                return deepest;
            t->labelInfo->level = level;
        } else if (kind == 0x11) {
            if (!Tuple::HasBranchLabel(t))
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x45b);
            Tuple *label = t->src->sym->label;
            if (IsVisited(label)) {
                if (t->opcode == 0x6ae) {
                    if (tls_12850) {
                        if (label->labelInfo->level != 0)
                            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x466);
                        return deepest;
                    }
                    level = 0;
                }
                if (label->labelInfo->level != level)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x46f);
            } else {
                if (t->opcode == 0x6ae) {
                    if (tls_12850) {
                        t->visited = 1;
                        return deepest;
                    }
                    level = 0;
                }
                int depth = WvmGetMaxStackLevelRecurse(label, level);
                deepest = MAX(deepest, depth);
            }
            if (t->kind == 0x11 && !t->condSetters && IsUnconditional(t->opcode)) {
                t->visited = 1;
                return deepest;
            }
        } else if (kind == 0x13) {
            for (Tuple *c = t->cases; c; c = c->next) {
                Tuple *label = c->target;
                if (IsVisited(label)) {
                    if (label->labelInfo->level != level)
                        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x49e);
                } else {
                    int depth = WvmGetMaxStackLevelRecurse(label, level);
                    deepest = MAX(deepest, depth);
                }
            }
        } else if (kind == 0xf) {
            if (tls_850->flags & 4) {
                if (level != 0 && (t->opcode != 0x6ac || level != 1))
                    fatal(0x160, SSGetUnameW(func->symbol), tls_850->name);
            } else {
                if (level != 0 && (t->opcode != 0x6ac || level != 1))
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x4bf);
            }
            t->visited = 1;
            return deepest;
        } else if (t->opcode == 0x675) {
            if (level != 0 && !(tls_850->flags & 4))
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x4c8);
            t->visited = 1;
            return deepest;
        } else if (t->opcode == 0x5a1) {
            if (level != 0)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x4d0);
        } else if (t->opcode == 0x593) {
            Tuple *value = Tuple::FindPrev(t, 0x19)->evaluated;
            if (!value || (value->opcode && tls_dcf4)) {
                if (tls_850->flags & 4)
                    fatal_sz(0x160, func->symbol->name, tls_850->name);
                if (func->symbol->base != 0xe && !WvmFuncReturnsByRef(func->symbol))
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x4e2);
            }
            return deepest;
        }
        t->visited = 1;
    }
    if (tls_850->flags & 4)
        fatal_sz(0x160, func->symbol->name, tls_850->name);
    unsigned base = func->symbol->base;
    __assume(func->symbol != 0);                    // keeps the comparison 32 bits wide, as in the original
    if (base != 0xe)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x4f3);
    return deepest;
}
