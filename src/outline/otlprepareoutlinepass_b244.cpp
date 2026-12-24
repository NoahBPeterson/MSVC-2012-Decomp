// build: ltcg /EHs-c-
// Records the nesting of the blocks of a function before parts of it are outlined.
#include "fleet/tuple_s062.h"
#include <string.h>
#pragma intrinsic(memset)

struct tagFUNC;
struct tagSYM;
struct tagSYMBOL;
struct tagBLKNEST;
struct tagMOD;

char *__fastcall getmem(unsigned pool, unsigned size);

// One entry of the per-thread symbol table.
struct tagSYM {
    char field_0[8];
    unsigned char kind;                 // +8
    char field_9[0x38 - 9];
    unsigned char nestDepth;            // +0x38: the block nesting depth of a local
    char field_39[0x64 - 0x39];
};
struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    unsigned field_8;
    tagSYM items[1];                    // +0xc
};
struct SymTable { char field_0[0x10]; SymChunk *head; };
struct OutlineTls {
    char field_0[0x850];
    tagMOD *mod;                        // +0x850
    char field_854[0x11534 - 0x854];
    SymTable *symbols;                  // +0x11534
    char field_11538[0x11570 - 0x11538];
    tagBLKNEST *nestRoot;               // +0x11570
    tagBLKNEST **nestLookup;            // +0x11574: the nest node of every block number
    int field_11578;
};
__declspec(thread) OutlineTls tls_0;

// One node of the debug-scope list: a nesting level and the neighbours.
struct DebugScope {
    unsigned short level;
    char pad_2[6];
    DebugScope *prev;
    DebugScope *next;
    char pad_10[8];
};

struct tagBLKNEST {
    tagBLKNEST *next;
    tagBLKNEST *child;
    tagBLKNEST *lastChild;
    tagBLKNEST *field_c;                // the parent
    Tuple *field_10;
    Tuple *field_14;
    int field_18;                       // the nesting depth
    DebugScope *first_scope;
    DebugScope *last_scope;
    unsigned char flag;                 // +0x24
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                       // +0x1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
};

struct tagFUNC {
    tagSYMBOL *symbol;                  // +0
    int field_4;
    tagFLOWGRAPH *graph;                // +8
    char pad_c[0x28 - 0xc];
    DebugScope *scopes;                 // +0x28
};

// The symbols a block-begin tuple declares.
struct SymList {
    SymList *next;
    tagSYMBOL *symbol;
};

tagSYM *__fastcall SSGetBESym(tagSYMBOL *);
void __fastcall OtlFillBlkNestLookup(tagBLKNEST *);

// The block number kept in a block tuple.
#define NEST_INDEX(t) (*(unsigned short *)&(t)->field_24)

// The assumption is needed for the registers.
static __forceinline OutlineTls *State()
{
    OutlineTls *state = &tls_0;
    __assume(state != 0);
    return state;
}

// Builds the tree of nested blocks of the function, numbers the block tuples and records
// the nesting depth of every local declared in a block.
// @ 0x101defe0 forced frame align on; recalc k1#1 off; reg k1#1 ebx; reg t522#1 eax
void __fastcall OtlPrepareOutlinePass(tagFUNC *f)
{
    DebugScope *scope = 0;
    for (SymChunk *chunk = State()->symbols->head; chunk; chunk = chunk->next)
        for (tagSYM *s = chunk->items; s < chunk->end; ++s)
            if (s->kind != 0x10 && s->kind == 4)    // both tests are in the original
                s->nestDepth = 1;
    if (f->scopes)
        scope = f->scopes->next;
    tagBLKNEST root;
    memset(&root, 0, sizeof(root));
    root.flag = 0;                      // stored again after the clear, as in the original
    unsigned count = 0;
    State()->field_11578 = -1;
    root.field_18 = 1;
    int depth = 1;
    tagBLKNEST *current = &root;
    for (Tuple *t = f->graph->first->first; t; t = t->next) {
        if (t->kind != 0x16)
            continue;
        if (t->opcode == 0x598) {
            NEST_INDEX(t) = ++count;
            tagBLKNEST *node = (tagBLKNEST *)getmem(8, sizeof(tagBLKNEST));
            node->field_18 = ++depth;
            node->field_c = current;
            node->field_10 = t;
            node->flag = current->flag;
            if (t->prev->kind == 0x14 && (t->prev->opcode == 0x56d || t->prev->opcode == 0x57d))
                node->flag = 1;
            if (!current->child)
                current->child = node;
            else
                current->lastChild->next = node;
            current->lastChild = node;
            for (SymList *l = (SymList *)t->field_28; l; l = l->next)
                if (SSGetBESym(l->symbol))
                    SSGetBESym(l->symbol)->nestDepth = depth;
            if (scope) {
                if (t->field_2c) {
                    ((DebugScope *)t->field_2c)->prev = scope;
                    scope = (DebugScope *)t->field_2c;
                }
                node->first_scope = scope;
            }
            current = node;
        } else if (t->opcode == 0x599) {
            NEST_INDEX(t) = ++count;
            current->last_scope = scope;
            current->field_14 = t;
            depth--;
            current = current->field_c;
        } else if (t->opcode == 0x59a) {
            State()->field_11578 = t->field_28;
        }
    }
    State()->nestRoot = root.child;
    root.child->field_c = 0;
    State()->nestLookup = (tagBLKNEST **)getmem(8, (count + 1) * sizeof(tagBLKNEST *));
    OtlFillBlkNestLookup(State()->nestRoot);
}
