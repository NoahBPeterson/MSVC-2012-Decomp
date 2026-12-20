// Emits the call fixup for a WVM call tuple.
struct tagTYPEINFO {
    char pad_00[0x14];
    signed char kind;      // 0x14
};

struct tagSYMBOL {
    char pad_00[0x54];
    tagTYPEINFO *type;     // 0x54
};

struct tagOPERAND {
    char pad_00[0x0c];
    unsigned char kind;    // 0x0c
    char pad_0d[0x17];
    tagSYMBOL *sym;        // 0x24
};

struct tagTARGET {
    char pad_00[0x08];
    tagSYMBOL *sym;        // 0x08
};

class Tuple {
public:
    char pad_00[0x08];
    int op;                // 0x08
    char pad_0c[0x24];
    tagOPERAND *operand;   // 0x30
    char pad_34[0x08];
    tagTARGET *target;     // 0x3c
};

struct DATABUF {
    void Fixup(unsigned long off, tagSYMBOL *sym, unsigned short type);
};

// @ 0x100c44b0 open 50% other: original keeps a dead flag (sym->type->kind in 0..5 into esi) and a stack-spilled isSym; the optimizer removes both from plain source
void __fastcall WvmCoGenCallFixup(Tuple *t, long off, DATABUF *buf)
{
    tagOPERAND *o = t->operand;
    bool isSym = o->kind == 4;
    bool isCall = t->op == 0x5f0 || t->op == 0x5f1;
    tagSYMBOL *sym;
    if (isSym && isCall)
        sym = o->sym;
    else
        sym = t->target->sym;
    buf->Fixup(off, sym, 0xd);
}
