// SSA core peepholes and late size optimisations.
// The tuple layout is read off 17.00.61030; it repeats what ssa.h has, plus the members these functions call.

struct tagSYM;
struct tagBLOCK;
struct tagFUNC;

class TupleType {
public:
    unsigned bits;                  // 0x10 of a Tuple: bits 12..16 are the base type

    int BaseType() const { return (bits >> 12) & 0x1f; }
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14  a def number with a tag, or a pointer to a definition
    Tuple *prev;                    // 0x18  ud_link: the definition of a use, the phi of a phi def
    void *block;                    // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    union {
        unsigned char field_24;     // 0x24  visited bit
        tagSYM *sym;                // 0x24  the symbol of a leaf
    };
    unsigned char secondary_opcode; // 0x25
    unsigned char field_26;         // 0x26
    unsigned char field_27;         // 0x27
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c

    static void __fastcall Remove(Tuple *t, int how);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char flag);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static int __fastcall HasVolatile(Tuple *t);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type,
                                         void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char field_4[0x18];             // 0x04
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct tagFUNC {
    char field_0[8];                // 0x00
    tagBLOCK **blocks;              // 0x08
    char field_c[0x3c];            // 0x0c
    int lineBase;                   // 0x48
};

struct tagSYM {
    char field_0[8];                // 0x00
    unsigned char kind;             // 0x08
    char field_9[3];                // 0x09
    tagSYM *field_c;                // 0x0c
    tagSYM *field_10;               // 0x10
    char field_14[4];               // 0x14
    int field_18;                   // 0x18
    char field_1c[4];               // 0x1c
    unsigned field_20;              // 0x20
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    char field_2c[8];               // 0x2c
    tagSYM *field_34;               // 0x34
    unsigned char field_38;         // 0x38
    unsigned char field_39;         // 0x39
    unsigned char field_3a;         // 0x3a
    unsigned char field_3b;         // 0x3b
};

struct tagSYMLIST {
    tagSYMLIST *next;               // 0x00
    Tuple *field_4;                 // 0x04
};

enum tagMEMPOOL { MEMPOOL_PHI = 0x19 };

extern const unsigned int RegAttrib[];
extern __declspec(thread) int tls_0;

// The compiler's thread state: the SSA part starts 8 bytes in; 0x114c0 is the field this pass reads.
struct SsaTls {
    char field_0[0x114c0];
    int field_114c0;
};
struct ThreadBlock {
    char field_0[8];
    SsaTls ssa;
};
#define TLS ((ThreadBlock *)(&tls_0))

void __fastcall SsaClearPhiVisited(tagFUNC *func);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall freemem(tagMEMPOOL pool);
template<class T> T *__fastcall MscListNew(int pool, T **freeList);
template tagSYMLIST *__fastcall MscListNew<tagSYMLIST>(int, tagSYMLIST **);

// ---------------------------------------------------------------------------------------------------------------
// Late size optimisation

extern __declspec(thread) int tls_dcbc;          // the line of the tuple being made
extern __declspec(thread) int tls_dcb0;          // that line plus the function's base
extern __declspec(thread) tagFUNC *tls_dccc;     // the function being compiled

extern TupleType g_103e7370;
extern TupleType g_103e736c;
extern TupleType g_103e7368;

int __fastcall SzoInstrHiZero(Tuple *t);
int __fastcall SzoInstrHiSignExtensionOfLo32(Tuple *t);
int __fastcall SzoInstrHiSignExtensionOfLo16(Tuple *t);
int __fastcall SzoInstrHiSignExtensionOfLo8(Tuple *t);
int __fastcall SzoResizeCmp(Tuple *a, Tuple *b);
int __fastcall SzoUnnecessaryConvert(Tuple *t);
void __fastcall Volatilize(Tuple *t, int n);
void __fastcall ReplaceSrcVolatile(Tuple *t, Tuple *src, int n, Tuple *extra);
void __fastcall SzoRemoveOpImp(Tuple *t, int a, int b);

// The type mask tests the size optimiser repeats: a leaf of a tracked kind.
static __forceinline int SzoTrackedKind(unsigned char kind)
{
    if (!((1u << kind) & 6)) {
        if (!((1u << kind) & 0x60))
            return 0;
    }
    return 1;
}

// @ 0x10143220 open 79% layout: the profiled original reorders the type and opcode tests and keeps 8, 0x10 and 0xfff
// in stack slots or registers where this build uses immediates
int __fastcall SzoHiZero(tagBLOCK *block)
{
    int changed = 0;
    Tuple *last = block->last;
    for (Tuple *t = block->first->next; t != last; ) {
        Tuple *next = t->next;
        unsigned char kind = t->kind;
        int tracked = 0;

        if (kind == 0xe) {
            tracked = t->dst != 0;
        } else if (kind == 0xf || kind == 0xd) {
            tracked = 0;
        } else if (kind == 0x11) {
            if (t->flags & 8) {
                t = next;
                continue;
            }
            tracked = 2;
        } else if (kind > 0x11) {
            tracked = kind <= 0x1b ? 0 : 1;
        } else {
            tracked = 1;
        }

        if (tracked == 1) {
            int base = t->type.BaseType();
            unsigned size = t->type.bits & 0xfff;
            if (base == 5 || base == 0xf) {
                t = next;
                continue;
            }
            if ((base == 0xc || base == 0xd || base == 0xe) && size <= 0x10) {
                t = next;
                continue;
            }
            if (size > 8) {
                t = next;
                continue;
            }
            Tuple *operand = t->src;
            if (operand) {
                if ((operand->type.bits & 0xfff) > 8) {
                    t = next;
                    continue;
                }
                if ((operand->type.bits & 0x1f000) == 0x5000) {
                    t = next;
                    continue;
                }
            }
        }

        // The line of the tuple, for the diagnostics that follow it.
        tls_dcbc = t->line;
        if (t->line)
            tls_dcb0 = t->line + tls_dccc->lineBase;

        kind = t->kind;
        if (kind == 0x11) {
            if (t->field_3c == 0) {
                unsigned op = t->opcode;
                if (op != 0x54d && (op <= 0x5bb || op >= 0x71d || op == 0x627 || op == 0x63f ||
                                   op == 0x6ae || op == 0x6af)) {
                    t = next;
                    continue;
                }
            }
            Tuple *src2 = t->src->next;
            if (src2 && SzoResizeCmp(t, src2)) {
                changed = 1;
                t = next;
                continue;
            }
            t = next;
            continue;
        }
        if (kind == 0x10) {
            Tuple *operand = t->src;
            if (operand) {
                if (SzoResizeCmp(t, operand)) {
                    changed = 1;
                    t = next;
                    continue;
                }
                t = next;
                continue;
            }
        } else {
            int make = 0;
            if (t->opcode == 0x510) {
                Tuple *dst = t->dst;
                if (SzoTrackedKind(dst->kind)) {
                    tagSYM *sym = dst->sym;
                    unsigned sk = sym->kind;
                    if (sk == 3 || sk == 4 || sk == 5 || sk == 6) {
                        if (!SzoTrackedKind(dst->kind) || sym->field_18 == 0) {
                            if (SzoTrackedKind(t->src->kind) && (t->type.bits & 0xfff) < 8)
                                make = 1;
                        }
                    }
                }
            } else if (t->opcode == 0x531 || t->opcode == 0x537) {
                Tuple *operand = t->src;
                if (SzoTrackedKind(operand->kind) && operand->sym->field_18) {
                    make = 1;
                } else {
                    Tuple *dst = t->dst;
                    if (SzoTrackedKind(dst->kind) && dst->sym->field_18)
                        make = 1;
                }
            }
            if (make) {
                Tuple *tmp = Tuple::MakeTmpUnary(0x510, t->type, Tuple::InsertBefore, t);
                if (Tuple::HasVolatile(t->src)) {
                    Volatilize(tmp, 0);
                    ReplaceSrcVolatile(t, t->src, 1, tmp->dst);
                } else {
                    Tuple::ReplaceSrc(t, t->src, tmp->dst);
                }
                t = next;
                continue;
            }
        }

        Tuple *dst = t->dst;
        if (SzoTrackedKind(dst->kind) && dst->sym->field_18) {
            int hi = SzoInstrHiZero(t);
            for (tagSYM *p = dst->sym->field_c; p; p = p->field_10) {
                int n = (t->dst->type.bits & 0xfff) - p->field_24;
                if (p->field_28)
                    continue;
                if (n < 0)
                    continue;
                n <<= 3;
                int v = hi - n;
                if (v <= 0)
                    v = 0;
                p->field_38 = (unsigned char)v;
            }
        }
        if (SzoInstrHiSignExtensionOfLo32(t)) {
            t->dst->sym->field_3a |= 4;
        }
        if (SzoInstrHiSignExtensionOfLo16(t)) {
            t->dst->sym->field_3a |= 2;
        }
        if (SzoInstrHiSignExtensionOfLo8(t)) {
            t->dst->sym->field_3a |= 1;
        }
        if (t->opcode == 0x514) {
            if (SzoUnnecessaryConvert(t)) {
                SzoRemoveOpImp(t, 1, 0);
                changed = 1;
            }
        }
        t = next;
    }
    return changed;
}

// ---------------------------------------------------------------------------------------------------------------
// SSA peephole candidates that stand for an indirect access

struct tagTUPLIST {
    tagTUPLIST *next;               // 0x00
    Tuple *tuple;                   // 0x04
};

// The thread state this pass reads: the "indirects touched" flag and the free list of tuple list nodes.
struct CollectTls {
    char field_0[0x11cc4];
    int field_11cc4;                // 0x11cc4
    tagTUPLIST *freeList;           // 0x11cc8
};
#define CTLS ((CollectTls *)&tls_0)

extern TupleType g_103e7370;
extern TupleType g_103e736c;
extern TupleType g_103e7368;

char *__fastcall getmem(unsigned pool, unsigned size);
int __fastcall IsDeadStoreableOperation(Tuple *t);
int __fastcall PpSsaIsTrackedIndir(Tuple *t);
int __fastcall PpSsaIndir1Covers2(Tuple *a, Tuple *b);
void __fastcall PpSsaTupRemove(Tuple *t);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
int __fastcall ItfInterferenceOffset(Tuple *a, Tuple *b, long *offset);

// One leaf's type, when the size optimiser treats it as a simple one.
static __forceinline int SsaSimpleType(TupleType type)
{
    if (TupleType::EquivType(type, g_103e7370))
        return 1;
    if (TupleType::EquivType(type, g_103e736c))
        return 1;
    if (TupleType::EquivType(type, g_103e7368))
        return 1;
    return 0;
}

// A type that is simple, or a byte-sized one of the byte, word or dword base types.
static __forceinline int SsaTypeFits(TupleType type, unsigned short typeMask)
{
    if (SsaSimpleType(type))
        return 1;
    int base = type.BaseType();
    unsigned short size = type.bits & typeMask;
    if (base == 0xc || base == 0xd || base == 0xe)
        return size <= 0x10;
    return 0;
}

// @ 0x1007cf10 open 78% layout: the profiled original moves the interference filter and the type tests into cold
// blocks and spills the candidate list; the register roles differ throughout
tagTUPLIST *__fastcall PpSsaStCollectCandidates(tagFUNC *func)
{
    tagTUPLIST *list = 0;
    tagBLOCK *block = *func->blocks;
    if (!block)
        return list;
    const unsigned short typeMask = 0xfff;
    do {
        Tuple *stop = block->last;
        tagTUPLIST *before = list;
        for (Tuple *t = block->first->next; t != stop; t = t->next) {
            if (!(t->flags & 1))
                continue;
            if (list != before) {
                // Look at the candidates added since the block started: interference can make them go.
                tagTUPLIST **pp = &list;
                while (*pp != before) {
                    tagTUPLIST *node = *pp;
                    Tuple *cand = node->tuple;
                    Tuple *def = cand->dst;
                    int drop = 0;
                    for (Tuple *src = t->src; src && !drop; src = src->next) {
                        unsigned char kind = src->kind;
                        if (kind != 6 && kind != 2 && kind != 0xb)
                            continue;
                        if (ItfPartialInterf(src, def)) {
                            drop = 1;
                            break;
                        }
                        long offset;
                        if (ItfInterferenceOffset(src, def, &offset))
                            cand->field_24 = 0;
                    }
                    if (drop) {
                        *pp = node->next;
                        node->next = CTLS->freeList;
                        CTLS->freeList = node;
                        continue;
                    }
                    if (PpSsaIsTrackedIndir(def)) {
                        for (Tuple *dst = t->dst; dst; dst = dst->next) {
                            if (dst->kind != 6)
                                continue;
                            if (!PpSsaIndir1Covers2(dst, def))
                                continue;
                            PpSsaTupRemove(cand);
                            *pp = node->next;
                            node->next = CTLS->freeList;
                            CTLS->freeList = node;
                            break;
                        }
                    }
                    pp = &node->next;
                }
            }

            unsigned op = t->opcode;
            int cls;              // 0: the dead-storeable test, 1: source/destination kinds, 2: type size, 3: type equivalence
            if (op > 0x327) {
                if (op == 0x32a || op == 0x32b)
                    cls = 1;
                else if (op == 0x33c)
                    cls = 3;
                else if (op == 0x33e || op == 0x342)
                    cls = 2;
                else if (op > 0x343 && op <= 0x345)
                    cls = 1;
                else
                    cls = 0;
            } else if (op >= 0x326) {
                cls = 1;
            } else if (op - 0x13b <= 0x24) {
                switch (op) {
                case 0x13b: case 0x13c: case 0x13d:
                case 0x142: case 0x143:
                case 0x15e: case 0x15f:
                    cls = 1;
                    break;
                case 0x151:
                    cls = 3;
                    break;
                case 0x154: case 0x159:
                    cls = 2;
                    break;
                default:
                    cls = 0;
                    break;
                }
            } else {
                cls = 0;
            }

            int direct = 0;
            if (cls == 1) {
                direct = t->src->kind == 1 && t->dst->kind == 6;
            } else if (cls == 2) {
                direct = (t->type.bits & typeMask) < 0x10 && t->src->kind == 1 && t->dst->kind == 6;
            } else if (cls == 3) {
                direct = SsaTypeFits(t->src->type, typeMask) && SsaTypeFits(t->dst->type, typeMask) &&
                         (t->type.bits & typeMask) < 0x10 && t->src->kind == 1 && t->dst->kind == 6;
            }
            if (!direct) {
                if (!IsDeadStoreableOperation(t))
                    continue;
            }

            // t is a candidate: its dst must be a tracked indirect with no side effect worth keeping.
            Tuple *dst = t->dst;
            if (!PpSsaIsTrackedIndir(dst))
                continue;
            int saved = dst->field_28;
            if (Tuple::QuerySideEffectHelper(dst, 1))
                continue;
            if (saved == 3)
                continue;
            if (CTLS->field_11cc4 == 0) {
                Tuple *s = dst->src;
                if (s->kind == 1) {
                    tagSYM *reg = (tagSYM *)s->field_28;
                    if (reg && reg->kind == 1)
                        continue;
                }
            }
            tagTUPLIST *node;
            if (CTLS->freeList) {
                node = CTLS->freeList;
                CTLS->freeList = node->next;
            } else {
                node = (tagTUPLIST *)getmem(8, 8);
            }
            t->field_24 = 1;
            node->next = list;
            node->tuple = t;
            list = node;
        }
        // Drop the candidates this block marked as dead.
        if (list != before) {
            tagTUPLIST **pp = &list;
            while (*pp != before) {
                tagTUPLIST *node = *pp;
                if (node->tuple->field_24 == 0) {
                    *pp = node->next;
                    node->next = CTLS->freeList;
                    CTLS->freeList = node;
                    continue;
                }
                pp = &node->next;
            }
        }
        block = block->next;
    } while (block);
    return list;
}


