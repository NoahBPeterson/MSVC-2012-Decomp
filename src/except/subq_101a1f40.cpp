// Post-process SEH scopes after lowering (except.obj): walk the tuple list of the function, keep the
// scope stack for the EH instructions and stamp every label with its try level, then publish the try
// list and release the tuple pool.
#include "tuple.h"

struct tagFUNC;
enum tagMEMPOOL;

// The SEH record an EH instruction points at (Tuple::field_3c).
struct tagSEHINFO {
    tagSEHINFO *next;           // 0x00
    int handler;                // 0x04
    int opcode;                 // 0x08
    int level;                  // 0x0c
    int field_10;               // 0x10
    int parent;                 // 0x14
    int field_18;               // 0x18
    tagSYM *label;              // 0x1c
    char field_20[0x1c];        // 0x20
    int filterDefs;             // 0x3c
    char field_40[8];           // 0x40
    unsigned flags;             // 0x48
};

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x37];
    Tuple *label;               // 0x37
    int level;                  // 0x3b
};
#pragma pack(pop)

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;              // 0x1c
    Tuple *last;                // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;        // 0x08
    char field_c[0x10];
    tagSEHINFO *tries;          // 0x1c
};

struct ScopeEntry {
    tagSEHINFO *info;           // 0x00
    ScopeEntry *next;           // 0x04
};

// The thread block (per-thread compiler state).
struct ThreadBlock {
    char field_0[0xdbec];
    ScopeEntry *scopes;         // 0xdbec the open scopes
    ScopeEntry *freeScopes;     // 0xdbf0
    tagSEHINFO *tries;          // 0xdbf4 every try of the function
    char field_dbf8[0x123f4 - 0xdbf8];
    int wvmCodegen;             // 0x123f4
};

// The same block seen from offset 8.
struct Tls8 {
    char field_0[0xdd40];
    int level;                  // 0xdd40, the 0xdd48 of the block
};

extern __declspec(thread) ThreadBlock tls_0;
extern __declspec(thread) Tls8 tls_8;

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void freemem(tagMEMPOOL pool);
tagSEHINFO *current_try();
void except_push(tagSEHINFO *info);
tagSEHINFO *find_ti(tagSEHINFO *tries, int id);
void WvmPostProcessSEH(tagFUNC *func);

// Takes the innermost scope off the stack and puts its entry on the free list. The entry is read twice, each time with an
// assertion: the original has two copies of it (mov ecx, eax).
static __forceinline void PopScope()
{
    ScopeEntry *next;
    {
        ScopeEntry *entry = tls_0.scopes;
        next = entry->next;
        __assume(next != entry);
    }
    {
        ScopeEntry *entry = tls_0.scopes;
        __assume(entry != 0);
        entry->next = tls_0.freeScopes;
    }
    tls_0.freeScopes = tls_0.scopes;
    tls_0.scopes = next;
}

// @ 0x101a1f40 forced 0,1,2,3,4,5,6,7,8,9,10,11,15,29,25,26,27,21,22,30,31,23,28,32,12/20,13,16,18,19,24,17,14; shrinkwrap off; speed off; cse L11#5 off; counts entry=1000 bi@49.0=0:0:0 bi@81.0=0:0:0 fill v@1=2:300,3:500,4:100,6:100 v@2=2:100,3:50,4:100,6:50; reg t390 ebx
void postprocess_SEH(tagFUNC *func)
{
    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        switch (t->kind) {
        case 0x14:              // an EH instruction
            switch (t->opcode) {
            case 0x56d:         // try
                except_push(*(tagSEHINFO **)&t->field_3c);
                break;
            case 0x570:         // the end of a finally or of an except
            case 0x572:
                PopScope();
                break;
            }
            break;
        case 0x16:
            switch (t->opcode) {
            // Nothing is left of these cases but the read of the opcode and a subtraction.
            case 0x5a3: _ReadWriteBarrier(); break;
            case 0x5a4: _ReadWriteBarrier(); break;
            case 0x5a5: _ReadWriteBarrier(); break;
            default: __assume(0);
            }
            break;
        case 0x1a: {            // a label
            tagSEHINFO *info = current_try();
            int level;
            if (info) {
                level = info->level;
            } else {
                Tls8 *state = &tls_8;
                __assume(state != 0);
                level = state->level;
            }
            t->indirectSym->level = level;
            break;
        }
        }
    }
    if (tls_0.wvmCodegen)
        WvmPostProcessSEH(func);
    // A return out of a __finally also branches to the handlers around it.
    for (Tuple *t = Tuple::FindNextOpcode(func->graph->first->marker, 0x54a); t; t = Tuple::FindNextOpcode(t, 0x54a)) {
        tagSEHINFO *info = *(tagSEHINFO **)&Tuple::FindNextInstr(t)->field_3c;
        if (info->flags & 1) {
            for (info = find_ti(tls_0.tries, info->parent); info; info = find_ti(tls_0.tries, info->parent)) {
                Tuple::MakeBranch(0x54d, 0, info->label->label, 0, 0, Tuple::InsertBefore, t);
                if (info->handler == 2)
                    break;
            }
        }
    }
    func->tries = tls_0.tries;
    for (tagSEHINFO *info = tls_0.tries; info; info = info->next)
        info->filterDefs = 0;
    freemem((tagMEMPOOL)8);
}
