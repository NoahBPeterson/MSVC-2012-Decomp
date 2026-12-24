#include "ssa.h"

struct TupleType { unsigned value; };

extern const unsigned long RegAttrib[];
extern __declspec(thread) int tls_index;
struct tagSYM { char field_0[0x64]; };
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    void *list;
};
extern __declspec(thread) tagSYM *tls_113f4;
extern __declspec(thread) SsaDefUses *tls_114cc;

int __fastcall CCPTupCondcode(Tuple *);
unsigned char __fastcall CCPChangeCC(Tuple *, unsigned char);
int __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall PrependSrc(Tuple *, Tuple *);
void __fastcall PpAddCcDst(Tuple *);
void __fastcall PpSsaTupReplaceSpecificDst(Tuple *, Tuple *, Tuple *);
int __fastcall MapOpcode(int);

static __forceinline Tuple *addressDefinition(Tuple *p)
{
    unsigned char kind = p->kind;
    if (!(1u << kind & 0x66))
        return 0;
    if (kind == 1 && p->reg && p->reg->kind == 1 && (RegAttrib[p->reg->number] & 4))
        return 0;
    return p->udLink;
}

// Require at least one address operand, and check both base and index when present.
// @ 0x1007d3b0 forced 0,3,9,10,11,19,20,21,22,17,18,6,13,7,8,14,15,16,23,24,25,12,1,2,4,5~; speed off; counts entry=1000 fill
int __fastcall PpSsaIsTrackedIndir(Tuple *t)
{
    if ((unsigned long)t->block & 0x1c00)
        return 0;
    if (!t->src && !t->dst)
        return 0;
    if (t->src && !addressDefinition(t->src))
        return 0;
    if (t->dst && !addressDefinition(t->dst))
        return 0;
    return 1;
}

// @ 0x1007d300 forced 0,1~,7,15,16,2,3,4,5,6~,8,9,12,13,14,10,11
bool __fastcall IsDeadStoreableOperation(Tuple *t)
{
    Tuple *d = t->dst;
    if (!d || d->kind != 6)
        return false;
    unsigned op = t->opcode;
    if (op <= 0xf7) {
        if (op != 0xf7 && op != 3 && op != 0x75 && op != 0xa)
            return false;
    } else if (op < 0x16c || (op > 0x16d && op != 0x29e && op != 0x2b5)) {
        return false;
    }
    Tuple *interf = Tuple::FindDstRegInterf(t, &tls_113f4[0x161]);
    if (interf && tls_114cc[interf->field_14 >> 2].count)
        return false;
    return Tuple::QuerySideEffectHelper(t, 1) ? false : true;
}
