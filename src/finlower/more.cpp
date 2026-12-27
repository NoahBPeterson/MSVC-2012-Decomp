// More final-lowering helpers (finlower.obj).
#include "fleet/tuple_t138.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(field_38)

CHECKED_READ(dst)

struct tagSYM { char pad[8]; unsigned char field_8; char pad9[3]; tagSYM *field_c; char pad10[8]; int field_18; char pad1c[8]; int size; union { int offset; tagSYM *field_28; }; char pad2c[0x38]; };
// The machine's registers as symbols: the condition codes and one part of them (the part that inc and dec set, it seems).
struct RegisterSyms { char pad[0x89e4]; tagSYM flags; tagSYM flagsPart; };
struct tagFUNC { char pad[0x70]; int field_70; };

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> BGIEnabled;
extern TupleType g_103fa64c;
extern TupleType g_103fa65c;
unsigned long __fastcall MapOpcode(unsigned long op);
Tuple *MakeIntConst(int ty);
Tuple *SzoRetypeLeaf(Tuple *leaf, TupleType type, int flag);
void CCSetUse(Tuple *t);
long GetArgAreaOffset(tagFUNC *func, Tuple *leaf);
int __fastcall FixIval(int lo, int hi);
__int64 __fastcall allshl(__int64 a, unsigned shift);
int __fastcall CCPTupCondcode(Tuple *t);
void __fastcall CCPChangeCC(Tuple *t, unsigned cc);
int __fastcall LoCheckCCLiveness(Tuple *t);
void __fastcall LoFinalOptimizeRet(Tuple *t);
char __fastcall StackHasOnlyArgumentArea(tagFUNC *func);
int __fastcall HasBranchLabel(Tuple *t);
int __fastcall FgFixInvertedBranches(Tuple *t);
void *__fastcall StkGetOverlayedSyms(tagFUNC *func);
void __fastcall MscCollectRegsKilledByTailcall(tagFUNC *func, Tuple *t);
void __fastcall TransferSrcs(Tuple *dst, Tuple *src);
int __fastcall HasVolatile(Tuple *t);
int __fastcall LoCheckCallRetToJmp(Tuple *t, void *out1, void *out2);
int __fastcall csize(Tuple *t);
int __fastcall Volatilize(Tuple *t, int n);
unsigned __fastcall GetParameter(tagFUNC *func, unsigned n);
Tuple *__fastcall Tuple_MakeSym(unsigned op, tagSYM *sym);
extern unsigned char RegAttrib[];
extern unsigned char SymExtractOpcode[];
extern int DebugCallSiteInfo;
extern char *g_103fa64c_sym;

// Nonzero for a register or symbol leaf. The mask is kept in a local, or the test of it becomes a `test`.
static __forceinline int LeafMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1016dad0 forced 0,1,2,7,8,3,4,5,6,9,10,13,14,15,16,18,17,11,12~; shrinkwrap off
Tuple *__fastcall ArgumentIsSameSlotParameter(tagFUNC *func, Tuple *arg)
{
    Tuple *value = arg->src;
    if (!LeafMask(value))
        return 0;
    tagSYM *reg = value->reg;
    if (!reg)
        return 0;
    Tuple *p;
    for (p = arg->prev; p; p = p->prev) {
        if (p->kind == KIND_LABEL)
            return 0;
        if ((p->flags & TUPLE_IS_INSTR) && Tuple::FindDstRegInterf(p, reg))
            break;
    }
    if (p && (((unsigned short)p->type.bits ^ (unsigned short)arg->type.bits) & 0xfff) == 0 &&
        (p->opcode == 0x13b || p->opcode == 0x154 || p->opcode == 0x159)) {
        Tuple *home = p->src;
        if (home->kind == 2 && home->sym->field_8 == 5 &&
            GetArgAreaOffset(func, home) == arg->dst->field_38)
            return p;
    }
    return 0;
}

// @ 0x101a4dd0 forced 0,1,2,3,4,5,6,7,11,13,8,9,10,12; reg _sym$1 ebx; reg _part$1 edx; reg _t$1 edi
int __fastcall LoFinalAddSubToIncDecWithLiveCCIsOk(Tuple *t, tagSYM *sym)
{
    Tuple *dst = Tuple::FindDstRegInterf(t, &((RegisterSyms *)tlsContext.registers)->flags);
    if (!dst || !((1 << dst->kind) & 6))
        return 0;
    tagSYM *part = dst->sym;
    if (!part->field_18 || part->field_c != sym->field_c)
        return 0;
    Tuple *leaf;
    Tuple *use = Tuple::FindUseSym(t, part, &leaf);
    if (!use || !(use->flags & TUPLE_IS_INSTR) || use->opcode != 0xff)
        return 0;
    unsigned char cc = use->condition & 0x1f;
    if (cc == 2 || cc == 1)
        return 1;
    // A user that reads nothing outside that part is fine too.
    tagSYM *used = leaf->sym;
    if (((RegisterSyms *)tlsContext.registers)->flagsPart.offset <= used->offset &&
        ((RegisterSyms *)tlsContext.registers)->flagsPart.offset + ((RegisterSyms *)tlsContext.registers)->flagsPart.size >= used->offset + used->size)
        return 1;
    return 0;
}

// @ 0x10141f30 forced 0,1,2,3,4,5,6,7,9,10,12,13,14,8,11; frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
void __fastcall LoFinalXorRegReg(Tuple *t, int setCC)
{
    t->opcode = MapOpcode(0x2b5);
    Tuple *dst = t->dst;
    if (LeafMask(dst) && dst->sym->field_8 == 3 && dst->kind == KIND_REG &&
        dst->reg && dst->reg->field_8 == 1 && !dst->reg->field_28 &&
        dst->type.Size() == (unsigned)dst->sym->field_c->size && dst->type.Size() < 4) {
        // The upper part of the register is cleared as well, which costs nothing.
        TupleType whole((TyBaseType)dst->type.BaseType(), 4, TY_ALIGN_DEFAULT);
        t->type = whole;
        SzoRetypeLeaf(dst, whole, 0);
    }
    Tuple *old = t->src;
    if (old) {
        Tuple::ReplaceAndUnlinkSrc(t, old, dst);
        Tuple::Free(old);
    } else {
        Tuple::AppendSrc(t, dst);
    }
    Tuple::PrependSrc(t, dst);
    if (setCC)
        CCSetUse(t);
}

// @ 0x101a3a80 forced 0,15,16,1,2,3,4,9,10,11,12,13,8,14/5,6,7; frame align on; spill k0; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg t244 eax; reg t245 ecx
int __fastcall LoFinalLEAtoMOV(Tuple *t)
{
    Tuple *addr = t->src;
    if (addr->field_38 || (addr->scale & 0xf))
        return 0;
    Tuple *base = addr->src;
    if (base && Read_dst(addr))
        return 0;
    if (BGIEnabled.value && !base && !Read_dst(addr)) {
        t->opcode = MapOpcode(0x13b);
        Tuple::ReplaceSrc(t, addr, Tuple::MakeIntConst(g_103fa65c, 0));
        return 1;
    }
    Tuple *reg = Read_dst(addr);
    if (!reg)
        reg = base;
    if (reg->kind != KIND_REG)
        return 0;
    if (reg->reg != t->dst->reg) {
        t->opcode = MapOpcode(0x13b);
        Tuple::AppendSrc(t, reg);
        Tuple::RemoveSrc(t, addr);
    } else {
        Tuple::Remove(t->prev->next, 0);
    }
    return 1;
}

void __fastcall TrySignBitTestPeep(Tuple *t);

void __fastcall LoTestToBitTestPeep(Tuple *t);

void __fastcall TryRemoveArgumentAreaFromStackFrame(tagFUNC *func);

bool __fastcall LoFinalTryCallRetToJmp(Tuple *t, tagFUNC *func);
