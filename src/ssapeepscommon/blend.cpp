struct FunctionInfo {
    char field_0[0x363];
    unsigned char field_363;
};
extern __declspec(thread) FunctionInfo *tls_850;

class TupleType {
public:
    unsigned bits;
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    unsigned field_14;              // 0x14
    Tuple *prev;                    // 0x18
    void *block;                    // 0x1c
    unsigned field_20;              // 0x20
    unsigned char field_24;         // 0x24
    unsigned char secondary_opcode; // 0x25
    unsigned char field_26;         // 0x26
    unsigned char field_27;         // 0x27
    __int64 immediate;              // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

extern const TupleType g_103e8184, g_103e8188, g_103e818c;
extern const __int64 Opcode_dope[];
unsigned long __fastcall MapOpcode(unsigned long);

static __forceinline bool isWide(const TupleType &ty)
{
    return TupleType::EquivType(ty, g_103e8184) ||
           TupleType::EquivType(ty, g_103e8188) ||
           TupleType::EquivType(ty, g_103e818c);
}

// @ 0x101b2430 open 88% layout: the original puts the whole selector switch in a cold block
int __fastcall PpSsaShuffleToBlend(Tuple *t, Tuple **out)
{
    if (!tls_850->field_363)
        return 0;

    Tuple *src = t->src;
    if (!src || !src->next)
        return 0;
    Tuple *candidate = src->next->next;
    if (!candidate || candidate->kind != 7)
        return 0;

    __int64 mask = candidate->immediate;
    unsigned op = t->opcode;
    unsigned blend;
    switch (op) {
    case 0x28c:
    case 0x3d5:
        if (isWide(t->type)) {
            mask &= 0xf;
            if (mask != 0xa)
                return 0;
        } else {
            mask &= 3;
            if (mask != 2)
                return 0;
        }
        blend = (Opcode_dope[op] & 0x4000000) ? 0x2e6 : 0x241;
        break;
    case 0x28d:
    case 0x3d6:
        if ((mask & 0xff) != 0xe4)
            return 0;
        mask = isWide(t->type) ? 0xcc : 0xc;
        blend = (Opcode_dope[op] & 0x4000000) ? 0x2e7 : 0x242;
        break;
    case 0x370:
        mask &= 0xbb;
        if (mask == 0x30)
            mask = 0xc;
        else if (mask == 0x12)
            mask = 3;
        else
            return 0;
        blend = 0x2e6;
        break;
    default:
        return 0;
    }
    candidate->immediate = mask;
    t->opcode = MapOpcode(blend);
    *out = t->next;
    return 1;
}
