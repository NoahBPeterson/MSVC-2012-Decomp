// Remaining outline.obj functions, recorded as open pending a byte-exact source.
#include "fleet/tuple_s062.h"
#include <string.h>
#pragma intrinsic(memset)

struct tagFUNC;
struct tagSYM;
struct tagBLKNEST;
struct tagBESYMTAB;
struct tagBV;
struct tagSYMWALKDATA;

char *__fastcall getmem(unsigned pool, unsigned size);

struct tagCORSIG {
    unsigned size;
    unsigned char data[1];
};
struct tagCORSIGBUILDER;
struct tagCILMETASCOPE;

#pragma pack(push, 1)
// The metadata record of a managed symbol.
struct SymMetadata {
    char field_0[0x10];
    unsigned long token;                // +0x10
    signed char kind;                   // +0x14
};
struct tagSYMBOL {
    char field_0[4];
    char *name;                         // +4
    char field_8[0x54 - 8];
    SymMetadata *metadata;              // +0x54
    char field_58[0x9e - 0x58];
    unsigned long token;                // +0x9e
};
#pragma pack(pop)
struct tagMOD { char field_0[0x2f4]; char scope[0x44]; unsigned attributeCtor; };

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
extern __declspec(thread) OutlineTls tls_0;
extern const unsigned short g_1002a6b0[];

tagCORSIGBUILDER *__fastcall IMetaGetNewCorsigBuilder(unsigned long, int);
unsigned long __fastcall WvmGetCorsigFromTupleList(tagCORSIGBUILDER *, Tuple *, unsigned char);
unsigned int __fastcall IMetaGetMethodParentToken(tagCILMETASCOPE *, unsigned int);
tagCORSIG *__fastcall IMetaGetCorsigFromCorsigBuilder(tagCORSIGBUILDER *, int);
unsigned long __fastcall IMetaAddNewMemberDef(tagCILMETASCOPE *, char *, unsigned long, unsigned char, tagCORSIG *, tagCORSIG *, unsigned long, unsigned char, unsigned int);
unsigned long __fastcall IMetaAddCustomAttribute(tagCILMETASCOPE *, unsigned, unsigned *, char *, const unsigned short *, int);

// @ 0x101df620 open other: a 1210-byte switch over Tuple opcode with many symbol-manipulation calls; not reduced to source
int __fastcall OtlScanTuplist(tagFUNC *f, tagFUNC *other, Tuple *list, unsigned long mask, int depth)
{
    (void)f; (void)other; (void)list; (void)mask; (void)depth;
    return 0;
}

// @ 0x101de750 open other: a 1281-byte function with alloca, sprintf and security-cookie frame; not reduced to source
tagSYMBOL *__fastcall OtlMakeOutlineEntry(tagSYMBOL *sym, char *name, int kind, int index)
{
    (void)sym; (void)name; (void)kind; (void)index;
    return 0;
}

// @ 0x101dec60 open other: a 747-byte constructor of tagFUNC with TLS state; not reduced to source
tagFUNC *__fastcall OtlMakeOutlineFunction(tagFUNC *a, tagSYMBOL *sym, tagBLKNEST *nest, Tuple *t, int i1, int i2)
{
    (void)a; (void)sym; (void)nest; (void)t; (void)i1; (void)i2;
    return 0;
}

// @ 0x101e0040 open other: a 554-byte symbol-table rebuild with SymSwapSymtab; not reduced to source
tagBESYMTAB *__fastcall OtlSplitSymbolTable(tagFUNC *a, tagFUNC *b, tagBLKNEST *nest, Tuple *t, int flag, tagBV *bv)
{
    (void)a; (void)b; (void)nest; (void)t; (void)flag; (void)bv;
    return 0;
}

// @ 0x101dfba0 open other: a 1171-byte shared-symbol splitter; not reduced to source
void __fastcall OtlSplitSharedSymbol(tagSYM *sym, tagFUNC *f1, tagFUNC *f2, tagBESYMTAB *tab, Tuple *t1, Tuple *t2, int flag)
{
    (void)sym; (void)f1; (void)f2; (void)tab; (void)t1; (void)t2; (void)flag;
}

// @ 0x101e0300 open other: a 497-byte symtab-walk callback with many opcode branches; not reduced to source
void __fastcall OtlSplitSymtabCallbackRewrite(tagSYMWALKDATA *d)
{
    (void)d;
}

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

// @ 0x101defe0 open 84% regalloc: with frame align on and reg t514 eax (the thread block base) bag 12 is left: the original keeps depth's first value 1 in ebx and stores bl/ebx where this build stores the constant
// Builds the tree of nested blocks of the function, numbers the block tuples and records
// the nesting depth of every local declared in a block.
void __fastcall OtlPrepareOutlinePass(tagFUNC *f)
{
    DebugScope *scope = 0;
    int depth = 1;
    for (SymChunk *chunk = tls_0.symbols->head; chunk; chunk = chunk->next)
        for (tagSYM *s = chunk->items; s < chunk->end; ++s)
            if (s->kind != 0x10 && s->kind == 4)    // both tests are in the original
                s->nestDepth = depth;
    if (f->scopes)
        scope = f->scopes->next;
    tagBLKNEST root;
    memset(&root, 0, sizeof(root));
    root.flag = 0;                      // stored again after the clear, as in the original
    tls_0.field_11578 = -1;
    unsigned count = 0;
    root.field_18 = depth;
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
            depth--;
            current->last_scope = scope;
            current->field_14 = t;
            current = current->field_c;
        } else if (t->opcode == 0x59a) {
            tls_0.field_11578 = t->field_28;
        }
    }
    tls_0.nestRoot = root.child;
    root.child->field_c = 0;
    tls_0.nestLookup = (tagBLKNEST **)getmem(8, (count + 1) * sizeof(tagBLKNEST *));
    OtlFillBlkNestLookup(tls_0.nestRoot);
}

// @ 0x101dfae0 open 96% regalloc: the original saves ebx/esi before the first test (shrinkwrap off gives that) and stores the two zeros with and [mem], 0 where this build keeps 0 in edi
void __fastcall OtlSplitDebugInfo(tagFUNC *a, tagFUNC *b, tagBLKNEST *nest)
{
    if (a->scopes == 0)
        return;
    DebugScope *root = (DebugScope *)getmem(0, sizeof(DebugScope));
    DebugScope *head = (DebugScope *)getmem(0, sizeof(DebugScope));
    root->level = 0;
    root->next = head;
    head->level = 1;
    head->prev = root;
    b->scopes = root;

    DebugScope *first = nest->first_scope;
    DebugScope *last = nest->last_scope;
    if (nest->field_10->field_2c == 0) {
        if (first == last)
            return;
        first = first->next;
    }
    tagBLKNEST *p = nest->field_c;
    while (p->last_scope == last) {
        p->last_scope = first->prev;
        if (p->first_scope == last)
            p->first_scope = first->prev;
        if (p->next)
            p = p->next;
        else {
            p = p->field_c;
            if (p == 0)
                break;
        }
    }

    first->prev->next = last->next;
    if (last->next)
        last->next->prev = first->prev;
    first->prev = 0;
    last->next = 0;
    head->next = first;
    unsigned short delta = first->level - 2;
    do {
        first->level -= delta;
        first = first->next;
    } while (first);
}

// @ 0x101de350 open 86% frame: with conv dead=0,1 (IMetaGetNewCorsigBuilder), dead=2 (WvmGetCorsigFromTupleList), dead=5 (IMetaAddCustomAttribute) and dead=3,6,7 (IMetaAddNewMemberDef) the original still reserves the dead slots with sub esp, 0xc / pop ecx and keeps the thread block in a stack slot
void __fastcall OtlCreateMetadataForOutlinee(tagFUNC *a, tagFUNC *b)
{
    tagCORSIGBUILDER *builder = IMetaGetNewCorsigBuilder(0, 0);
    Tuple *entry = Tuple::FindNext(b->graph->first->first, 0x17);
    unsigned long count = WvmGetCorsigFromTupleList(builder, (Tuple *)entry->field_2c, 0);
    tagCORSIG *retSig = (tagCORSIG *)getmem(8, 5);
    retSig->data[0] = 1;                // void
    retSig->size = 1;
    tagSYMBOL *from = a->symbol;
    tagSYMBOL *to = b->symbol;
    unsigned parent = IMetaGetMethodParentToken((tagCILMETASCOPE *)tls_0.mod->scope, from->token);
    to->token = IMetaAddNewMemberDef((tagCILMETASCOPE *)tls_0.mod->scope, to->name, count, 0, retSig,
                                     IMetaGetCorsigFromCorsigBuilder(builder, 8), 0, 0, parent);
    to->metadata->token = to->token;
    SymMetadata *md = from->metadata;
    if (md && md->kind >= 0 && md->kind <= 5) {
        to->metadata->kind = 3;
        IMetaAddCustomAttribute((tagCILMETASCOPE *)tls_0.mod->scope, to->metadata->token,
                                &tls_0.mod->attributeCtor, 0, g_1002a6b0, 0);
    } else
        to->metadata->kind = 6;
}
