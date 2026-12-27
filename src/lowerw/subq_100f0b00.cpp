// build: /Zc:wchar_t-
// Replacing the intrinsics that managed code has no instruction for: most become calls of the runtime or of the methods
// of System.Math and System.Threading.Interlocked, a few are rewritten into other instructions in place (lowerw.obj).
#include "accessors.h"

enum tagMEMPOOL { FunctionPool = 0 };
enum CorElementType { ELEMENT_TYPE_I4 = 8 };
struct tagFUNC;
struct tagCORSIG;
struct tagSYMBOL;
struct tagSYM;

class TupleType {
public:
    unsigned bits;                          // bits 0..11: the size, 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

enum { TUPLE_IS_INSTR = 1 };                // Tuple::flags

class Tuple {
public:
    typedef void Insert(Tuple *where, Tuple *t);

    void *vtable;
    Tuple *next;                            // 0x04
    unsigned long opcode;                   // 0x08
    unsigned char kind;                     // 0x0c
    unsigned char flags;                    // 0x0d
    char field_e[2];
    TupleType type;                         // 0x10
    char field_14[4];
    Tuple *prev;                            // 0x18
    unsigned operandFlags;                  // 0x1c; 0x80: only a part of the value is used
    char field_20[4];
    tagSYM *sym;                            // 0x24
    char field_28[8];
    Tuple *src, *dst;                       // 0x30
    char field_38[4];
    tagSYMBOL *function;                    // 0x3c
    char field_40[8];
    unsigned short intrinNum;               // 0x48

    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *FindUse(Tuple *, Tuple **);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *dst, Tuple *src, Tuple *size, Insert *, Tuple *where);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *src, Insert *, Tuple *where);
    static void Remove(Tuple *, int);
    static void RemoveDst(Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static Tuple *ReplaceDst(Tuple *, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceDstMemOpt(Tuple *, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceSrc(Tuple *, Tuple *old, Tuple *leaf);
    static Tuple *ReplaceSrcMemOpt(Tuple *, Tuple *old, Tuple *leaf);
    static Tuple *UnlinkDst(Tuple *, Tuple *);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
};

struct tagSYM {
    TupleType type;                         // 0x00
    tagSYMBOL *symbol;                      // 0x04
    unsigned char storage;                  // 0x08
    char field_9[3];
    tagSYM *base, *nextEquiv;               // 0x0c
    char field_14[4];
    Tuple *definition;                      // 0x18
};

// The mask of the test survives as the result (docs/codegen.md).
static __forceinline int LeafKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned short SizeOf(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

extern TupleType g_103fa118, g_103fa10c;        // integers
__declspec(noreturn) void assert(const unsigned short *, int);
void SymSetSyDef(tagSYM *, Tuple *);
void WvmPromoteStructTemp(Tuple *, tagCORSIG *);
Tuple *WvmChangeIntrinToCall(Tuple *, unsigned char);
Tuple *WvmChangeToInterlocked(Tuple *, const unsigned short *name, int count, CorElementType);
Tuple *WvmChangeToSystemMath(Tuple *, const unsigned short *name, int count, int isDouble, int size, char *type);
Tuple *WvmGenerateRotate(Tuple *value, Tuple *count, Tuple *where, int right);
void WvmReplaceIntrinsic(Tuple *, Tuple *);
void WvmLowerSrcToTmp(Tuple *, Tuple *);
tagCORSIG *WvmGetTypeSigIntrinsic(Tuple *, int);
unsigned long MapOpcode(unsigned long);

CHECKED_READ(kind)

// The original reads these members again.
static __forceinline unsigned char ReadKindAgain(Tuple *t)
{
    return *(unsigned char volatile *)&t->kind;
}

static __forceinline tagSYM *ReadSymAgain(Tuple *t)
{
    return *(tagSYM *volatile *)&t->sym;
}

// `instr` is now the instruction that sets the symbol.
static __forceinline void SetDefinition(tagSYM *sym, Tuple *instr)
{
    if (sym->base->nextEquiv == 0)
        sym->definition = instr;
    else
        SymSetSyDef(sym, instr);
}

static __forceinline bool IsStruct(TupleType type)
{
    unsigned base = type.bits & 0x1f000;
    __assume(base <= 0x1f000);
    return base == 0x7000;
}

// @ 0x100f0b00 forced 0,1,11,12,45,46,163,21,22,2,3,4,5,6,7,8,9,10,60,61,62,67,118,69,63,64,65,13,14,15,16,17,18,70,81,72,82,83,162~,19,20,38,157,119,68,47,48,86,87,115,116,117,165,95,96,184,185,186,39,57,58,59,23,24,25,90,109,79,108,120/91,92,141,142,143,169,154,170,178,155,156,147,148,149,171,172,173,181,182,183,26,99,100,101,27,129,125,126,127,130,128,144,131,132,145,146,133,134,135,136,137,138,139,140,49,50,51,52,53,54,55,56,98,187,124,66,40,41,42,43,44,35,36,37~,188,28,29,30,31,32,33,34,73,74,75,76,77,78,89,80,107,189,190,71,93,84,85,97,150,151,152,174,175,166,167,179,168,180,88,112,113,114,164,94,153,102,103,104,110,158,159,160,176,177,111,105,106,121,122,161,123; frame align on; counts entry=1000000 fill L137#1=9/1 L168#1=9/1 v@1=2:10,4:10,6:10,8:10,10:10,12:10,14:10,16:10,18:10,20:10,22:10,24:10,26:10,28:10,30:10,32:10,34:10,36:10,38:10,40:10,42:10,44:10,46:10,48:10,50:10,52:10,54:10,56:10,58:10,60:10,62:10,64:10,66:10,68:10,70:10,72:10,74:10,76:10,78:10,80:10,82:10,84:10,86:10,88:10,90:10,92:10,94:10,96:10,98:10,100:10,102:10,104:10,106:10,108:10,110:10,112:10,114:10,116:10,118:10,120:10,122:10,124:10,126:10,128:10,130:10,132:10,134:10,136:10,138:10,140:10,142:10,144:10,146:10,148:10,150:3000,152:10,154:10,156:500,158:10,160:10,162:10,164:10,166:10,168:10,170:10,172:10,174:10,176:10,178:10,180:10,182:10,183:50,184:10,186:10,188:10,190:10,192:10,194:10,195:50,196:10,198:10,200:10,202:10,204:10,206:10,208:10,210:10,212:10,214:10,216:10,218:10,220:10,222:10,224:10,226:10,228:10,230:100,232:100,234:10,236:10,238:10,240:10,242:10,244:10,246:10,248:10,250:10,252:10,254:100,256:10,258:10; speed off; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?WvmChangeToInterlocked@@YIPAVTuple@@PAV1@PBGHW4CorElementType@@@Z dead=3; conv ?WvmChangeIntrinToCall@@YIPAVTuple@@PAV1@E@Z dead=1; slot _mask$3070 -12; slot _def$1$3152 -4; reg _type$1 ecx; reg _target$1 ecx; reg _variable$1 edx; reg t1488 ecx; spill _reader$1; reg _source$1 eax; reg _stored$1 edx; reg t1435 eax
Tuple *WvmExpandIntrin(tagFUNC *, Tuple *t)
{
    Tuple *result = 0;
    switch (t->intrinNum) {
    case 0xf:
        result = WvmChangeToSystemMath(t, L"Abs", 1, 0, 4, "int32");
        break;
    case 0x32f:
        result = WvmChangeToSystemMath(t, L"Abs", 1, 0, 8, "int64");
        break;
    case 0x11:
        result = WvmChangeToSystemMath(t, L"Abs", 1, 1, 8, "float64");
        break;
    case 0x5d:
        result = WvmChangeToSystemMath(t, L"Sqrt", 1, 1, 8, 0);
        break;
    case 0xae:
        result = WvmChangeToSystemMath(t, L"Pow", 2, 1, 8, 0);
        break;
    case 0x69:
        result = WvmChangeToSystemMath(t, L"Log10", 1, 1, 8, 0);
        break;
    case 0x61:
        result = WvmChangeToSystemMath(t, L"Exp", 1, 1, 8, 0);
        break;
    case 0xc4:
        result = WvmChangeToSystemMath(t, L"Floor", 1, 1, 8, 0);
        break;
    case 0xc3:
        result = WvmChangeToSystemMath(t, L"Ceiling", 1, 1, 8, 0);
        break;
    case 0x65:
        result = WvmChangeToSystemMath(t, L"Log", 1, 1, 8, 0);
        break;
    case 0x6f:
        result = WvmChangeToSystemMath(t, L"Cos", 1, 1, 8, 0);
        break;
    case 0x6b:
        result = WvmChangeToSystemMath(t, L"Sin", 1, 1, 8, 0);
        break;
    case 0x73:
        result = WvmChangeToSystemMath(t, L"Tan", 1, 1, 8, 0);
        break;
    case 0x81:
        result = WvmChangeToSystemMath(t, L"Acos", 1, 1, 8, 0);
        break;
    case 0x7f:
        result = WvmChangeToSystemMath(t, L"Asin", 1, 1, 8, 0);
        break;
    case 0x83:
        result = WvmChangeToSystemMath(t, L"Atan", 1, 1, 8, 0);
        break;
    case 0x85:
        result = WvmChangeToSystemMath(t, L"Atan2", 2, 1, 8, 0);
        break;

    case 0xe2: case 0x11b:
        result = WvmChangeToInterlocked(t, L"Increment", 1, ELEMENT_TYPE_I4);
        break;
    case 0xe3: case 0x11c:
        result = WvmChangeToInterlocked(t, L"Decrement", 1, ELEMENT_TYPE_I4);
        break;
    case 0xe4: case 0x11d:
        result = WvmChangeToInterlocked(t, L"Exchange", 2, ELEMENT_TYPE_I4);
        break;
    case 0x13f:
        result = WvmChangeToInterlocked(t, L"CompareExchange", 3, ELEMENT_TYPE_I4);
        break;

    case 0x9f: case 0xa1: case 0x32d: case 0x5f7: case 0x5f8:
        result = WvmGenerateRotate(t->src, t->src->next, t, 0);
        WvmReplaceIntrinsic(t, result);
        break;
    case 0xa0: case 0xa2: case 0x32e: case 0x5f5: case 0x5f6:
        result = WvmGenerateRotate(t->src, t->src->next, t, 1);
        WvmReplaceIntrinsic(t, result);
        break;

    case 0x96: case 0x97: case 0xac: case 0xad: {           // the value stored is wanted: read it from a temporary
        if (t->dst == 0 || Read_kind(t->dst) == 0xb) {
            result = t;
            break;
        }
        Tuple *load = t->src->sym->definition;
        WvmLowerSrcToTmp(load, load->src);
        Tuple *dst = t->dst;
        result = Tuple::MakeUnary(0x510, g_103fa118, dst, Tuple::Copy(load->src, FunctionPool), Tuple::InsertAfter, t);
        Tuple::RemoveDst(t, t->dst);
        Tuple *made = result->dst;
        if (LeafKindMask(made) && made->sym->definition != 0) {
            if (made->sym->base->nextEquiv == 0)
                ReadSymAgain(made)->definition = result;
            else
                SymSetSyDef(ReadSymAgain(made), result);
        }
        if (result->dst->next != 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\lowerw.c", 0xa38);
        break;
    }

    case 0xaa: {                                            // the last two arguments are not passed on
        Tuple *arg = t->src->next->next->next;
        if (arg != 0 && (1 << arg->kind & 6) && arg->sym->definition != 0) {
            Tuple::Remove(arg->sym->definition, 1);
            Tuple *last = arg->next;
            Tuple::RemoveSrc(t, arg);
            if (last != 0 && (1 << last->kind & 6) && last->sym->definition != 0) {
                Tuple::Remove(last->sym->definition, 1);
                Tuple::RemoveSrc(t, last);
            }
        }
        result = WvmChangeIntrinToCall(t, 0);
        break;
    }

    // Three groups with the same body: as one list the switch is split at other values than the original's.
    case 0x10: case 0x17: case 0x60: case 0x64: case 0x68: case 0x6a: case 0x6e: case 0x72: case 0x7e: case 0x80:
    case 0x82: case 0x84:
        result = WvmChangeIntrinToCall(t, 0);
        break;

    case 0x87: case 0x89: case 0x8b: case 0xa3: case 0xa5: case 0xa7: case 0xa9: case 0xaf: case 0xe1: case 0xe7:
    case 0x34b: case 0x34d: case 0x34f: case 0x35b: case 0x3fa: case 0x3fc:
        result = WvmChangeIntrinToCall(t, 0);
        break;

    case 0x86: case 0x88: case 0x8a: case 0xa4: case 0xa6: case 0xa8: case 0xb0: case 0xe0: case 0xe6: case 0xe8:
    case 0x150: case 0x34c: case 0x34e: case 0x3f9: case 0x3fb:
        result = WvmChangeIntrinToCall(t, 0);
        break;

    case 0x17a: case 0x17c: case 0x21b: case 0x21d: {
        Tuple *leaf = t->dst;
        if (leaf != 0) {
            if (LeafKindMask(leaf) && leaf->sym->definition != 0) {
                Tuple *operand;
                Tuple *use = Tuple::FindUse(t, &operand);
                if (use->opcode == 0x510 || use->opcode == 0x525)
                    leaf = use->dst;
            }
            if ((1 << leaf->kind & 6) && leaf->sym->storage == 3 && leaf->sym->definition == 0)
                WvmPromoteStructTemp(leaf, WvmGetTypeSigIntrinsic(t, 0));
        }
        result = t;
        break;
    }

    case 0x18: case 0xd8: case 0xdc: case 0xdd: case 0xe9: case 0xea: case 0xeb: case 0xec: case 0xed: case 0x17b:
    case 0x17e: case 0x21a: case 0x21c: case 0x21e: case 0x21f: case 0x221: case 0x340: case 0x535: case 0x608:
    case 0x610: case 0x689: case 0x6b0: case 0xb97: case 0xba0: case 0xba6: case 0xba7: case 0xba8: case 0xba9:
    case 0xbaa: case 0xbb0: case 0xbb1: case 0xbb5:
        result = t;
        break;

    case 0x218: case 0x219: case 0x5f9:
        Tuple::Remove(t, 1);
        break;

    case 0xba5: {                                           // the address of a variable argument
        Tuple *operand = 0;
        Tuple *use = Tuple::FindUse(t, &operand);
        if (!(operand->operandFlags & 0x80) || use->opcode == 0x525) {
            if (!IsStruct(use->type))
                t->intrinNum = 0xba6;
        }
        Tuple *value = t->src->next->sym->definition->src;
        if (!IsStruct(use->type)) {
            TupleType type = value->sym->type;
            if ((type.BaseType() == 6 || type.BaseType() == 7) && operand->type.bits != type.bits)
                t->intrinNum = 0xba6;
        }
        result = t;
        break;
    }

    case 0xbab:
        if (t->dst != 0 && !((1 << t->dst->kind & 6) && t->dst->sym->definition != 0))
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\lowerw.c", 0x9b7);
        result = t;
        break;

    case 0xbac: case 0xbad: {                               // gives the variable a register whose definition is known
        Tuple *def = t->src->sym->definition;
        Tuple *read = def->src;
        if (!(LeafKindMask(read) && read->sym->definition != 0)) {
            tagSYM *variable = read->sym;
            Tuple *store;
            for (store = def->prev; store != 0; store = store->prev) {
                if (store->flags & TUPLE_IS_INSTR) {
                    Tuple *target = store->dst;
                    if (target != 0 && target->kind == 2 && target->sym == variable)
                        break;
                }
            }
            Tuple *reg = Tuple::MakeTmpReg(def->type);
            reg->sym->definition = store;
            Tuple::ReplaceDst(store, store->dst, reg);
            Tuple::ReplaceSrc(def, def->src, reg);
        }
        result = t;
        break;
    }

    case 0x5fd: case 0xbb2: {                               // the last argument is the address of the function
        Tuple *arg = t->src;
        while (arg->next != 0 && arg->next->kind != 0xb)
            arg = arg->next;
        tagSYMBOL *function = arg->sym->definition->src->sym->symbol;
        Tuple::UnlinkSrc(t, arg);
        Tuple::Remove(arg->sym->definition, 1);
        result = WvmChangeIntrinToCall(t, 0);
        result->function = function;
        break;
    }

    case 0xbb3: {                                           // reads what the address in the source stands for
        Tuple *dst = t->dst;
        if (dst == 0 || ReadKindAgain(dst) == 0xb)
            break;
        Tuple *stored = t->src->sym->definition->src;
        if (LeafKindMask(dst) && dst->sym->definition != 0) {
            Tuple *source;
            Tuple *reader = Tuple::FindUse(t, &source);
            if ((source->operandFlags & 0x80) && stored->kind == 3) {
                Tuple::UnlinkDst(t, dst);
                Tuple *copy = Tuple::MakeUnary(0x510, dst->type, dst, stored, Tuple::InsertBefore, t);
                SetDefinition(dst->sym, copy);
            } else {
                Tuple::ReplaceSrcMemOpt(reader, source, stored);
            }
        } else if (dst->type.BaseType() == 6 || dst->type.BaseType() == 7) {
            Tuple *size = Tuple::MakeIntConst(g_103fa10c, SizeOf(dst->type));
            Tuple::MakeMbUnary(0x525, dst->type, dst, stored, size, Tuple::InsertBefore, t);
        } else {
            Tuple::MakeUnary(0x510, dst->type, dst, stored, Tuple::InsertBefore, t);
        }
        Tuple::Remove(t->src->sym->definition, 1);
        Tuple::Remove(t, 1);
        break;
    }

    case 0xbb4: {                                           // writes to it
        Tuple *store = t->src->next->sym->definition;
        Tuple *load = t->src->sym->definition;
        Tuple::ReplaceDstMemOpt(store, store->dst, load->src);
        Tuple::Remove(load, 1);
        Tuple::Remove(t, 1);
        store->opcode = MapOpcode(store->opcode == 0x524 ? 0x525 : 0x510);
        break;
    }

    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\lowerw.c", 0xbbe);
    }
    return result;
}
