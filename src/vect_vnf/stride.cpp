// build: /Zc:wchar_t-
// Vectoriser predicates on strides and statement forms.
class TupleType { public: unsigned short bits : 12; };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *field_1c;
    int field_20;
    int field_24;
    int field_28;
    static int __fastcall CmpIval(Tuple *, __int64);
};

__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

// @ 0x10164690 forced 0,2,3,4,5/1
bool __fastcall VNF_IsStrideNegative(Tuple *t)
{
    if (t->kind != 7)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\vect_vnf.cpp", 0x4d9);
    if (((t->type.bits & 0xfff) * 8) == 0x20)
        return t->field_28 < 0;
    return Tuple::CmpIval(t, 0) < 0;
}
