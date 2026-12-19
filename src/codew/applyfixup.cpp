// Applies a COFF relocation fixup for a WVM operand tuple.
struct tagSYMBOL {
    char pad_00[0x20];
    unsigned int flags;    // 0x20
};

struct tagSYM {
    char pad_00[0x04];
    tagSYMBOL *symbol;     // 0x04
};

struct tagREF {
    char pad_00[0x0c];
    tagSYM *sym;           // 0x0c
};

class Tuple {
public:
    char pad_00[0x0c];
    unsigned char kind;    // 0x0c
    char pad_0d[0x17];
    tagREF *ref;           // 0x24
    char pad_28[0x04];
    int field_2c;          // 0x2c
};

struct DATABUF {
    void Fixup(unsigned long off, tagSYMBOL *sym, unsigned short type);
};

// @ 0x100c4560 open 63% frame: whole body; original checks kind via bitmask (1<<kind)&0x60, reserves a push ecx slot with leave, and moves the kind 5/6 path to cold
void __fastcall WvmCoApplyFixup(Tuple *t, long off, DATABUF *buf)
{
    tagSYMBOL *sym = 0;
    switch (t->kind) {
    case 5:
    case 6:
        if (!t->field_2c)
            return;
        sym = 0;
        break;
    case 4:
        sym = (tagSYMBOL *)t->ref;
        break;
    default:
        sym = t->ref->sym->symbol;
        break;
    }
    if (!sym)
        return;
    unsigned short type = (sym->flags & 0x200000) ? 13 : 3;
    buf->Fixup((unsigned long)off, sym, type);
}
