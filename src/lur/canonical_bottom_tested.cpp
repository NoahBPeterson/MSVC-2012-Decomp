// Whether a loop has the canonical form with its test at the bottom (lur.obj), and why not.
struct tagLOOP;
enum LUR_ANALYSIS_RESULT { LUR_OK = 0, LUR_CONDITION = 7, LUR_EXITS = 9, LUR_NO_COMPARE = 0xb, LUR_NOT_COUNTED = 0x1a };

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c: 0x11 a conditional branch
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;        // 0x0f: bits 0 to 4
    unsigned char field_10[0x3c - 0x10];
    Tuple *condSetter;              // 0x3c
};

struct tagBLOCK;

// An edge of the flow graph.
struct Edge {
    Edge *next;                     // 0x00
    unsigned char field_4[8];
    tagBLOCK *target;               // 0x0c
};

struct tagBLOCK {
    unsigned char field_0[0xc];
    Edge *successors;               // 0x0c
    unsigned char field_10[0xac - 0x10];
    tagLOOP *loop;                  // 0xac
};

struct LurExit {
    tagBLOCK *block;                // 0x00
    LurExit *next;                  // 0x04
};

struct tagLOOP {
    unsigned char field_0[0x24];
    LurExit *exits;                 // 0x24
    unsigned char field_28[0x4c - 0x28];
    unsigned char flags;            // 0x4c
};

extern __declspec(thread) unsigned char tls_f5ad;       // a test for "not equal" will do

// Whether a branch with this opcode makes its comparison itself.
// The bounds are tested in separate statements: one condition would become a single unsigned range test.
static __forceinline int ComparesAndBranches(unsigned op)
{
    if (op == 0x54d)
        return 1;
    if (op <= 0x5bb)
        return 0;
    if (op >= 0x71d)
        return 0;
    return op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

// An int from a function of its own: a plain `|= condition == 2` leaves out the original's `xor eax, eax`.
static __forceinline int IsNotEqual(unsigned char c)
{
    if (c == 2)
        return 1;
    return 0;
}

// @ 0x100883a0 forced 0,1,2,10,11,12,13,14,15,16,17,19,22,23,24,37,40,20,18,39,25,26,27,30,32,33,28,29,31,36,34,35,3,4,38/5,6,7,8,9,21; reg _count$1 edi; reg _target$1 ebx; reg _condition$1 dl; reg _canonical$1 dh; reg _exit$1 edx; reg _loop$1#1 edi; reg _loop$1#2 eax; reg _loop$1#3 edi
int LurCanonicalBottomTestedWithAnalysis(tagLOOP *loop, Tuple *branch, unsigned char counted,
                                         LUR_ANALYSIS_RESULT *result)
{
    *result = LUR_OK;
    if (!branch || branch->kind != 0x11) {
        *result = LUR_NO_COMPARE;
        return 0;
    }
    if (!branch->condSetter && !ComparesAndBranches(branch->opcode)) {
        *result = LUR_NO_COMPARE;
        return 0;
    }
    unsigned char condition = branch->condition & 0x1f;
    unsigned char canonical = condition == 6 || condition == 5 || condition == 4 || condition == 3;
    if (tls_f5ad)
        canonical |= IsNotEqual(condition);
    if (!canonical) {
        *result = LUR_CONDITION;
        return 0;
    }
    if (counted && !(loop->flags & 2)) {
        *result = LUR_NOT_COUNTED;
        return 0;
    }
    int count = 0;
    for (LurExit *exit = loop->exits; exit; exit = exit->next)
        count++;
    if (count != 1) {
        // Every exit has to leave the loop for the same block.
        tagBLOCK *target = 0;
        for (LurExit *e = loop->exits; e; e = e->next) {
            for (Edge *s = e->block->successors; s; s = s->next) {
                if (s->target->loop == loop)
                    continue;
                if (!target) {
                    target = s->target;
                } else if (target != s->target) {
                    *result = LUR_EXITS;
                    return 0;
                }
            }
        }
    }
    return 1;
}
