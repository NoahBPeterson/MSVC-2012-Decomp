// build: ltcg /Ob1
// Anti- and output-dependences for the destination operands of an instruction.

struct tagDAGNODE;
struct tagBV;

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char symKind;              // 8
    unsigned char symFlags;             // 9
    char fill_a[0x64 - 0xa];            // register table stride
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                        // 4
    int opcode;                         // 8
    unsigned char kind;                 // 0xc
    char fill_d[0xf];
    unsigned operandFlags;              // 0x1c
    unsigned field_20;
    union {
        tagSYM *sym;                    // 0x24
        tagBV *bv;
    };
    union { tagSYM *reg; int field_28; };  // 0x28
    int field_2c;
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
};

struct tagDAGSYMLIST {
    tagSYM *sym;
    tagDAGNODE *node;
    tagDAGSYMLIST *next;
};
struct tagDAGEDGE;
struct tagDAGNODE {
    char fill_0[0x1c];
    Tuple *atom;
};
struct tagDAGMEMLIST {
    Tuple *tuple;
    tagDAGNODE *node;
    tagDAGMEMLIST *next;
};
struct DagState {
    char fill_0[0xda58];
    tagDAGSYMLIST *references;
    char fill_da5c[0xda68 - 0xda5c];
    tagDAGMEMLIST *memoryRefs;
    char fill_da6c[0xebdc - 0xda6c];
    int overlay;
    char fill_ebe0[0x113f4 - 0xebe0];
    tagSYM *regs;
};
__declspec(thread) DagState tls_0;
int __fastcall ItfSymsPartialInterf(tagSYM *, tagSYM *);
tagDAGEDGE *__fastcall DagMakeOrUpdateDep(tagDAGNODE *, tagDAGNODE *, unsigned);

int __fastcall SchmdPseudoCCDef(Tuple *d, Tuple *tuple, Tuple *extra);
void __fastcall DagChkSymDefs(tagSYM *sym, tagDAGNODE *node, unsigned mode, Tuple *tuple);
void __fastcall DagChkMemrefDefs(Tuple *tuple, tagDAGNODE *node, unsigned mode, Tuple *extra);
void __fastcall DagChkRegsetDefs(tagBV *bv, tagDAGNODE *node, unsigned mode, Tuple *tuple);
int __fastcall StkIsOverlayedWithAddrTakenSyms(tagSYM *sym);
unsigned long __fastcall SbvNext(tagBV *);
int __fastcall ItfPartialInterf(Tuple *, Tuple *);
int __fastcall ItfInterfVolatileFilter(Tuple *, Tuple *, Tuple *, Tuple *, int (__fastcall *)(Tuple *, Tuple *));

enum Dependency { RegAnti = 2, RegOutput = 4, MemAnti = 0x40, MemOutput = 0x80 };

// Model the three reference checks in the same LTCG unit as their caller. As in
// chk.cpp, refs.cpp and regsetrefs.cpp, the unused parameters stay in the signatures.
__declspec(noinline) void __fastcall DagChkSymRefs(tagSYM *sym, tagDAGNODE *node, unsigned mode, Tuple *tuple)
{
    for (tagDAGSYMLIST *e = tls_0.references; e; e = e->next) {
        if (ItfSymsPartialInterf(e->sym, sym))
            DagMakeOrUpdateDep(e->node, node, mode);
    }
}

__declspec(noinline) void __fastcall DagChkMemrefRefs(Tuple *tuple, tagDAGNODE *node, unsigned mode, Tuple *extra)
{
    for (tagDAGMEMLIST *e = tls_0.memoryRefs; e; e = e->next) {
        if (((tuple->operandFlags & 0x2000) && (e->tuple->kind != 6 || e->tuple->field_28 != 3)) ||
            ItfInterfVolatileFilter(e->tuple, e->node->atom, tuple, extra, ItfPartialInterf))
            DagMakeOrUpdateDep(e->node, node, MemAnti);
    }
}

__declspec(noinline) void __fastcall DagChkRegsetRefs(tagBV *bv, tagDAGNODE *node, unsigned mode, Tuple *tuple)
{
    for (unsigned index = SbvNext(bv); index != -1; index = SbvNext(0))
        DagChkSymRefs(&tls_0.regs[index], node, RegAnti, tuple);
}

// @ 0x100e4e10 forced 0,24,1,8,9,10,11,12,13,23,25/2,3,4,5,6,22,7,14,15,16,17,18,20,21,19; reg node ebx; order 13 3 < 2
void __fastcall DagMakeAntiOutputDeps(tagDAGNODE *node, Tuple *tuple, Tuple *extra)
{
    for (Tuple *d = tuple->dst; d; d = d->next) {
        switch (d->kind) {
        case 1:
            if (d->reg && d->reg->symKind != 2) {
                if (!SchmdPseudoCCDef(d, tuple, extra))
                    DagChkSymDefs(d->reg, node, RegOutput, tuple);
                DagChkSymRefs(d->reg, node, RegAnti, tuple);
                break;
            }
            // fall through
        case 2: {
            tagSYM *sym = d->sym;
            if ((sym->symKind == 4 || sym->symKind == 5 || sym->symKind == 3) &&
                !(sym->symFlags & 2)) {
                if (!tls_0.overlay) {
                    DagChkSymDefs(sym, node, MemOutput, tuple);
                    DagChkSymRefs(d->sym, node, MemAnti, tuple);
                    break;
                }
                if (!StkIsOverlayedWithAddrTakenSyms(sym)) {
                    DagChkSymDefs(d->sym, node, MemOutput, tuple);
                    DagChkSymRefs(d->sym, node, MemAnti, tuple);
                    break;
                }
            }
            // fall through
        }
        case 6:
        case 11:
            DagChkMemrefDefs(d, node, MemOutput, tuple);
            DagChkMemrefRefs(d, node, MemAnti, tuple);
            break;
        case 10:
            DagChkRegsetDefs(d->bv, node, RegOutput, tuple);
            DagChkRegsetRefs(d->bv, node, RegAnti, tuple);
            break;
        }
    }
}
