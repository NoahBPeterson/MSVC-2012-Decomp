// @ 0x100efc20 forced 0,31,32/1,2,3,4,5,6,7,8,9,10,12,11,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30; reg p edx
// WvmStackPack from mdmiscw.obj: when a function has too many locals for the register
// candidate limit (50), overlay locals whose live ranges never meet and hand the groups back.
// Shape and algorithm from the 2005 reference source (MSVC-2005-Decomp c2/mdmiscw.c);
// the offsets are read from this binary's disassembly.
struct tagSYM;
struct tagFUNC;
struct tagWVMOVERLAY;
struct tagTUPLE;
struct tagBLOCK;

struct tagSYM {
    unsigned ty;                              // 0x00
    char field_4[5];
    unsigned char flags_9;                    // 0x09 (fl5)
    char field_a[2];
    tagSYM *parent;                           // 0x0c
    char field_10[0x24];
    tagSYM *nextLocal;                        // 0x34
    char field_38[4];
    int candidate;                            // 0x3c (SYM_WB)
    char field_40[4];
    int ord;                                  // 0x44 (SYM_ORD)
};
struct tagTUPLE {
    char field_0[4];
    tagTUPLE *next;                           // 0x04
    unsigned opcode;                          // 0x08
    unsigned char kind;                       // 0x0c
    char field_d[0xb];
    tagTUPLE *prev;                           // 0x18
    char field_1c[8];
    tagSYM *sym;                              // 0x24
    char field_28[4];
    tagTUPLE *parameters;                      // 0x2c
    tagTUPLE *src;                            // 0x30
};
struct tagBLOCK {
    char field_0[0x1c];
    tagTUPLE *first;                          // 0x1c
    tagTUPLE *end;                            // 0x20
};
struct FlowGraph {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagTUPLE *entry;                          // 0x00
    char field_4[4];
    FlowGraph *graph;                         // 0x08
    char field_c[0xd8];
    unsigned flags;                           // 0xe4
};
struct tagWVMOVERLAY {
    tagWVMOVERLAY *next;
};
struct InlineState {
    char field_0[0xdcec];
    int field_dcec;                           // globopt flag
};
extern __declspec(thread) InlineState tls_8;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

tagSYM *__fastcall WvmExtractRegCandidates(tagSYM *, tagSYM **);
tagWVMOVERLAY *__fastcall WvmOverlayLocals(tagFUNC *, tagSYM *);
tagWVMOVERLAY *__fastcall WvmBreakupOneOverlay(tagWVMOVERLAY *);
tagSYM *__fastcall WvmReinsertRegCandidates(tagSYM *, tagWVMOVERLAY *);

tagSYM *__fastcall WvmStackPack(tagFUNC *f, tagSYM *locals, tagWVMOVERLAY **overlays)
{
    *overlays = 0;
    InlineState *state = &tls_8;
    __assume(state != 0);
    if (state->field_dcec == 0)
        return locals;
    if (FWvmSafe.value == 0 && (f->flags & 0x4a00800) == 0) {
        int ngroups = 0;
        int nlocals = 0;
        int nparams;
        tagSYM *s;
        tagTUPLE *t;
        tagTUPLE *p;

        for (s = locals; s != 0; s = s->nextLocal) {
            if ((s->flags_9 & 2) == 0 && ((1u << ((s->ty >> 12) & 0x1f)) & 0x1e) != 0) {
                nlocals++;
                s->candidate = nlocals;
            } else {
                s->candidate = 0;
            }
        }
        p = f->graph->first->first;
        while (p->kind != 0x17)
            p = p->next;
        p = p->parameters;
        nparams = 0;
        for (; p != 0; p = p->next) {
            if ((p->sym->flags_9 & 2) == 0 && ((1u << ((p->sym->ty >> 12) & 0x1f)) & 0x1e) != 0)
                nparams++;
        }
        if ((unsigned)(nlocals + nparams) > 0x32) {
            int ord = 0;
            tagSYM *cands;
            tagSYM *rest;
            tagWVMOVERLAY *groups;
            tagWVMOVERLAY *g;

            for (t = f->graph->last->end; t != 0; t = t->prev) {
                if (t->opcode == 0x5ce)
                    t->src->sym->parent->ord = ord;
                ord++;
            }
            cands = WvmExtractRegCandidates(locals, &rest);
            groups = WvmOverlayLocals(f, rest);
            for (g = groups; g != 0; g = g->next)
                ngroups++;
            while ((unsigned)(ngroups + nparams) < 0x32) {
                groups = WvmBreakupOneOverlay(groups);
                ngroups++;
            }
            tagSYM *result = WvmReinsertRegCandidates(cands, groups);
            *overlays = groups;
            return result;
        }
    }
    return locals;
}
