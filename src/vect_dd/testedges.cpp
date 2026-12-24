// build: ltcg /GS
// Pairwise data-dependence tests on the references in each alias class.
#include "vect.h"
struct tagBLOCK {
    char field_0[0xac];
    Tuple *loop;
};
struct tagDDReference {
    tagDDReference *next;
    int field_4;
    Tuple *statement;
    tagBLOCK *block;
    int field_10, depth, dimensions;
};
struct AliasClass {
    tagDDReference *references;
    int active;
    char field_8[0x18];
};
struct DVLIST {
    int count;
    unsigned *directions;
};
struct tagDDEdge {
    char field_0[0x20];
    int count;
};
// The compiler's thread state. Defined here, not extern, so that this file's own link leaves it at offset 0.
struct ThreadBlock {
    char field_0[0xf5b8];
    tagDDEdge *edges;                               // 0xf5b8
    int field_f5bc;
    int references;                                 // 0xf5c0
};
__declspec(thread) ThreadBlock tls_block;
char *getmem(unsigned, unsigned);
class DataDependence {
    static bool DD_DetermineCommonLoops(tagDDReference *, tagDDReference *, Tuple **const, int *);
    static void DD_CreateReferencePairEdges2(tagDDReference *, tagDDReference *, int, Tuple **const, DVLIST *, Tuple *, int);
    static void DD_MarkNestWithBadDD(Tuple *);
    static void DD_AddAllEdges(tagDDReference *, tagDDReference *);
    static void DD_CreateSelfReferenceOutput(tagDDReference *);
    static int DD_AnalyzeSubscripts(Subscript *, Subscript *, char *const);
    static __declspec(noinline) bool DD_TestSeparableDependence(int, char *const, int, tagDDReference *, Subscript *,
                                           tagDDReference *, Subscript *, int, Tuple **const,
                                           DVLIST *, DVLIST **, unsigned *, unsigned *, Tuple **);
    static int DD_PartitionSubscripts(unsigned char *const, tagDDReference *, tagDDReference *, int, Tuple **const);
    static void DD_TestAndAddEdges(tagDDReference *, tagDDReference *, Tuple *, DVLIST *);
    static void DD_TestReferences(tagFUNC *, Tuple *, bool *);
};

// The mask of a subscript's dimension; dimensions count from 1.
static __forceinline unsigned char DimensionMask(Subscript *s)
{
    int number = s->number;
    __assume(number > 0);
    unsigned char mask = (unsigned char)(1u << (number - 1));
    __assume(mask != 0);
    return mask;
}

// Start with one group per real dimension. Coefficients that mention
// the same loop join groups and no longer use the separable test.
// @ 0x100ed150 forced 0,1,11,12,14,15,2,3,4,5,6,16,17,20,21,27,28,22,23,24,18,19,7,8,9,10,13,25,26/29,30,31,32; counts entry=1000 fill L7#2=1/9 L32#1=1/99; speed off; reg _bit$1 ebx; reg _i$1 esi; prio _first$1 16; slot tv493 -12; slot _y$2$3822 -8; order 2 2 < 1
int DataDependence::DD_PartitionSubscripts(unsigned char *const groups, tagDDReference *a,
                                          tagDDReference *b, int depth, Tuple **const)
{
    Subscript *left[8], *right[8];
    Subscript *x = (Subscript *)a->statement->field_14;
    Subscript *y = (Subscript *)b->statement->field_14;
    int n = 0;
    for (; x && y; x = x->next, y = y->next) {
        if (x->coefficients || !x->field_c) {
            x->field_30[2] = 0;
            unsigned char group = DimensionMask(y);
            left[n] = x;
            right[n] = y;
            y->field_30[2] = 0;
            groups[n++] = group;
        }
    }
    for (int level = 1; level <= depth; ++level) {
        int first = -1;
        for (int i = 0; i < n; ++i) {
            for (int bit = 0; bit <= 7; ++bit) {
                if (bit >= n)
                    break;
                unsigned char group = groups[i];
                if (!group || !(group & (1u << bit)))
                    continue;
                int number = bit + 1;
                x = (Subscript *)a->statement->field_14;
                y = (Subscript *)b->statement->field_14;
                while (x && x->number != number) {
                    x = x->next;
                    y = y->next;
                }
                if ((x->field_28 & (1u << (level - 1))) || (y->field_28 & (1u << (level - 1)))) {
                    if (first == -1) {
                        first = i;
                    } else {
                        groups[first] |= group;
                        groups[i] = 0;
                        if (left[first]) {
                            left[first]->field_30[2] = 1;
                            right[first]->field_30[2] = 1;
                            left[first] = 0;
                            right[first] = 0;
                        }
                        if (left[i]) {
                            left[i]->field_30[2] = 1;
                            right[i]->field_30[2] = 1;
                            left[i] = 0;
                            right[i] = 0;
                        }
                    }
                }
            }
        }
    }
    return n;
}

// The assertion keeps each compare with zero a compare of the member in memory.
static __forceinline Coefficient *Coefficients(Subscript *s)
{
    Coefficient *value = s->coefficients;
    __assume(s != 0);
    return value;
}

static __forceinline int FieldC(Subscript *s)
{
    int value = s->field_c;
    __assume(s != 0);
    return value;
}

// A stand-in for the function of subq_100eccc0.cpp: what it reads and what it leaves
// alone (the last but one parameter) decides which arguments its caller passes.
bool DataDependence::DD_TestSeparableDependence(int n, char *const levels, int dimension,
                                                tagDDReference *a, Subscript *x, tagDDReference *b, Subscript *y,
                                                int depth, Tuple **const loops, DVLIST *scratch, DVLIST **list,
                                                unsigned *lastLevel, unsigned *, Tuple **loop)
{
    *scratch->directions = (depth & 7u) << 28;
    if (!DD_AnalyzeSubscripts(x, y, levels)) {
        *loop = loops[n];
        return true;
    }
    *lastLevel = *levels;
    if (depth < dimension)
        return true;
    DD_AddAllEdges(a, b);
    *list = scratch;
    return n != 0;
}

// @ 0x100ecb90 open 95% regalloc: one zero is kept in a register for the two stores that clear `groups`, the first call and the count; the original has `and [m], 0` twice, `push 0`, and a zero of its own for the count. It does so here when the count is volatile, or when groups is cleared as two floats (but with fldz). No assertion or barrier in between and no spelling of the clearing splits it; the call of DD_CreateReferencePairEdges2 needs conv dead=2,3,6
void DataDependence::DD_TestAndAddEdges(tagDDReference *a, tagDDReference *b, Tuple *, DVLIST *scratch)
{
    Tuple *loops[8];
    unsigned char groups[8] = {};
    char levels[8];
    int depth;
    if (!DD_DetermineCommonLoops(a, b, loops, &depth)) {
        DD_MarkNestWithBadDD(a->block->loop);
        DD_MarkNestWithBadDD(b->block->loop);
        return;
    }
    unsigned initial = (depth & 7u) << 28;
    DVLIST *list = (DVLIST *)getmem(0x21, sizeof(DVLIST));
    unsigned *directions = (unsigned *)getmem(0x21, sizeof(unsigned));
    list->directions = directions;
    directions[0] = initial;
    list->count = 1;
    if (a->dimensions != b->dimensions) {
        DD_CreateReferencePairEdges2(a, b, depth, loops, list, 0, 0);
        return;
    }
    DD_PartitionSubscripts(groups, a, b, depth, loops);
    Subscript *x = (Subscript *)a->statement->field_14;
    Subscript *y = (Subscript *)b->statement->field_14;
    unsigned lastLevel, unused;
    int dimension = 0;
    Tuple *volatile loop = 0;       // volatile: its zero is stored, not kept in a register with the others
    for (; x && y; x = x->next, y = y->next) {
        if ((Coefficients(x) || !FieldC(x)) && !x->field_30[2]) {
            ++dimension;
            int n = DD_AnalyzeSubscripts(x, y, levels);
            if (!DD_TestSeparableDependence(n, levels, dimension, a, x, b, y, depth, loops,
                                            scratch, &list, &lastLevel, &unused, (Tuple **)&loop))
                return;
        }
    }
    DD_CreateReferencePairEdges2(a, b, depth, loops, list, loop, dimension);
}

// @ 0x100ec9f0 forced 0,1,2,3,4,5,10,6,7,8,9,11,12,13,14,20,23,24,25,26,27,28,29,30,16,17,18,19,22,15,31,32,21; frame align pad; counts entry=1000 fill L29#1=1/999 L29#2=1/999 L29#3=999/1; speed off; slot _scratch$1$3876 -8; slot _fallback$1$3879 -12; slot tv387 -16; order 0 8 < 6
void DataDependence::DD_TestReferences(tagFUNC *, Tuple *loop, bool *failed)
{
    AliasClass *table = (AliasClass *)((VectInfo *)loop->field_3c)->field_a4;
    *failed = false;
    if (!table)
        return;
    DVLIST *scratch = (DVLIST *)getmem(0x21, sizeof(DVLIST));
    scratch->directions = (unsigned *)getmem(0x21, 512 * sizeof(unsigned));
    if (table[0].references)
        return;
    int fallback = 0;
    for (int group = 2; table[group].active; ++group) {
        for (tagDDReference *a = table[group].references; a; a = a->next) {
            if (((VectInfo *)a->block->loop->field_3c)->badDependence || a->statement->opcode != 0x510)
                continue;
            bool past = false;
            for (tagDDReference *b = table[group].references; b; b = b->next) {
                if (((VectInfo *)b->block->loop->field_3c)->badDependence)
                    continue;
                if (b == a) {
                    if (b->statement->opcode == 0x510)
                        DD_CreateSelfReferenceOutput(b);
                    past = true;
                    continue;
                }
                if (tls_block.edges->count > 10 * tls_block.references || tls_block.edges->count > 2048) {
                    *failed = true;
                    return;
                }
                if (a->dimensions != b->dimensions || a->dimensions > a->depth || b->dimensions > b->depth) {
                    DD_AddAllEdges(a, b);
                    ++fallback;
                    if (fallback > 100) {
                        *failed = true;
                        return;
                    }
                } else if ((past && b->statement->opcode == 0x510) || b->statement->opcode == 0x512) {
                    DD_TestAndAddEdges(a, b, loop, scratch);
                }
            }
        }
    }
}
