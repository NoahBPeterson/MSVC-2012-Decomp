// build: ltcg
// Register uses introduced by folding a load's component operands.
struct tagSYM {
    char pad_0[0xc];
    tagSYM *root;
    char pad_10[0x28];
    unsigned candidate;
    int field_3c;
    unsigned references;
};
struct tagBV {
    void *head;
    unsigned char pool;
};
enum tagMEMPOOL { MP_8 = 8 };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char pad_d[0xb];
    unsigned position;                           // +0x18 in a copied source
    unsigned operandFlags;
    int field_20;
    tagSYM *sym;
    char pad_28[8];
    Tuple *src;
    static Tuple *AppendSrc(Tuple *, Tuple *);
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0xc];
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs, *uses;
    tagSYM *physreg;
    char pad_20[8];
    unsigned lastUse;
    char pad_2c[0x14];
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    tagNCOLREGION *regions;
    int field_c;
    tagNCOLTUPRGN *ranges;
    tagNCOLTUPNUMLIST *defs, *uses, *appears;
    tagBV *field_20, *componentUses;
    char pad_28[0x1c];
    unsigned lastAppear;
    int field_48;
    unsigned flags;
    char pad_50[0xc];
};
struct tagNCOLLOAD {
    char pad_0[0x14];
    unsigned position;
    int field_18;
    unsigned flags;
};
struct BlockData {
    tagBV *liveIn, *liveOut;
    char pad_8[0x2c];
};
struct AllocatorTls {
    char pad_0[0xf638];
    tagNCOLLIFETIME *lifetimes;
    int field_f644;
    BlockData *info;
    int field_f64c;
    unsigned *blockOf;
    Tuple **instructions;
};
struct ThreadBlock {
    char pad_0[8];
    AllocatorTls state;
};
__declspec(thread) ThreadBlock tls_0;
// The original reads the thread state again where one plain access would be read once. Reached through a checked pointer
// (State) a field is a value of its own beside the direct read; which read uses which form was found by comparing the code.
static __forceinline AllocatorTls *State()
{
    AllocatorTls *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
void NColInsertInNumList(tagNCOLTUPNUMLIST **, unsigned);
void NColBreakUpTups(tagNCOLTUPRGN *);
void NColExtendLiveness(tagNCOLLIFETIME *, unsigned);
void NColReserveRange(tagSYM *, tagNCOLTUPRGN *, tagNCOLLIFETIME *, int);
int NColMdIsFoldableDef(Tuple *);
int NColMdNoFoldBenefit(Tuple *, Tuple *, tagSYM *, unsigned char);
int NColAnySrcMemOprModifiedInLife(Tuple *, tagNCOLLIFETIME *, tagSYM *);
void NColMdFoldDef(Tuple *, Tuple *, Tuple *);

// Kept out of line as in region.cpp and walks.cpp. Their arguments survive the calls.
__declspec(noinline) int NColHasComponents(Tuple *instr)
{
    for (Tuple *t = instr->src; t; t = t->next)
        if (t->kind == 1)
            return 1;
    return 0;
}

__declspec(noinline) void NColRemoveFromTupList(tagNCOLTUPNUMLIST **head, unsigned pos)
{
    tagNCOLTUPNUMLIST *p;
    while ((p = *head) && p->position != pos)
        head = &p->next;
    *head = (*head)->next;
}

// A stand-in for the body in src/ncolor/update_physreg.cpp; it shows c2 what the link knew: the last argument is not read.
// (NColReserveRange and NColReserveRegion belong to the stand-in; the original has no such functions.)
__declspec(noinline) void NColUpdatePhysregAvail(tagSYM *reg, tagNCOLREGION *region, tagNCOLLIFETIME *life, int reserveStart, int)
{
    for (tagNCOLTUPRGN *range = region->ranges; range; range = range->next)
        NColReserveRange(reg, range, life, reserveStart);
}

// A second caller, as other files have them: without it the link writes this file's one value of reserveStart into the stand-in.
void NColReserveRegion(tagSYM *reg, tagNCOLREGION *region, tagNCOLLIFETIME *life)
{
    NColUpdatePhysregAvail(reg, region, life, 0, 0);
}

// @ 0x10186d20 forced 0,1,2,4,10,11,5,3,6,7,8,9,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,31,32,33,36,37,38,34,35,28,29,39,30; speed off; frame align pad; counts entry=10000000 fill @15=20000 @16=9980000 L13#1=97365260/876287338 @13=9736526 @14=963916072 L22#1=7323109/2676891 L44#1=639597/6684850 L13#2=788658604/87628734 L25#1=1338/2675553 L26#1=1338/2674215 @95=1292 @96=644719 L53#1=8448193/85336 @93=560186 @94=7888810 L61#1=493296/151423 L51#1=488174/6414 L63#1=151326/97
__declspec(noinline) void NColInsertUse(tagNCOLLIFETIME *life, unsigned pos)
{
    NColInsertInNumList(&life->uses, pos);
    NColInsertInNumList(&life->appears, pos);
    if (pos > life->lastAppear)
        life->lastAppear = pos;

    unsigned last = 0;
    tagNCOLTUPRGN *nearest = 0;
    tagNCOLTUPRGN *range;
    for (range = life->ranges; range; range = range->next) {
        if (pos <= range->end && pos >= range->start)
            break;
        if (range->end > last && pos > range->end) {
            last = range->end;
            nearest = range;
        }
    }

    // Uncolored values can extend along predecessor edges. For a colored
    // value, split the range and mark both ends of the intervening blocks.
    tagNCOLREGION *regions = life->regions;
    if (!range) {
        unsigned firstBlock = tls_0.state.blockOf[last];
        unsigned lastBlock = tls_0.state.blockOf[pos];
        if (!regions) {
            if (firstBlock == lastBlock)
                nearest->end = pos;
            else
                NColExtendLiveness(life, pos);
            return;
        }
        nearest->end = pos;
        if (firstBlock != lastBlock) {
            NColBreakUpTups(nearest);
            unsigned bit = life->sym->candidate;
            SbvSetBit(tls_0.state.info[firstBlock].liveOut, bit);
            SbvSetBit(tls_0.state.info[lastBlock].liveIn, bit);
            while (++firstBlock < lastBlock) {
                SbvSetBit(State()->info[firstBlock].liveIn, bit);
                SbvSetBit(State()->info[firstBlock].liveOut, bit);
            }
        }
    }
    if (!regions)
        return;

    tagNCOLREGION *owner = 0;
    last = 0;
    nearest = 0;
    tagNCOLREGION *r;
    for (r = regions; r; r = r->next) {
        for (range = r->ranges; range; range = range->next) {
            if (pos <= range->end && pos >= range->start)
                break;
            if (range->end > last && pos > range->end) {
                last = range->end;
                owner = r;
                nearest = range;
            }
        }
        if (range) {
            NColInsertInNumList(&r->uses, pos);
            if (pos > r->lastUse)
                r->lastUse = pos;
            return;
        }
    }
    if (owner) {
        // Only the added interval changes this register's availability.
        tagNCOLREGION added = {0};
        tagNCOLTUPRGN span = {0};
        nearest->end = pos;
        NColBreakUpTups(nearest);
        owner->lastUse = pos;
        NColInsertInNumList(&owner->uses, pos);
        life->flags |= 0x100;
        span.start = last;
        span.end = pos;
        added.ranges = &span;
        // The final stack argument is unused by NColUpdatePhysregAvail.
        NColUpdatePhysregAvail(owner->physreg, &added, life, 1, 0);
    }
}

// @ 0x10186b60 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24/25,26,27; speed off; frame align on; counts entry=10000000 fill L10#1=32795693/537640 L40#1=32782991/12702 L12#3=242792/377 L20#1=2/0 L30#1=536025/1613 L34#1=526511/11127
void NColAddComponentUses(tagNCOLLIFETIME *life, tagNCOLLOAD *load, unsigned pos)
{
    unsigned target = load->position;
    Tuple *dest = State()->instructions[target];
    int special = (load->flags & 0xb) != 0;
    Tuple *instruction = tls_0.state.instructions[pos];
    Tuple *next;
    for (Tuple *src = instruction->src; src; src = next) {
        unsigned char kind = src->kind;
        next = src->next;
        if (kind == 1) {
            tagNCOLLIFETIME *component = &State()->lifetimes[src->sym->root->candidate];
            if (!special && !component->regions && !component->defs->next) {
                Tuple *def = tls_0.state.instructions[component->defs->position];
                if (NColMdIsFoldableDef(def) &&
                    NColMdNoFoldBenefit(instruction, def, component->sym, 0) != 0x7fffffff &&
                    !NColHasComponents(def) &&
                    !NColAnySrcMemOprModifiedInLife(def, life, life->sym) &&
                    !NColAnySrcMemOprModifiedInLife(def, component, component->sym)) {
                    // Folding can replace both components of this pair.
                    int restart = (src->operandFlags & 0x80) && next && (next->operandFlags & 0x80);
                    NColMdFoldDef(instruction, src, def);
                    NColRemoveFromTupList(&component->uses, pos);
                    NColRemoveFromTupList(&component->appears, pos);
                    if (restart)
                        next = instruction->src;
                    continue;
                }
            }
            NColInsertUse(component, target);
            if (special)
                component->flags |= 0x10;
            else
                Tuple::AppendSrc(dest, src)->position = pos;
            if (!component->componentUses) {
                tagBV *set = BvAllocPbv(MP_8);
                set->pool = MP_8;
                component->componentUses = set;
            }
            SbvSetBit(component->componentUses, target);
        } else if (kind == 2) {
            ++src->sym->root->references;
        }
    }
}
