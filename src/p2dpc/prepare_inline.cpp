struct tagSYMWALKDATA;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct callStubInfo {
    unsigned field_0, field_4, field_8;
    char pad[0x38];
    unsigned nextIndex;
};
callStubInfo *sub_102342d0();

#pragma pack(push, 1)
struct NameInfo { char pad[0xe]; unsigned value; };
struct NameRef { unsigned field_0; NameInfo *info; };
struct SymInfo { char pad[0x37]; NameRef *ref; };
#pragma pack(pop)

class Tuple;
struct tagSYM {
    unsigned type;
    SymInfo *info;
    unsigned char kind;
    char pad[0xf];
    Tuple *def;
    char field_1c[0x20];
    unsigned index;
    char field_40[0x24];
};
class Tuple {
public:
    unsigned field_0;
    Tuple *next;
    unsigned field_8;
    unsigned char kind;
    char pad[0x13];
    unsigned short field_20;
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
    char field_34[0x14];
    unsigned short op;
    static void Remove(Tuple *, int);
};
struct tagBLOCK {
    char pad[0x1c];
    Tuple *first, *last;
};
struct BlockRange { tagBLOCK *first, *last; };
struct tagFUNC { char pad[8]; BlockRange *blocks; };
int sub_10234380(Tuple *, Tuple *, Tuple **);
void sub_10236600(Tuple *);

// @ 0x1022ca40 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg next ecx; reg k0xb91 esi; reg op eax
void DPPrepareForInlining(tagFUNC *func)
{
    Tuple *end = func->blocks->last->last;
    for (Tuple *t = func->blocks->first->first->next; t != end; ) {
        Tuple *next = t->next;
        t->field_20 = 0;
        if (t->kind == 0x12) {
            unsigned short op = t->op;
            _ReadWriteBarrier(); // Keep the separate zero-extending load before the word comparison.
            if (op != 0xb91) {
                t = next;
                continue;
            }
            Tuple *src = t->src->sym->def->src;
            callStubInfo *state = sub_102342d0();
            state->field_4 = src->sym->info->ref->info->value;
            state->field_8 = sub_10234380(t, t->src->next, 0);
            sub_10236600(t->src->sym->def);
            sub_10236600(t->src->next->sym->def);
            Tuple::Remove(t, 0);
        }
        t = next;
    }
}

struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    unsigned field_8;
    tagSYM items[1];
};
struct SymTable { char pad[0x10]; SymChunk *head; };
extern __declspec(thread) SymTable *tls_11534;
void SymWalkFunction(tagFUNC *, void (__fastcall *)(tagSYMWALKDATA *), int);
void sub_10235590(tagSYMWALKDATA *);
template<int Pool, class T> T *AllocateArray(unsigned);
class PointsToAnalysis {
    tagFUNC *func;
    unsigned count;
    tagSYM **symbols;
    void PrepareForAddrOfAnalysis();
};

// @ 0x10235510 forced 0,3,5,8,9,6,4,7,1,2; frame align pad; counts entry=1000 fill; speed off
void PointsToAnalysis::PrepareForAddrOfAnalysis()
{
    sub_102342d0()->nextIndex = 1;
    SymWalkFunction(func, sub_10235590, 0);
    count = sub_102342d0()->nextIndex - 1;
    symbols = AllocateArray<8, tagSYM *>(count);
    for (SymChunk *chunk = tls_11534->head; chunk; chunk = chunk->next)
        for (tagSYM *s = chunk->items; s < chunk->end; ++s)
            if (s->kind != 0x10 && s->index)
                symbols[s->index - 1] = s;
}
