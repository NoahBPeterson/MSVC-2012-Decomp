// Remaining outline.obj functions, recorded as open pending a byte-exact source.
#include "fleet/tuple_s062.h"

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
struct OutlineTls { char field_0[0x850]; tagMOD *mod; };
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

// @ 0x101defe0 open frame: the original realigns the stack with 'and esp,0xfffffff8'; not reproduced
void __fastcall OtlPrepareOutlinePass(tagFUNC *f)
{
    (void)f;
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
    char pad_8[4];
    tagBLKNEST *field_c;
    Tuple *field_10;
    Tuple *field_14;
    int field_18;
    DebugScope *first_scope;
    DebugScope *last_scope;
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
