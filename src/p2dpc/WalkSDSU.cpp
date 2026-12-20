// build: ltcg
// WalkSDSU: follow a tuple's source to the symbols it reads and record them.
struct tagBV;
class Tuple;
struct tagSYM {
    unsigned field_0;
    int field_4;
    unsigned field_8;
    tagSYM *base;                        // 0xc
    char pad_10[0x10];
    unsigned key;                        // 0x20
    char pad_24[0x20];
    tagBV *loads;                        // 0x44
    tagBV *stores;                       // 0x48
    unsigned char access, read, written; // 0x4c..0x4e
    char pad_4f;
    unsigned char flags;                 // 0x50
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;                     // 0x8
    unsigned char kind;                  // 0xc
    char pad_d[0x17];
    tagSYM *sym;                         // 0x24
    char pad_28[8];
    Tuple *src, *dst;                    // 0x30, 0x34
};
void SbvSetBit(tagBV *, unsigned long);
int sub_10234a20(tagSYM *);

class PointsToAnalysis {
    char pad_0[0x44];
    void TrackSym(tagSYM *);
    void WalkSrcs(tagSYM *, Tuple *, int, int);
    __declspec(noinline) void WalkMBAssignSDSU(tagSYM *, tagSYM *);
    void WalkSDSU(tagSYM *, Tuple *, int, int);
};

// Stand-in for the real body in walkmb.cpp: it never reads this, so callers pass no ecx
void PointsToAnalysis::WalkMBAssignSDSU(tagSYM *a, tagSYM *b)
{
    SbvSetBit(a->loads, b->key);
}

// @ 0x102379c0 open 96% frame: original has the unused 4-byte pad slot (push ecx/pop ecx; decided by the link) and keeps t->src in ecx where we use eax
void PointsToAnalysis::WalkSDSU(tagSYM *a, Tuple *t, int store, int extra)
{
    if (t->kind != 0x12) {
        Tuple *s = t->src;
        if (s->kind == 6) {
            Tuple *v = s->src;
            tagSYM *sym = v->sym;
            sym->flags |= 1;
            sym->access |= 1;
            TrackSym(sym);
            if (store) {
                tagSYM *d = t->dst->sym;
                if (sub_10234a20(d)) {
                    TrackSym(d);
                    SbvSetBit(a->stores, d->key);
                    SbvSetBit(d->loads, sym->key);
                }
            } else {
                SbvSetBit(a->loads, sym->key);
            }
        } else {
            switch (t->opcode) {
            case 0x525: {
                tagSYM *m = t->dst->sym;
                SbvSetBit(a->stores, m->base->key);
                TrackSym(m->base);
                WalkMBAssignSDSU(m->base, t->src->sym->base);
                break;
            }
            case 0x50d:
            case 0x510:
            case 0x52c:
            case 0x52d:
            case 0x552:
                if (sub_10234a20(t->dst->sym))
                    WalkSrcs(a, t, store, extra);
                break;
            }
        }
    }
}
