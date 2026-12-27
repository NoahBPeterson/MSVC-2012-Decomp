// Exception-handling code generation.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

struct tagBLOCK;

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static Tuple *__fastcall MakeTmpUnary(unsigned long, TupleType, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static Tuple *__fastcall MakeLabelRef(Tuple *, int);
};

extern TupleType g_103fa630;

// @ 0x10251040 forced frame align pad
Tuple *__fastcall EhgMdMakeLocalUnwindArg(int arg, Tuple *b, Tuple *c)
{
    *(unsigned short *)((unsigned char *)c->field_2c + 0x47) |= 1;
    *(unsigned short *)((unsigned char *)c->field_2c + 0x47) |= 8;
    return Tuple::MakeTmpUnary(0x50d, *(TupleType *)&g_103fa630.bits, Tuple::MakeLabelRef(c, (int)b), Tuple::InsertBefore, b);
}
