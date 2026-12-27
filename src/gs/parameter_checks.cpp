#include "flowblocks.h"
#include "bottomup.h"
#include "context.h"

extern const unsigned __int64 BIT_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)

struct SymInfo {
    char field_0[0x50];
    BottomUpInformation info;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    int field_24;
    unsigned number;
    char field_2c[8];
    unsigned char kind;
    char field_35[6];
    unsigned flags_3b;
    unsigned char storage;
    char field_40[0x18];
    SymInfo *summary;
};
#pragma pack(pop)
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *equiv;
    char field_10[0x10];
    unsigned long number;
    char field_24[0x20];
    tagBV *shadowParams;
    char field_48[0x1c];
};
struct SymbolChunk {
    SymbolChunk *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};
struct tagBESYMTAB {
    char field_0[0x10];
    SymbolChunk *chunks;
};
struct SymEntry {
    SymEntry *next;
    tagSYMBOL *symbol;
    tagSYM *backend;
};
void SbvFree(tagBV *);
tagSBV *SbvGetOrAddNode(tagBV *, unsigned long);
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));
int GSBufferCandidate(tagFUNC *, tagSYMBOL *);

// @ 0x101a9550 forced 0,2,3,4,5,6,8,9,7,1
int GSCallArgIsVulnerable(Tuple *call, unsigned index)
{
    if (index >= 32)
        return 1;
    tagSYMBOL *sym = Tuple::GetCallFeSym(call);
    if (sym && sym->kind == 4 && (sym->flags_3b & 0x8000)) {
        // Holding sym->summary in a local before each member call keeps lea ecx, [ecx + 0x50] instead of add.
        SymInfo *summary = sym->summary;
        if (summary->info.get_ipSecureParamsBv()) {
            SymInfo *summary2 = sym->summary;
            return !(summary2->info.get_ipSecureParamsBv() & (1u << index));
        }
    }
    return 1;
}

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline decltype(tlsContext.shadowParams) &State_f5e8()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return ((decltype (tlsContext.shadowParams)&)state->shadowParams);
}

// @ 0x100519c0 forced 0,3,7,4,5,6,1,2~
void GSMarkPtrSym(Tuple *t)
{
    if (t->kind == KIND_REG && t->reg && t->reg->kind == 1)
        return;
    tagSYM *sym = Tuple::GetSymRef(t);
    if (sym && sym->equiv) {
        unsigned long bit = sym->equiv->number;
        tagSBV *node = SbvGetOrAddNode(State_f5e8(), bit);
        node->bits |= BIT_masks[bit & 63];
    }
}

void GSLookForUnsafeBuffersHelper(void *context, tagSYMBOL *sym);
// @ 0x1019efa0 forced 0,2,3,4,6,7,1,5
int GSIsPtrParamCandidateFunction(tagFUNC *func)
{
    if (func->flags & 0x80000)
        return 0;
    if (tlsContext.managed || (func->symbol->flags & 0x400))
        return 0;
    tlsContext.hasBuffer = 0;
    walk_syms_with_context(1, func, GSLookForUnsafeBuffersHelper);
    return tlsContext.hasBuffer;
}
