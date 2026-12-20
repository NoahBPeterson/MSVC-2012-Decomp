// tuple.obj: an effective-address instruction (EaTuple) from a symbol, an offset and two optional leaves.
struct tagSYM;
enum tagMEMPOOL { MP_HEAP = 0 };
enum { KIND_EA = 5, TUPLE_IS_INSTR = 1, LEAF_KEEP = 0x80 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *__fastcall operator new(unsigned n, tagMEMPOOL pool);
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;                                 // 0x10
    char field_14[8];
    unsigned field_1c_flags;                        // 0x1c: LEAF_KEEP = the leaf is kept
    char field_20[0xc];
    tagSYM *sym;                                    // 0x2c
    Tuple *base;                                    // 0x30
    Tuple *index;                                   // 0x34
    long offset;                                    // 0x38
    char field_3c[4];

    Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *t);
    static Tuple *MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *a, Tuple *b);
};
unsigned long __fastcall MapOpcode(unsigned long op);

class EaTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    EaTuple() : Tuple(KIND_EA) {}
};

// @ 0x100e8640 open 91% frame: original keeps one extra 4-byte stack slot (push ecx / pop ecx) and puts the UseLeaf(b) arm after the epilogue (profile block order); rest matches
Tuple *Tuple::MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *a, Tuple *b)
{
    EaTuple *t = new (MP_HEAP) EaTuple;
    t->opcode = MapOpcode(opcode);
    t->type = type;
    t->sym = sym;
    t->offset = offset;
    if (a) {
        Tuple *leaf = UseLeaf(a);
        leaf->field_1c_flags |= LEAF_KEEP;
        t->base = leaf;
    }
    if (b) {
        Tuple *leaf = UseLeaf(b);
        leaf->field_1c_flags |= LEAF_KEEP;
        t->index = leaf;
    }
    return t;
}
