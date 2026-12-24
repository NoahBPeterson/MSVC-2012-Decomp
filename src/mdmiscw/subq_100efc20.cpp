// @ 0x100efc20 open 92% layout: the original splits the overlay path into a 284-byte cold block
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
    if (tls_8.field_dcec && FWvmSafe.value == 0 && (f->flags & 0x4a00800) == 0) {
        int nlocals = 0;
        int nparams = 0;
        tagSYM *s;
        tagTUPLE *ent;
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
        for (ent = f->graph->first->first; ent->kind != 0x17; ent = ent->next)
            ;
        for (p = ent->parameters; p != 0; p = p->next) {
            if ((p->sym->flags_9 & 2) == 0 && ((1u << ((p->sym->ty >> 12) & 0x1f)) & 0x1e) != 0)
                nparams++;
        }
        if ((unsigned)(nlocals + nparams) > 0x32) {
            int ord = 0;
            tagSYM *cands;
            tagSYM *rest;
            tagWVMOVERLAY *groups;
            tagWVMOVERLAY *g;
            int ngroups = 0;
            unsigned i;

            for (t = f->graph->last->end; t != 0; t = t->prev) {
                if (t->opcode == 0x5ce)
                    t->src->sym->parent->ord = ord;
                ord++;
            }
            cands = WvmExtractRegCandidates(locals, &rest);
            groups = WvmOverlayLocals(f, rest);
            for (g = groups; g != 0; g = g->next)
                ngroups++;
            for (i = ngroups + nparams; i < 0x32; i++)
                groups = WvmBreakupOneOverlay(groups);
            locals = WvmReinsertRegCandidates(cands, groups);
            *overlays = groups;
        }
    }
    return locals;
}
