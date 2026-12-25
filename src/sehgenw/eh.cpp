// Move generated EH code out of the way.
class Tuple {
public:
    char pad[0x4];
    void *field_4;
    char pad2[0x10];
    Tuple *field_18;
    static void __fastcall MoveRangeBefore(Tuple *, Tuple *, Tuple *);
};

// @ 0x101f97e0 exact
void __fastcall WvmEhMoveCodeOut(Tuple *a, Tuple *b, Tuple *c)
{
    Tuple *first = (Tuple *)c->field_4;
    __assume(first != 0);                           // invented: gives `c` the original's register
    Tuple::MoveRangeBefore(first, a, b->field_18);
}
