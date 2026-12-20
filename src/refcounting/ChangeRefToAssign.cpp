// build: ltcg
// refcounting.obj: RefCountingOpt::ChangeRefToAssign, with RefCounting::RemoveRefInstr's stand-in body in the file:
// the original never loads this for the call, so the whole-program link knows RemoveRefInstr does not read it.
// Tuple is declared here (not tuple.h) so that InsertBefore, passed as a callback, is __fastcall.

struct tagFUNC;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}  // non-trivial: the argument goes through esp
};

class Tuple {
public:
    void *vtable;                    // 0x00
    Tuple *next;                     // 0x04
    int opcode;                      // 0x08
    unsigned char kind, flags;       // 0x0c
    char field_e[2];
    TupleType type;                  // 0x10
    int field_14;
    Tuple *prev;                     // 0x18
    char field_1c[8];
    unsigned short line;             // 0x24
    unsigned short field_26;
    int field_28;
    int field_2c;
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34

    static Tuple *__fastcall UnlinkDst(Tuple *t, Tuple *dst);
    static Tuple *__fastcall UnlinkSrc(Tuple *t, Tuple *src);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
};

void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaAddAllUses(Tuple *t);
void __fastcall TupleFree(Tuple *);
void __fastcall RemoveEHFromRefInstr(tagFUNC *, Tuple *);

class RefCounting {
public:
    Tuple *RemoveRefInstr(tagFUNC *, Tuple *);
};
class RefCountingOpt : public RefCounting {
    Tuple *ChangeRefToAssign(tagFUNC *, Tuple *);
};

__declspec(noinline) Tuple *RefCounting::RemoveRefInstr(tagFUNC *func, Tuple *instr)
{
    RemoveEHFromRefInstr(func, instr);
    Tuple *next = instr->next;
    TupleFree(instr);
    return next;
}

// @ 0x1008d680 exact
Tuple *RefCountingOpt::ChangeRefToAssign(tagFUNC *func, Tuple *instr)
{
    SsaRemoveAllUses(instr);
    Tuple *dst = instr->dst;
    Tuple *src = instr->src;
    Tuple::UnlinkDst(instr, dst);
    Tuple::UnlinkSrc(instr, src);
    Tuple *assign = Tuple::MakeUnary(0x510, instr->type, dst, src, Tuple::InsertBefore, instr);
    dst->prev = assign;
    assign->field_2c = instr->field_2c;
    SsaAddAllUses(assign);
    assign->line = instr->line;
    RemoveRefInstr(func, instr);
    return assign;
}
