// Check whether a function has no externally visible stores or calls, marking BottomUpInformation::ipIsDeadStoreable.
// build: ltcg
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagBV;
struct tagFUNC;
struct tagSYMBOL;

struct DeadStoreSym {
    char pad[8];
    unsigned char kind;             // 0x08
};

struct DeadStoreTuple {
    char pad_0[4];
    DeadStoreTuple *next;           // 0x04
    unsigned int opcode;            // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char pad_e[0xe];
    unsigned int flags_1c;          // 0x1c
    char pad_20[4];
    union {
        unsigned char byte_24;      // 0x24
        unsigned int pas;           // 0x24
        DeadStoreSym *sym;          // 0x24
    };
    unsigned int pas_28;            // 0x28
    char pad_2c[8];
    DeadStoreTuple *dst;            // 0x34
};

struct DeadStoreBlock {
    char pad[0x1c];
    DeadStoreTuple *first;          // 0x1c
};

struct DeadStoreFlow {
    DeadStoreBlock *head;           // 0x00
};

struct DeadStoreBottomUp {
    char pad[0x50];
    char info[0x40];                // 0x50
};

struct DeadStoreFuncSym {
    char pad[0x58];
    DeadStoreBottomUp *bu;          // 0x58
};

struct tagFUNC {
    DeadStoreFuncSym *sym;          // 0x00
    int field_4;
    DeadStoreFlow *flow;            // 0x08
};

class BottomUpInformation {
    unsigned char pad[0x3a];
    unsigned char byte_3a;
    bool CanWriteRealValue();
public:
    void set_ipIsDeadStoreable(bool value);
};

__declspec(noinline) void BottomUpInformation::set_ipIsDeadStoreable(bool value)
{
    if (CanWriteRealValue())
        byte_3a |= 4;
}

class Tuple {
public:
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
    static unsigned char __fastcall QuerySideEffectForDeadStore(Tuple *t);
};

int __fastcall ItfIsAggregatePasIndex(unsigned int pas);
void __fastcall ItfCheckConservAggregatePasIndex(unsigned int pas, int *outA, int *outB);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

struct DeadStoreTls {
    char pad_0[0xec2c];
    unsigned int ec2c;              // 0xec2c
    char pad_1[0xec68 - 0xec30];
    unsigned int ec68;              // 0xec68
    char pad_2[0xec84 - 0xec6c];
    tagBV *ec84;                    // 0xec84
};
__declspec(thread) DeadStoreTls tls_0;

// @ 0x101cc830 exact
void __fastcall ItfCheckForDeadStorable(tagFUNC *func, tagBV *bv)
{
    DeadStoreTuple *t = func->flow->head->first;
    int ok = 1;
    DeadStoreFuncSym *fnSym = func->sym;

    if (t) {
        do {
            if (t->flags & 1) {
                if (t->opcode == 0x58d) {
                    do {
                        t = t->next;
                    } while (t->opcode != 0x58d);
                } else {
                    // Keep both byte loads separate from their tests.
                    unsigned char kind = t->kind;
                    _ReadWriteBarrier();
                    if (kind == 0xe) {
                        tagSYMBOL *fe = Tuple::GetCallFeSym((Tuple *)t);
                        if (!fe)
                            return;
                        if (fe != (tagSYMBOL *)fnSym) {
                            if (Tuple::QuerySideEffectForDeadStore((Tuple *)t)) {
                                ok = 0;
                                break;
                            }
                        }
                    } else {
                        unsigned char isRet = t->byte_24;
                        _ReadWriteBarrier();
                        if (!isRet) {
                            for (DeadStoreTuple *d = t->dst; d; d = d->next) {
                                unsigned int pas;
                                unsigned char dk = d->kind;
                                if (dk == 6) {
                                    if (d->flags_1c & 0x100)
                                        return;
                                    pas = d->pas_28;
                                } else if (dk == 0xb) {
                                    pas = d->pas;
                                } else if (dk == 2) {
                                    if (d->flags_1c & 0x100)
                                        return;
                                    unsigned char sk = d->sym->kind;
                                    if (sk == 7 || sk == 8) {
                                        ok = 0;
                                        break;
                                    }
                                    continue;
                                } else {
                                    continue;
                                }

                                if (pas < tls_0.ec68)
                                    return;
                                if (pas >= tls_0.ec2c) {
                                    if (ItfIsAggregatePasIndex(pas)) {
                                        int a, b;
                                        ItfCheckConservAggregatePasIndex(pas, &a, &b);
                                        if (a || b)
                                            return;
                                    } else {
                                        if (!SbvTestBit(bv, pas))
                                            return;
                                        if (SbvTestBit(tls_0.ec84, pas))
                                            return;
                                    }
                                }
                            }
                        }
                        if (!ok)
                            return;
                    }
                }
            }
            t = t->next;
        } while (t);
        _ReadWriteBarrier();
        if (!ok)
            return;
    }
    ((BottomUpInformation *)fnSym->bu->info)->set_ipIsDeadStoreable(true);
}
