// Stack-adjust instruction lowering in lowerw.obj.
class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct CContext { char pad[0x12430]; Tuple *value; };
extern __declspec(thread) CContext tlsContext;
extern TupleType g_103f99c4;

class Tuple {
public:
    static Tuple *__fastcall MakeInstr(unsigned long op, TupleType type,
                                       void (__fastcall *cb)(Tuple *, Tuple *), Tuple *tail);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
};

// @ 0x10183070 forced frame align pad
void __fastcall WvmMakeStackAdjust(int x)
{
    CContext *state = &tlsContext;
    Tuple *tail = state->value;
    Tuple::MakeInstr(0x6c1, *(TupleType *)&g_103f99c4.bits, Tuple::InsertBefore, tail);
    (void)x;
}
