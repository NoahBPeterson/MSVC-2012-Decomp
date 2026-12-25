// Building the vectoriser's do-loop forest.
class TupleType { public: unsigned bits; };
struct VectInfoRec;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    VectInfoRec *field_3c;
    static Tuple *__fastcall FindNextOpcode(Tuple *, unsigned long);
};

struct VectInfoRec {
    char pad[0x24];
    Tuple *field_24;                        // +0x24
    char pad2[0x40];
    Tuple *inner;                           // +0x68
    Tuple *sibling;                         // +0x6c
    Tuple *outer;                           // +0x70
    char rest[0x38];
    int field_ac;                           // +0xac
    void set_outer(Tuple *v) { outer = v; }
};

struct tagBLOCK {
    tagBLOCK *next;
    char pad[0x18];
    Tuple *marker;                          // +0x1c
    char rest[0x8c];
    int field_ac;                           // +0xac
};
struct tagFLOWGRAPH { tagBLOCK *first; tagBLOCK *last; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[4];
    Tuple *field_10;
};

typedef Tuple *(__fastcall *VNFWalkCallback)(tagFUNC *, Tuple *);
void __fastcall VNF_ConstructDoLoopGraphHelper(Tuple *);
void __fastcall VNF_WalkLoopsHelper(tagFUNC *, Tuple *, VNFWalkCallback);
Tuple *__fastcall sub_101639d0(tagFUNC *, Tuple *);

// @ 0x10104f60 exact
void __fastcall VNF_ConstructDoLoopGraphHelper(Tuple *t)
{
    while (t) {
        VectInfoRec **loop = &t->field_3c;
        VectInfoRec *info = *loop;
        Tuple *inner = Tuple::FindNextOpcode(info->field_24, 0x556);
        info->inner = inner;
        while (inner) {
            inner->field_3c->outer = t;
            VNF_ConstructDoLoopGraphHelper(inner);
            inner = Tuple::FindNextOpcode(inner, 0x556);
        }
        t = Tuple::FindNextOpcode(t, 0x556);
        (*loop)->sibling = t;
    }
}

// @ 0x10163790 exact
void __fastcall VNF_ConstructDoLoopGraph(tagFUNC *func, unsigned char flag)
{
    Tuple *t = Tuple::FindNextOpcode(func->graph->first->marker, 0x556);
    func->field_10 = t;
    if (t) {
        ((VectInfoRec *)t->field_3c)->outer = 0;
        VNF_ConstructDoLoopGraphHelper(t);
    }
    if (!flag)
        return;
    for (tagBLOCK *b = func->graph->first; b; b = b->next)
        b->field_ac = 0;
    VNF_WalkLoopsHelper(func, func->field_10, sub_101639d0);
}
