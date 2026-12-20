// x << const (const smaller than the type's bit size) becomes x * (1 << const).
class TupleType {
public:
    unsigned bits;                                 // 0: low 12 bits = size in bytes
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                                  // 0
    Tuple *next;                                   // 4
    int opcode;                                    // 8
    unsigned char kind;                            // 0xc
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                // 0x10
    char pad_14[0x14];
    __int64 ival;                                  // 0x28
    Tuple *src;                                    // 0x30

    static __int64 __fastcall FixIval(__int64 value, TupleType type);
};

unsigned long __fastcall MapOpcode(unsigned long op);
extern "C" __int64 __fastcall allshl(__int64 a, unsigned shift);

enum { OPCODE_SHL = 0x530, OPCODE_MUL = 0x52e, KIND_CONST = 7 };

// @ 0x101ac070 open 85% regalloc: original keeps the shift amount high word in ebx and spills it to [ebp-4] across allshl (dead store), and puts the factor=0 path and return-0 in cold blocks after ret; ours has neither. Body shape is otherwise identical.
int __fastcall OptShlToMul(Tuple *t)
{
    Tuple *amount = t->src->next;
    if (t->opcode == OPCODE_SHL && amount->kind == KIND_CONST) {
        // a shift by the type's bit size or more leaves nothing: the factor is 0
        __int64 shift = amount->ival;
        __int64 factor = shift < (__int64)(((unsigned short)t->type.bits & 0xfff) * 8) ? (__int64)1 << shift : 0;
        amount->ival = Tuple::FixIval(factor, t->type);
        amount->type = t->type;
        t->opcode = MapOpcode(OPCODE_MUL);
        return 1;
    }
    return 0;
}
