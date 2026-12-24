// fpmodel.obj: the floating-point model checks.

struct tagMOD {
    char field_0[0x398];
    unsigned flags_398;     // 0x398
};

struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;         // 0x08
};

struct tagFUNC {
    tagSYMBOL *symbol;      // 0x00
    char field_4[0x1c];
    unsigned flags_20;      // 0x20
    char field_24[0xc0];
    unsigned flags_e4;      // 0xe4
};

class Tuple;

extern __declspec(thread) int tls_1073c;
extern char g_10027b98[];

void __fastcall PogoInlineWarn(tagFUNC *f, Tuple *t, char *msg);

// The flag bits by value; each accessor asserts, and the assertions keep c2 from folding the reads into one test.
static __forceinline unsigned Bit12(tagFUNC *p) { unsigned v = (p->flags_20 >> 12) & 1; __assume(p != 0); return v; }
static __forceinline unsigned Bit16(tagFUNC *p) { unsigned v = (p->flags_20 >> 16) & 1; __assume(p != 0); return v; }
static __forceinline unsigned Bit7(tagFUNC *p) 
{
    unsigned flags = p->flags_20;
    __assume(p != 0);
    unsigned v = (unsigned char)flags >> 7;
    __assume(v <= 1);
    return v;
}
static __forceinline unsigned Differ(unsigned x, unsigned y) { unsigned v = x ^ y; __assume(v != x); return v; }

// @ 0x101a3d80 forced 0,1,4,5,8,9,13/2,3,6,7,10,11,12
unsigned char __fastcall FPMPrecisionsMatch(tagFUNC *a, tagFUNC *b, Tuple *t)
{
    unsigned fa = a->symbol->module->flags_398;
    unsigned fb = b->symbol->module->flags_398;
    if (((fb & 0x100) != (fa & 0x100)) ||
        ((Differ(fb, fa) & 0x80) && ((a->flags_e4 & 0x800000) || (b->flags_e4 & 0x800000))) ||
        (Bit12(a) != Bit12(b)) ||
        ((Bit16(a) != Bit16(b)) && ((a->flags_e4 & 0x800000) || (b->flags_e4 & 0x800000))) ||
        (Bit7(a) != Bit7(b))) {
        if (tls_1073c == 2)
            PogoInlineWarn(a, t, g_10027b98);
        return 0;
    }
    return 1;
}
