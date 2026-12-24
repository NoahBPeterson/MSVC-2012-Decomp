// Marks line changes with no-op intrinsics (0x992).
struct tagSYM;
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    typedef void (*Insert)(Tuple *, Tuple *);
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[0x18 - 0xe];
    Tuple *prev;                                    // 0x18
    char field_1c[4];
    unsigned short line;                            // 0x20
    char field_22[0x3c - 0x22];
    int field_3c;
    char field_40[8];
    unsigned short intrinsic;                       // 0x48

    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short, Insert, Tuple *);
    static __forceinline Tuple *MakeIntrinsicNoDst(unsigned short number, TupleType type, Insert insert, Tuple *where)
    {
        return MakeIntrinsic(0x553, type, 0, 0, 0, 0, 0, number, insert, where);
    }
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
};
struct tagLINERANGE {
    char field_0[0x1c];
    void *field_1c;
};
tagLINERANGE *LinVirtualToLineRange(unsigned long);
extern "C" int sub_10234800(Tuple *);
extern TupleType g_103fa5a4;
extern __declspec(thread) unsigned tls_dcbc;        // the line that new tuples get
extern __declspec(thread) unsigned tls_dcc0;        // its value before
enum { LineMarker = 0x992 };

static __forceinline void MakeMarker(Tuple *t, Tuple::Insert insert, Tuple *where)
{
    tls_dcc0 = tls_dcbc;
    tls_dcbc = t->line;
    Tuple::MakeIntrinsicNoDst(LineMarker, g_103fa5a4, insert, where);
    tls_dcbc = tls_dcc0;
}

static __forceinline unsigned short LineOf(Tuple *t) { __assume(t != 0); return t->line; }
static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline unsigned short IntrinsicOf(Tuple *t) { __assume(t != 0); return t->intrinsic; }
static __forceinline unsigned OpcodeOf(Tuple *t) { __assume(t != 0); return t->opcode; }

static __forceinline Tuple *PrecedingMarker(Tuple *p, Tuple *t)
{
    while (p) {
        if ((p->flags & 1) &&
            (KindOf(p) != 0x12 || IntrinsicOf(p) != LineMarker || LineOf(p) <= LineOf(t)))
            return p;
        p = p->prev;
    }
    return p;
}

// @ 0x10234540 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0
extern "C" void sub_10234540(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
        next = t->next;
        if (KindOf(t) == 0x11 && !t->field_3c && OpcodeOf(t) != 0x54d &&
            (OpcodeOf(t) <= 0x5bb || OpcodeOf(t) >= 0x71d || OpcodeOf(t) == 0x627 || OpcodeOf(t) == 0x63f ||
             OpcodeOf(t) == 0x6ae || OpcodeOf(t) == 0x6af)) {
            if (LineOf(t)) {
                Tuple *p = PrecedingMarker(t->prev, t);
                if (!p || LineOf(p) != LineOf(t)) {
                    Tuple *where = t;
                    for (Tuple *q = t->prev; q; where = q, q = q->prev) {
                        if (KindOf(q) == 0x16 && OpcodeOf(q) == 0x599)
                            continue;
                        if (KindOf(q) != 0x12 || IntrinsicOf(q) != LineMarker)
                            break;
                        void *file = LinVirtualToLineRange(LineOf(q))->field_1c;
                        if (file != LinVirtualToLineRange(LineOf(t))->field_1c || LineOf(q) <= LineOf(t))
                            break;
                    }
                    MakeMarker(t, Tuple::InsertBefore, where);
                }
            }
        }
        if (sub_10234800(t))
            MakeMarker(t, Tuple::InsertAfter, t);
    }
}
