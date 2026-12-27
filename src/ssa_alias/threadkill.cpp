// Hang a renamed definition on the definitions its operands come from, so that killing one of them kills it too.
struct tagSYM {
    int field_0[2];                                     // 0x00
    unsigned char kind;                                 // 0x08, 1: a register
    unsigned char field_9;                              // 0x09
    unsigned char field_a;                              // 0x0a
    unsigned char field_b;                              // 0x0b
    tagSYM *owner;                                      // 0x0c
    int field_10;                                       // 0x10
    int field_14[3];                                    // 0x14
    unsigned number;                                    // 0x20
    int field_24[8];                                    // 0x24
    unsigned char field_44;                             // 0x44
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e[6];                           // 0x0e
    unsigned ssaState : 2;                              // 0x14
    unsigned defNo : 30;                                // 0x14, the number of the definition, 0: none
    Tuple *ud_link;                                     // 0x18
    int field_1c[2];                                    // 0x1c
    tagSYM *sym;                                        // 0x24
    tagSYM *reg;                                        // 0x28
    int field_2c;                                       // 0x2c
    Tuple *src;                                         // 0x30
};

struct tagOPTRENAME;

struct tagKillAct {
    tagOPTRENAME *object;                               // 0x00
    tagKillAct *next;                                   // 0x04
};

struct tagOPTRENAME {
    int state;                                          // 0x00, 3 means killed
    int field_4[4];                                     // 0x04
    tagKillAct *child;                                  // 0x14, what dies with it
};

struct TLSSTATE {
    char field_0[0x1147c];
    tagOPTRENAME **renameOfDef;                         // 0x1147c, by definition number
};
extern __declspec(thread) TLSSTATE tls_8;
extern const unsigned long RegAttrib[];
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

char *getmem(unsigned pool, unsigned size);
Tuple *SsaDeriveLvalDef(Tuple *def);

// The mask is kept in a local for the original's `and`.
static __forceinline int IsKind(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Whether the leaf is a register or a local variable nobody else can change.
static __forceinline bool HasSsaLink(Tuple *leaf)
{
    if (NoCodeGenPass.value)
        return leaf->kind == 1 || (leaf->kind == 2 && (leaf->sym->field_44 & 4));
    if (leaf->kind == 1)
        return true;
    if (leaf->kind != 2)
        return false;
    tagSYM *sym = leaf->sym;
    if (sym->owner->field_10)
        return false;
    if (sym->kind != 3 && sym->kind != 4 && sym->kind != 5 && sym->kind != 6)
        return false;
    return !(sym->field_9 & 2) || !(sym->field_a & 0x80);
}

// @ 0x101e60f0 forced shrinkwrap off; cse L3#4 off; cse L3#5 off; cse L7#17 off; cse L7#20 off; cse L7#23 off; cse L9#7 off; cse L9#8 off; cse L9#9 off; cse L16#17 off; cse L16#20 off; cse L16#23 off
void SsaThreadKillActions(Tuple *t, tagOPTRENAME *renamed, int flag)
{
    for (Tuple *op = t->src; op; op = op->next) {
        if (!IsKind(op, 6) && !IsKind(op, 0x60))
            continue;
        if (op->kind == 1 && op->reg && op->reg->kind == 1 && (RegAttrib[op->reg->number] & 4))
            continue;
        if (flag == 2 && HasSsaLink(op) && op->ssaState == 1)
            continue;
        if (op->kind != 6 && !IsKind(op, 6))
            continue;
        if (op->ssaState == 1)
            continue;
        tagOPTRENAME *from;
        Tuple *def = op->ud_link;
        if (def) {
            if (HasSsaLink(op) && def->ssaState == 1)
                continue;
            if (def->ssaState == 2)
                def = SsaDeriveLvalDef(def);
            TLSSTATE *state = &tls_8;
            __assume(state != 0);
            from = state->renameOfDef[def->defNo];
        } else {
            TLSSTATE *state = &tls_8;
            __assume(state != 0);
            from = state->renameOfDef[op->defNo];
        }
        tagKillAct *act = (tagKillAct *)getmem(0x18, sizeof(tagKillAct));
        act->object = renamed;
        if (from->child) {
            tagKillAct *rest = from->child;
            from->child = act;
            act->next = rest;
        } else {
            from->child = act;
            act->next = 0;
        }
    }
}
