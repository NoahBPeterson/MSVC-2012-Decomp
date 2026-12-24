// build: ltcg
// mdmisc.obj: MdmCalculateFrameInfo works out the frame a function needs and writes it into the function.
//
// The bodies of MdmRegArgInfoUpdate and MdmCanShrinkWrap (matched in src/mdmisc) stand here too: the original keeps ecx
// over the calls of both.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> RTC_GZFlag;

// An entry of the register table, 0x64 bytes each.
struct tagSYM {
    char field_0[9];
    unsigned char flags;                            // 9: 0x10: the function uses this register
    char field_a[0x16];
    int index;                                      // 0x20
    char field_24[0x40];
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[0x17];
    tagSYM *sym;                                    // 0x24
    int field_28;
    Tuple *parameters;                              // 0x2c

    static Tuple *FindNext(Tuple *t, unsigned char kind);
};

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

struct tagFUNC {
    FuncSymbol *symbol;
    int field_4;
    BlockList *blocks;                              // 8
    char field_c[0x20];
    ArgInfo *args;                                  // 0x2c
    char field_30[0x2c];
    unsigned char field_5c;                         // 0x5c
    char field_5d[0x13];
    int frameSize;                                  // 0x70
    tagSYM *field_74;                               // 0x74
    tagSYM *field_78;                               // 0x78
    tagSYM *field_7c;                               // 0x7c
    tagSYM *field_80;                               // 0x80
    tagSYM *field_84;                               // 0x84
    int field_88;
    int field_8c;                                   // 0x8c
    int field_90;
    int field_94;                                   // 0x94
    char field_98[5];
    unsigned char homeCount;                        // 0x9d
    unsigned char homes[4];                         // 0x9e: parameters that keep a home location
    unsigned char field_a2;                         // 0xa2
    char field_a3;
    int argSize;                                    // 0xa4
    int field_a8;                                   // 0xa8
    Tuple *shrinkWrap;                              // 0xac
    int field_b0[2];
    int field_b8;                                   // 0xb8
    char field_bc[0x28];
    unsigned flags;                                 // 0xe4
    unsigned flags2;                                // 0xe8
};

// The compiler's thread-local state; its code points at offset 8 and counts from there.
struct ThreadState {
    char field_8[0xdcc4];
    tagFUNC *function;                              // 0xdccc
    char field_dcd0[0xc];
    int field_dcdc;                                 // 0xdcdc
    char field_dce0[0x14];
    int field_dcf4;                                 // 0xdcf4
    char field_dcf8[0x10];
    int field_dd08;                                 // 0xdd08
    char field_dd0c[0x3b8];
    int field_e0c4;                                 // 0xe0c4
    char field_e0c8[0x24];
    int field_e0ec;                                 // 0xe0ec
    char field_e0f0[0x264c];
    int field_1073c;                                // 0x1073c
    char field_10740[0xcb4];
    tagSYM *regTable;                               // 0x113f4
    char field_113f8[0x2ac];
    int field_116a4;                                // 0x116a4
    char field_116a8[0xc];
    int field_116b4;                                // 0x116b4
    int field_116b8;                                // 0x116b8
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_block;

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
    return (flags & 0x4a00000) || !(flags & 0x80000) || func->args->state == 7;
}


__declspec(noinline) int MdmCanShrinkWrap(tagFUNC *func)
{
    if (!tls_block.state.field_dcf4)
        return 0;
    if (FWvmSafe.value || !tls_block.state.field_dd08 || (func->flags & 0x4000000) || (func->flags2 & 0x60100)
        || (func->flags & 0xa81800) || (func->field_5c & 1) || tls_block.state.field_1073c == 1
        || (func->flags2 & 0x2000000))
        return 0;
    return 1;
}

static __forceinline ThreadState *Registers() { ThreadState *state = &tls_block.state; __assume(state != 0); return state; }
static __forceinline int IndexOf(tagSYM *reg) { __assume(reg != 0); return reg->index; }
// Reads a field that was tested just before once more: the original loads these twice.
static __forceinline int Again(int &field) { _ReadWriteBarrier(); return field; }
static __forceinline void Use(int reg) { tls_block.state.regTable[reg].flags |= 0x10; }

// @ 0x1006c4c0 forced 0,1,2,3,4,7,8,9,10,11,12,13,14,30,31,15,16,18,19,20,21,22,23,24,25,26,27,28,32,33,29,36,37,38,46,47,48,49,50,51,52,53,54,55,69,70,40,41,43,44,56,57,39,58,59,60,61,62,63,64,68,71,72,73,74,75,76,42,34,35,17,5,6,66,67,45,65/77,78,79,80,81,82,83,84; speed off; shrinkwrap off; spill k0x595; reg _count$1 ebx; prio _count$1 first; counts entry=1000 L11#1=1/0 L28#1=1/0 L39#1=1/0 L73#1=1/0 L17#1=1/99 L17#2=99/1 L41#1=9/1 L45#1=9/1 L51#1=9/1 L53#1=9/1 L60#1=9/1 L67#1=9/1 L99#1=1/99 L99#2=99/1 L3#1=1/9 L5#1=1/9 L5#2=1/9 L8#1=1/9 @259=1 @260=99 fill; cjoin _size$2816 _index$1$3027; csplit _c$2825; csplit _d$2826; swap 394
void __fastcall MdmCalculateFrameInfo(tagFUNC *func)
{
    int saved = 0;
    if (MdmRegArgInfoUpdate(func))
        MdmRecalcArgSizeAndRegUsage(func);
    if (func->args && func->args->regs) {
        unsigned long *regs = func->args->regs;
        MdmRegArgInfoClear();
        for (int i = 0; regs[i]; i++)
            Registers()->regTable[regs[i]].flags |= 0x10;
    }
    if (tls_block.state.field_1073c == 1 && !(func->symbol->flags & 0x800)) {
        Use(12);
        Use(11);
        Use(13);
        func->argSize = func->argSize < 0x20 ? 0x20 : func->argSize;
    }
    if (tls_block.state.field_dcdc || RTC_GZFlag.value) {
        Use(2);
        Use(1);
        Use(8);
        if (tls_block.state.field_e0c4 || tls_block.state.field_e0ec) {
            tagFUNC *current = tls_block.state.function;
            int size = 0x20;
            if (current->argSize >= 0x20)
                size = Again(current->argSize);
            current->argSize = size;
        }
        if (tls_block.state.field_116b4 == 0x70) {
            tls_block.state.field_116a4 = func->argSize;
            func->argSize += 0x20;
        } else if (MscGetCorrespondingXMMRegister(&tls_block.state.regTable[Again(tls_block.state.field_116b4)], 1)->index == 0x90) {
            tls_block.state.field_116a4 = func->argSize;
            func->argSize += 0x10;
        }
    }
    Use(func->field_7c->index);
    Use(func->field_74->index);
    Use(func->field_78->index);
    if (func->flags2 & 0x4000000)
        Use(6);
    if (func->flags & 0x80000) {
        Use(func->field_80->index);
        Use(func->field_84->index);
    }
    if (tls_block.state.field_dcf4 && !FWvmSafe.value && !tls_block.state.field_116b8 && !(func->flags & 0x80000))
        MdmAdjustRegParams(func);

    Tuple *t = func->blocks->first->tuples->next;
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
            if (tls_block.state.regTable[MscGetCorrespondingXMMRegister(&tls_block.state.regTable[i], 1)->index].flags & 0x10)
                saved += 0x10;
        }
    }

    int count = 0;

    if (tls_block.state.field_dcf4 && !FWvmSafe.value && !(func->flags & 0x80000) && !(func->symbol->field_20 & 0x40)) {
        int index = 0;
        Tuple *param = Tuple::FindNext(func->blocks->first->tuples, 0x17)->parameters;
        count = 0;
        while (param) {
            if (!(tls_block.state.field_116b8 && index < func->field_8c)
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
    func->field_b8 = d;
    if ((func->flags & 0x1000) || (func->flags2 & 0x100))
        LoPatchAlloca(func);
    func->frameSize = frameSize;
    func->field_a8 = a;
    if (func->args && func->args->regs)
        MdmRegArgInfoSave(func->args->regs);
    }
}

// Not in the original: second callers, without which the link would inline these two.
int CallBoth(tagFUNC *func) { return MdmRegArgInfoUpdate(func) + MdmCanShrinkWrap(func); }
