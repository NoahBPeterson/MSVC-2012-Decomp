// Order two memory-reference tuples by their base, type bits, flags and symbol.
struct tagSYM;
extern int __fastcall SymCmpSym(tagSYM *a, tagSYM *b);
extern __declspec(thread) volatile int tls_dd3c;
extern __declspec(thread) volatile int tls_dd40;

class Tuple {
public:
    char pad_0[0x1c];
    unsigned field_1c;
    char pad_20[8];
    unsigned field_28;
    tagSYM *field_2c;
    char pad_30[8];
    int field_38;
    unsigned char field_3c;
    static int CmpMemRefFields(Tuple *a, Tuple *b);
};

// @ 0x1017c0b0 open 91% regalloc: tls pointer lands in edi and the byte compare uses al/cl; original keeps it in eax with cl/bl, byte compare out of line
int Tuple::CmpMemRefFields(Tuple *a, Tuple *b)
{
    if (a->field_38 != b->field_38)
        return a->field_38 >= b->field_38 ? 1 : -1;
    if (((a->field_1c >> 10) & 7) != ((b->field_1c >> 10) & 7))
        return ((a->field_1c >> 10) & 7) < ((b->field_1c >> 10) & 7) ? -1 : 1;
    if ((a->field_1c & 0xf) != (b->field_1c & 0xf))
        return (a->field_1c & 0xf) < (b->field_1c & 0xf) ? -1 : 1;
    if (tls_dd40) {
        unsigned char x = a->field_3c, y = b->field_3c;
        if (x != y)
            return x < y ? -1 : 1;
    }
    if (tls_dd3c && a->field_28 != b->field_28)
        return a->field_28 < b->field_28 ? -1 : 1;
    return SymCmpSym(a->field_2c, b->field_2c);
}
