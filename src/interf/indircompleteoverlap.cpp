// Checks whether one indirect memory access completely overlaps another.
struct tagSYM;

struct tagSYMBASE {
    char pad_00[0x08];
    unsigned char byte_08; // 0x08
};

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    char pad_00[0x04];
    Tuple *next;           // 0x04
    int opcode;            // 0x08
    unsigned char kind;    // 0x0c
    char pad_0d[0x03];
    TupleType type;        // 0x10
    char pad_14[0x10];
    tagSYM *sym;           // 0x24
    union {
        long imm;          // 0x28
        tagSYMBASE *reg;   // 0x28
    };
    char pad_2c[0x04];
    Tuple *src;            // 0x30
    Tuple *dst;            // 0x34
    long offset;           // 0x38
};

struct tagSYM {
    char pad_00[0x09];
    unsigned char flags_9; // 0x09
    char pad_0a[0x0e];
    Tuple *value;          // 0x18
};

static __forceinline bool WalkAddSub(Tuple *def, tagSYM **outSym, long *outOff)
{
    int op = def->opcode;
    if (op != 0x52c && op != 0x52d)
        return false;
    Tuple *first = def->src;
    for (Tuple *p = first; p; p = p->next) {
        unsigned char k = p->kind;
        if (k == 2 || k == 1) {
            if (*outSym)
                return false;
            *outSym = p->sym;
        } else if (k == 7) {
            if (op == 0x52c) {
                *outOff += p->imm;
            } else {
                if (p == first)
                    return false;
                *outOff -= p->imm;
            }
        } else {
            return false;
        }
    }
    return true;
}

// @ 0x101cc630 open 93% regalloc: whole body (406B vs 411B); identical sub esp, 0x10 frame and logic except esi=0 hoisted above t1->dst check and ebx/edi swap across WalkAddSub
int __fastcall IndirCompleteOverlap(Tuple *t1, Tuple *t2)
{
    if (t1->dst || t2->dst)
        return 0;

    Tuple *b1 = t1->src;
    long off1 = t1->offset;
    long off2 = t2->offset;
    tagSYM *s1;
    tagSYM *s2 = 0;
    unsigned char k1 = b1->kind;
    if (((1 << k1) & 6) && b1->sym->value
        && !(k1 == 1 && b1->reg && b1->reg->byte_08 == 1)) {
        s1 = 0;
        if (!WalkAddSub(b1->sym->value, &s1, &off1))
            return 0;
    } else {
        s1 = b1->sym;
    }

    if (!(s1->flags_9 & 8))
        return 0;

    Tuple *b2 = t2->src;
    unsigned char k2 = b2->kind;
    if (((1 << k2) & 6) && b2->sym->value) {
        if (!WalkAddSub(b2->sym->value, &s2, &off2))
            return 0;
    } else {
        s2 = b2->sym;
    }

    if (!(s2->flags_9 & 8))
        return 0;

    unsigned int sz1 = (unsigned short)t1->type.bits & 0xfff;
    unsigned int sz2 = (unsigned short)t2->type.bits & 0xfff;
    if (off1 > off2 || off1 + (long)sz1 < off2 + (long)sz2)
        return 0;
    return 1;
}
