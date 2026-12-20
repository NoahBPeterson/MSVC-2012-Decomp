// Lowering of a question tuple: pick the cheapest of three forms, then emit it.
// Local minimal Tuple: only the members this function reads (the real class is in fleet/lower_main.h, which has no Remove).
class Tuple {
public:
    char pad_0[0x24];
    struct QuestionSym *sym;                        // 0x24
    char pad_28[8];
    Tuple *src;                                     // 0x30
    static void __fastcall Remove(Tuple *t, int how);
};

struct QuestionSym { char pad[0x18]; Tuple *field_18; };

typedef Tuple * (__fastcall *QuestionFormFn)(Tuple *t, unsigned *cost, int emit);
extern QuestionFormFn g_100060c4[3];
void __fastcall LoMakeCmpAdjacent(Tuple *a, Tuple *b);

// @ 0x10046840 open 90% frame: the original has a 4-byte alignment slot (sub esp, 0xc; whole-program link decides it) and puts the cost-improved block out of line (profile)
Tuple * __fastcall QuestionLower(Tuple *t)
{
    LoMakeCmpAdjacent(t, t->src->sym->field_18);

    int best = -1;
    unsigned limit = 500;
    for (unsigned i = 0; i < 3; i++) {
        unsigned cost;
        g_100060c4[i](t, &cost, 0);
        if (cost < limit) {
            best = i;
            limit = cost;
        }
    }
    Tuple *result = g_100060c4[best](t, &limit, 1);
    int unused_how;                                 // the original passes nothing in edx
    Tuple::Remove(t, unused_how);
    return result;
}
