// Aggregate PAS indexes that must be treated conservatively (interf.obj).
struct tagBV;

extern __declspec(thread) int tls_index;
extern __declspec(thread) struct AggList *tls_ecd8;
extern __declspec(thread) tagBV *tls_ec84;      // the set being built
extern __declspec(thread) unsigned tls_ec68;
extern __declspec(thread) unsigned tls_ec2c;

struct AggList {
    AggList *next;
    unsigned field_4;       // PAS index
    tagBV *field_8;         // PAS indexes folded into it
    int field_c;
    unsigned char seen : 1;
    unsigned char found : 1;
    unsigned char field_10_rest : 6;
};

struct tagSBV {
    unsigned field_0;
    unsigned lo;
    unsigned hi;
};

extern unsigned BIT_masks[];
extern unsigned g_100013b4[];

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
unsigned long __fastcall SbvNext(tagBV *bv);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *bv, unsigned long bit);

// @ 0x100d1d70 open 77% regalloc: the original keeps the "seen" flag in a frame slot from the start (and [ebp-4],0 / mov [ebp-4],1) and the TLS block at -8; this build puts the flag in a register and spills it later (xor/mov), TLS block at -4. Block order also differs (profile).
void __fastcall ItfComputeConservativeAggregatePasIndices(tagBV *bv)
{
    int seen;
    for (AggList *agg = tls_ecd8; agg; agg = agg->next) {
        seen = 0;
        int found = 0;
        if (SbvTestBit(tls_ec84, agg->field_4))
            found = 1;
        for (unsigned long bit = SbvNext(agg->field_8); bit != (unsigned long)-1; bit = SbvNext(0)) {
            if (bit < tls_ec68 || (bit >= tls_ec2c && !SbvTestBit(bv, bit)))
                seen = 1;
            if (SbvTestBit(tls_ec84, bit)) {
                unsigned idx = agg->field_4;
                tagSBV *node = SbvGetOrAddNode(tls_ec84, idx);
                found = 1;
                node->lo |= BIT_masks[(idx & 0x3f) * 2];
                node->hi |= g_100013b4[(idx & 0x3f) * 2];
            }
        }
        if (seen && found) {
            agg->found = found;
            agg->seen = seen;
        }
    }
}
