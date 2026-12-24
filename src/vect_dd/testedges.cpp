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
extern __declspec(thread) tagDDEdge *tls_f5b8;
extern __declspec(thread) int tls_f5c0;
char *getmem(unsigned, unsigned);
class DataDependence {
    static bool DD_DetermineCommonLoops(tagDDReference *, tagDDReference *, Tuple **const, int *);
    static void DD_CreateReferencePairEdges2(tagDDReference *, tagDDReference *, int, Tuple **const, DVLIST *, Tuple *, int);
    static void DD_MarkNestWithBadDD(Tuple *);
    static void DD_AddAllEdges(tagDDReference *, tagDDReference *);
    static void DD_CreateSelfReferenceOutput(tagDDReference *);
    static int DD_AnalyzeSubscripts(Subscript *, Subscript *, char *const);
    static bool DD_TestSeparableDependence(int, char *const, int, tagDDReference *, Subscript *,
                                           tagDDReference *, Subscript *, int, Tuple **const,
                                           DVLIST *, DVLIST **, unsigned *, unsigned *, Tuple **);
    static int DD_PartitionSubscripts(unsigned char *const, tagDDReference *, tagDDReference *, int, Tuple **const);
    static void DD_TestAndAddEdges(tagDDReference *, tagDDReference *, Tuple *, DVLIST *);
    static void DD_TestReferences(tagFUNC *, Tuple *, bool *);
};

// Start with one group per real dimension. Coefficients that mention
// the same loop join groups and no longer use the separable test.
// @ 0x100ed150 open 96% layout: the merge path stays hot, and the saved group mask changes slots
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
            left[n] = x;
            right[n] = y;
            y->field_30[2] = 0;
            groups[n++] = (unsigned char)(1u << (y->number - 1));
        }
    }
    // The mask index counts up while the remaining depth counts down.
    for (int level = 0; depth >= 1; ++level, --depth) {
        int first = -1;
        for (int i = 0; i < n; ++i) {
            for (int bit = 0; bit <= 7; ++bit) {
                if (bit >= n)
                    break;
                unsigned char group = groups[i];
                if (!group || !(group & (1u << bit)))
                    continue;
                x = (Subscript *)a->statement->field_14;
                y = (Subscript *)b->statement->field_14;
                while (x && x->number != bit + 1) {
                    x = x->next;
                    y = y->next;
                }
                if ((x->field_28 & (1u << level)) || (y->field_28 & (1u << level))) {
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

// @ 0x100ecb90 open 92% frame: separable-test outputs have distinct slots and the callee argument lists retain unused inputs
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
    Tuple *loop = 0;
    unsigned lastLevel, unused;
    int dimension = 0;
    for (; x && y; x = x->next, y = y->next) {
        if ((x->coefficients || !x->field_c) && !x->field_30[2]) {
            ++dimension;
            int n = DD_AnalyzeSubscripts(x, y, levels);
            if (!DD_TestSeparableDependence(n, levels, dimension, a, x, b, y, depth, loops,
                                            scratch, &list, &lastLevel, &unused, &loop))
                return;
        }
    }
    DD_CreateReferencePairEdges2(a, b, depth, loops, list, loop, dimension);
}

// @ 0x100ec9f0 open 94% frame: LTCG skips the unused loop load, but the frame is still 0x14 rather than 0x18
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
                if (tls_f5b8->count > 10 * tls_f5c0 || tls_f5b8->count > 2048) {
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
