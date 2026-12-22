// Rewritten-def determination for the SSA alias pass.
// Tuple layout read off c2.dll 17.00.61030; matches ssa_alias/ssa.h but this file is self-contained.
struct tagSYM;

struct TupleType {
    unsigned bits;          // 0x10 in Tuple
};

enum tagMEMPOOL { MEMPOOL_14 = 0x14, MEMPOOL_17 = 0x17, MEMPOOL_18 = 0x18, MEMPOOL_1a = 0x1a };

class Tuple {
public:
    void *vtable;           // 0x00
    Tuple *next;            // 0x04
    unsigned opcode;        // 0x08
    unsigned char kind;     // 0x0c
    unsigned char flags;    // 0x0d
    unsigned char field_e;  // 0x0e
    unsigned char condition;// 0x0f
    TupleType type;         // 0x10
    unsigned field_14;      // 0x14
    Tuple *prev;            // 0x18
    void *block;            // 0x1c
    unsigned field_20;      // 0x20
    unsigned field_22;      // 0x22
    unsigned field_24;      // 0x24
    int field_28;           // 0x28
    unsigned field_2c;      // 0x2c
    Tuple *src;             // 0x30
    Tuple *dst;             // 0x34
    unsigned field_38, field_3c, field_40, field_44;

    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall MakeTmpVar(TupleType type);
    void __thiscall set_ssa_DefNo(unsigned value);
};

extern __declspec(thread) tagSYM **tls_11488;

// @ 0x10158800 open 76%
int __fastcall SsaDetermineRewrittenDef(Tuple *a1, Tuple *a2, Tuple **a3, Tuple **a4)
{
    TupleType typeBits;
    int index;

    if (a2->kind == 7) {
        typeBits.bits = a1->type.bits;
        index = a2->field_28;
    } else {
        typeBits.bits = a2->type.bits;
        index = (int)tls_11488[a2->field_14 >> 2];
    }

    Tuple *t = a3[index];

    if (t != 0) {
        if (a1->opcode == 0x529) {
            Tuple *d = a1->dst;
            if (d->next != 0 && d != 0) {
                *a4 = d;
                return 1;
            }
        } else if (((unsigned)a2->field_14 & 3) == 2) {
            if (a1->opcode == 0x510) {
                Tuple *s = a1->src;
                if ((s->opcode == 0x4fc || s->opcode == 0x500) && s->field_24 == t->field_24) {
                    Tuple *r = s->prev;
                    if (r != 0) {
                        *a4 = r;
                        return 1;
                    }
                }
            }
        } else if (a1->opcode == 0x510 || a1->opcode == 0x512) {
            // field_14 & 3 != 2 here: when the dst is not a 0x4fc tuple the original spins
            // between this block and the cold piece; the data is constant so it never exits.
            for (;;) {
                Tuple *d = a1->dst;
                if (d->opcode != 0x4fc)
                    continue;
                if (d->field_24 == t->field_24) {
                    *a4 = d;
                    return 1;
                }
                break;
            }
        }
    }

    // No rewritten def found: hand out a copy or a fresh temp and report failure.
    Tuple *result;
    if (t != 0) {
        result = Tuple::Copy(t, (tagMEMPOOL)0);
        result->type.bits = typeBits.bits;
    } else {
        result = Tuple::MakeTmpVar(typeBits);
        a3[index] = result;
    }
    result->set_ssa_DefNo(0);
    result->field_14 &= ~3u;
    result->prev = 0;
    *a4 = result;
    return 0;
}
