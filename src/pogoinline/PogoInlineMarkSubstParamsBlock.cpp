// PGO inlining analysis: which parameters a block reads and writes.
// Local layouts, reconstructed from field offsets.
struct tagBV;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    static bool EquivType(const TupleType &a, const TupleType &b);
};

struct SymKind {
    char pad0[8];
    unsigned char kind;                             // +8, 5 = parameter
};

// Instructions and their operands are both Tuples.
class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // +4
    int opcode;                                     // +8
    unsigned char kind, flags;                      // +0xc, +0xd
    char pad_e[2];
    TupleType type;                                 // +0x10
    char pad14[8];
    unsigned operand_flags;                         // +0x1c, 0x100 = written through
    char pad20[4];
    SymKind *sym;                                   // +0x24
    char pad28[8];
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34
};


struct TupleBounds {
    char pad0[4];
    Tuple *first;                                   // +4
};

struct tagBLOCK {
    char pad0[0x1c];
    TupleBounds *head;                              // +0x1c
    Tuple *end;                                     // +0x20
};

extern __declspec(thread) TupleType tls_dc98[3];

void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
int PogoInlineGetParamNumber(Tuple *a, Tuple *b, tagSYM *c);
int PogoInlineGetSymParamNumber(Tuple *a, tagSYM *b, tagSYM *c);

// @ 0x10210d60 open 96% layout: the original enters the loop by jumping to its bottom test; ours repeats the test before the loop (+9 bytes, push order differs)
void __fastcall PogoInlineMarkSubstParamsBlock(tagBLOCK *block, tagSYM *sym, Tuple *tuple, tagBV *bv1, tagBV *bv2, int mark)
{
    for (Tuple *t = block->head->first; t != block->end; t = t->next) {
        if (t->flags & 1) {
            for (Tuple *op = t->src; op; op = op->next) {
                int n;
                if (op->kind == 2 || op->kind == 3) {
                    if (op->sym->kind == 5) {
                        n = PogoInlineGetSymParamNumber(tuple, (tagSYM *)op->sym, sym);
                        if (mark)
                            SbvSetBit(bv1, n);
                        if (op->kind == 3 || (op->operand_flags & 0x100) || !TupleType::EquivType(op->type, tls_dc98[2]))
                            SbvSetBit(bv2, n);
                    }
                } else if (op->kind == 6) {
                    if (op->src->sym->kind == 5) {
                        n = PogoInlineGetParamNumber(tuple, op->src, sym);
                        if (mark)
                            SbvSetBit(bv1, n);
                        if (op->operand_flags & 0x100)
                            SbvSetBit(bv2, n);
                    }
                }
            }
            if (t->opcode != 0x53d) {
                for (Tuple *op = t->dst; op; op = op->next) {
                    if (op->kind == 2 && op->sym->kind == 5)
                        SbvSetBit(bv2, PogoInlineGetParamNumber(tuple, op, sym));
                }
            }
        }
    }
}
