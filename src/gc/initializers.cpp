// The one-word global initialiser from gc.obj. Neither the function nor its global has a public name, so both carry
// their addresses. That the global is a tuple type is inferred from its value, which other objects give to theirs.
class TupleType {
public:
    unsigned bits;      // the base type from bit 12 up, the size in bytes below
};

extern TupleType g_103f9980;

// @ 0x10295410 exact
void sub_10295410()
{
    g_103f9980.bits = 0x9000;
}
