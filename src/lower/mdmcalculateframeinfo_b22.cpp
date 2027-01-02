// build: ltcg
// mdmisc.obj: MdmCalculateFrameInfo works out the frame a function needs and writes it into the function.
//
// The bodies of MdmRegArgInfoUpdate and MdmCanShrinkWrap (matched in src/mdmisc) stand here too: the original keeps ecx
// over the calls of both.
#include "symbol.h"
#include "tuple.h"
#include "func.h"
#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> RTC_GZFlag;

// An entry of the register table, 0x64 bytes each.


// The arguments of a function: what is known of the registers it uses.
struct ArgInfo {
    int field_0;
    int state;                                      // 4
    char field_8[0x14];
    unsigned long *regs;                            // 0x1c: numbers of registers, ended by a 0
};

struct Block {
    char field_0[0x1c];
    Tuple *tuples;                                  // 0x1c
};
struct BlockList {
    Block *first;
};

#pragma pack(push, 1)
struct FuncSymbol {
    char field_0[0x20];
    unsigned char field_20;                         // 0x20
    char field_21[0x8d];
    unsigned flags;                                 // 0xae
};
#pragma pack(pop)

extern const unsigned long RegAttrib[];

void MdmRecalcArgSizeAndRegUsage(tagFUNC *func);
void MdmRegArgInfoClear();
void MdmRegArgInfoSave(unsigned long *regs);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *sym, int n);
unsigned long MdmEstimateFrameInfo(tagFUNC *func, int n, unsigned long value,
                                   int *a, int *b, long *c, long *d);
void LoPatchAlloca(tagFUNC *func);
Tuple *MscShrinkWrap(tagFUNC *func, Tuple *t);
void MdmAdjustRegParams(tagFUNC *func);
int MdmUsesOneParamHomeLocation(tagFUNC *func, tagSYM *sym, int n);

__declspec(noinline) int MdmRegArgInfoUpdate(tagFUNC *func)
{
    unsigned flags = func->flags;
    return (flags & 0x4a00000) || !(flags & 0x80000) || ((ArgInfo *)func->regions_2c)->state == 7;
}

__declspec(noinline) int MdmCanShrinkWrap(tagFUNC *func)
{
    if (!tlsContext.optimizing)
        return 0;
    if (FWvmSafe.value || !tlsContext.favorSpeed || (func->flags & 0x4000000) || (func->flags2 & 0x60100)
        || (func->flags & 0xa81800) || (func->flags_5c & 1) || tlsContext.profileMode == 1
        || (func->flags2 & 0x2000000))
        return 0;
    return 1;
}

static __forceinline CContext *Registers() { CContext *state = &tlsContext; __assume(state != 0); return state; }
static __forceinline int IndexOf(tagSYM *reg) { __assume(reg != 0); return reg->index_int; }
// Reads a field that was tested just before once more: the original loads these twice.
static __forceinline int Again(int &field) { _ReadWriteBarrier(); return field; }
static __forceinline void Use(int reg) { tlsContext.registers[reg].flags |= 0x10; }

// @ 0x1006c4c0 forced 0,1,2,3,4,7,8,9,10,11,12,13,14,30,31,15,16,18,19,20,21,22,23,24,25,26,27,28,32,33,29,36,37,38,46,47,48,49,50,51,52,53,54,55,69,70,40,41,43,44,56,57,39,58,59,60,61,62,63,64,68,71,72,73,74,75,76,42,34,35,17,5,6,66,67,45,65/77,78,79,80,81,82,83,84; speed off; shrinkwrap off; spill k0x595; reg _count$1 ebx; prio _count$1 first; counts entry=1000 L11#1=1/0 L28#1=1/0 L39#1=1/0 L73#1=1/0 L17#1=1/99 L17#2=99/1 L41#1=9/1 L45#1=9/1 L51#1=9/1 L53#1=9/1 L60#1=9/1 L67#1=9/1 L99#1=1/99 L99#2=99/1 L3#1=1/9 L5#1=1/9 L5#2=1/9 L8#1=1/9 @259=1 @260=99 fill; cjoin _size$11349 _index$1$11719; csplit _c$11358; csplit _d$11359; swap 394
void __fastcall MdmCalculateFrameInfo(tagFUNC *func)
{
    int saved = 0;
    if (MdmRegArgInfoUpdate(func))
        MdmRecalcArgSizeAndRegUsage(func);
    if (((ArgInfo *)func->regions_2c) && ((ArgInfo *)func->regions_2c)->regs) {
        unsigned long *regs = ((ArgInfo *)func->regions_2c)->regs;
        MdmRegArgInfoClear();
        for (int i = 0; regs[i]; i++)
            Registers()->registers[regs[i]].flags |= 0x10;
    }
    if (tlsContext.profileMode == 1 && !(((FuncSymbol *)func->symbol)->flags & 0x800)) {
        Use(12);
        Use(11);
        Use(13);
        func->argSize = func->argSize < 0x20 ? 0x20 : func->argSize;
    }
    if (tlsContext.rtcStackVerify || RTC_GZFlag.value) {
        Use(2);
        Use(1);
        Use(8);
        if (((int &)tlsContext.frameDescriptors) || tlsContext.tls_e0e8[1]) {
            tagFUNC *current = tlsContext.func;
            int size = 0x20;
            if (current->argSize >= 0x20)
                size = Again(current->argSize);
            current->argSize = size;
        }
        if (tlsContext.resultReg == 0x70) {
            tlsContext.tls_116a4 = func->argSize;
            func->argSize += 0x20;
        } else if (MscGetCorrespondingXMMRegister(&tlsContext.registers[Again(tlsContext.resultReg)], 1)->index_int == 0x90) {
            tlsContext.tls_116a4 = func->argSize;
            func->argSize += 0x10;
        }
    }
    Use(func->reg7c->index_int);
    Use(func->reg74->index_int);
    Use(func->reg78->index_int);
    if (func->flags2 & 0x4000000)
        Use(6);
    if (func->flags & 0x80000) {
        Use(func->base->index_int);
        Use(func->secondBase->index_int);
    }
    if (tlsContext.optimizing && !FWvmSafe.value && !tlsContext.tls_116b8 && !(func->flags & 0x80000))
        MdmAdjustRegParams(func);

    Tuple *t = ((BlockList *)func->blocks)->first->tuples->next;
    while (t && t->kind != 0x16)
        t = t->next;
    while (t->opcode != 0x595 && Again(t->opcode) != 0x596)
        t = t->next;
    if (MdmCanShrinkWrap(func))
        MscShrinkWrap(func, t);
    else
        func->shrinkWrap = 0;

    for (unsigned i = 320; i <= 335; i++) {
        if ((RegAttrib[i] & 3) == 1) {
            if (tlsContext.registers[MscGetCorrespondingXMMRegister(&tlsContext.registers[i], 1)->index_int].flags & 0x10)
                saved += 0x10;
        }
    }

    int count = 0;

    if (tlsContext.optimizing && !FWvmSafe.value && !(func->flags & 0x80000) &&!(((FuncSymbol *)func->symbol)->field_20 & 0x40)) {
        int index = 0;
        Tuple *param = Tuple::FindNext(((BlockList *)func->blocks)->first->tuples, 0x17)->parameters;
        count = 0;
        while (param) {
            if (!(tlsContext.tls_116b8 && index < func->paramCount)
                && !(index < 4 - func->field_94 && MdmUsesOneParamHomeLocation(func, param->sym, index)))
                func->homes[count++] = (unsigned char)index;
            index++;
            if (index == 4)
                break;
            param = param->next;
        }
        for (; index < 4; index++)
            func->homes[count++] = (unsigned char)index;
        if (count > 0) {
            int size; unsigned long best = MdmEstimateFrameInfo(func, count, saved, &size, 0, 0, 0) + size;
            for (int n = count - 1; n >= 0; n--) {
                if (MdmEstimateFrameInfo(func, n, saved, &size, 0, 0, 0) + size <= best)
                    count = n;
            }
        }
    }

    {
    int a, b;
    long c, d;
    func->homeCount = (unsigned char)count;
    int frameSize = MdmEstimateFrameInfo(func, count, saved, &a, &b, &c, &d);
    func->field_a2 = (unsigned char)b;
    func->argSize = c;
    func->frameOffset_b8 = d;
    if ((func->flags & 0x1000) || (func->flags2 & 0x100))
        LoPatchAlloca(func);
    func->frameSize_int = frameSize;
    func->frameBytes = a;
    if (((ArgInfo *)func->regions_2c) && ((ArgInfo *)func->regions_2c)->regs)
        MdmRegArgInfoSave(((ArgInfo *)func->regions_2c)->regs);
    }
}

// Not in the original: second callers, without which the link would inline these two.
int CallBoth(tagFUNC *func) { return MdmRegArgInfoUpdate(func) + MdmCanShrinkWrap(func); }
