// The driver of the SSA store combining: it offers every store of a function to PpSsaBlockSIMD, and goes over the
// function again, up to four times in all, as long as something was combined.
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *firstTuple;              // 0x1c
    Tuple *lastTuple;               // 0x20
};
struct tagFLOW {
    tagBLOCK *firstBlock;           // 0x00
    tagBLOCK *lastBlock;            // 0x04
};
struct tagFUNC {
    char field_0[8];
    tagFLOW *flow;                  // 0x08
    char field_c[0x3c];
    int firstLine;                  // 0x48
};

extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) unsigned tls_dc50;    // number of blocks
extern __declspec(thread) int tls_dcb0;         // the current source line
extern __declspec(thread) int tls_dcbc;         // the same, counted from the function's first line

int PpSsaBlockSIMD(Tuple *t, Tuple **out);

static __forceinline unsigned short Size(const TupleType &type)
{
    return type.bits & 0xfff;
}

// The same test as in PpSsaIsCandidateStore (subq_1007e6b0.cpp). Without the assertion c2 shares the
// member's offset 16 with the size limit 16.
static __forceinline bool IsVectorLeaf(Tuple *t)
{
    const TupleType &type = t->type;
    __assume(&type != 0);
    return TupleType::EquivType(type, g_103e7370) ||
           TupleType::EquivType(type, g_103e736c) ||
           TupleType::EquivType(type, g_103e7368) ||
           (type.BaseType() == 0xc && Size(type) <= 16) ||
           (type.BaseType() == 0xd && Size(type) <= 16) ||
           (type.BaseType() == 0xe && Size(type) <= 16);
}

// The opcodes, and the tests for each, are those of PpSsaIsCandidateStore.
static __forceinline bool MayCombine(Tuple *t)
{
    switch ((unsigned)t->opcode) {
    case 0x151: case 0x33c:
        if (!IsVectorLeaf(t->src) || !IsVectorLeaf(t->dst))
            return false;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (Size(t->type) >= 16)
            return false;
        break;
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x344: case 0x345:
    case 0x32b:
        break;
    case 0x32a:     // a group of its own: the original compares 0x32a and 0x32b one by one
        break;
    default:
        return false;
    }
    return true;
}

// @ 0x1007de40 forced 0,1,2,3,4,5,6,7,8,9,10,19,49,50,51,52,53,54,55,11,45,46,47,12,13,14,15,16,17,18~,41,42,44~,20,21,22,23,26,27,29,30,31,32,33,34,37,38,40,48,43/24,25,28,35,36,39; frame align on; reg _func$1 ecx; reg t473 ecx
void PpSsaCombineStores(tagFUNC *func)
{
    if (tls_1073c == 1 || tls_dc50 >= 2000)
        return;
    int round = 0;
    int changed;
    do {
        changed = 0;
        Tuple *last = func->flow->lastBlock->lastTuple;
        Tuple *next;
        for (Tuple *t = func->flow->firstBlock->firstTuple->next; t != last; t = next) {
            next = t->next;
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            tls_dcbc = t->line;
            if (t->line)
                tls_dcb0 = func->firstLine + t->line;
            if (!MayCombine(t))
                continue;
            Tuple *resume;
            if (PpSsaBlockSIMD(t, &resume)) {
                changed = 1;
                if (resume)
                    next = resume;
            }
        }
    } while (++round < 4 && changed);
}
