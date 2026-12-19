// build: /Zc:wchar_t-
// Returns the PAS index of the n-th source operand of kind 0x0b on a tuple.
class Tuple {
public:
    int pad_00;
    Tuple *next;        // 0x04
    int pad_08;
    unsigned char kind; // 0x0c
    char pad_0d[0x17];
    unsigned int index; // 0x24
    char pad_28[0x08];
    Tuple *srcs;        // 0x30
};

__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);

// @ 0x1014ecb0 forced 0,1,3,4,5,2,6,8/7; reg _s$1 ecx; reg _count$1 esi
unsigned int __fastcall MscGetSrcNPasIndex(Tuple *t, int target)
{
    int count = 0;
    for (Tuple *s = t->srcs; s; s = s->next) {
        if (s->kind == 0x0b) {
            if (++count == target)
                return s->index;
        }
    }
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0x1c8b);
}
