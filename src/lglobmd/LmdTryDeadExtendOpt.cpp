// Local global optimization: rewrite a dead-extend into a move when the high bits are dead.
enum TyBaseType;
enum TyFEAlign;

// Init is private in the shared header, so this file declares its own view of the two classes.
class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type, bits 0..11: the size
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    TupleType() {}
    TupleType(TyBaseType b, unsigned short s) { Init(b, s, (TyFEAlign)s); }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    TupleType(const TupleType &o) : bits(o.bits) {}
    void Initialize(TyBaseType b, unsigned short s, TyFEAlign a) { Init(b, s, a); }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    char pad_14[0x1c];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};

unsigned long __fastcall MapOpcode(unsigned long);
unsigned __fastcall LgoGetDstHighDead(Tuple *);
int __fastcall LmdDeadExtendToMoveWorthIt(Tuple *);
Tuple *__fastcall SzoRetypeLeaf(Tuple *, TupleType, int);

// @ 0x10199430 open 97% regalloc: original keeps size in ecx and base in eax for the Init call; ours puts base in ecx, size in edx. Early return is also laid out inline by the profile (je to shared epilogue)
void __fastcall LmdTryDeadExtendOpt(Tuple *t, unsigned shift)
{
    if (LgoGetDstHighDead(t->dst) >= 0x40 - shift) {
        if (LmdDeadExtendToMoveWorthIt(t)) {
            t->opcode = MapOpcode(0x13b);
            unsigned short size = t->src->type.Size();
            TyBaseType base = (TyBaseType)t->type.BaseType();
            t->type = TupleType(base, size);
            SzoRetypeLeaf(t->dst, t->type, 0);
        }
    }
}
