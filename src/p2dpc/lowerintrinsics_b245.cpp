// build: ltcg
// Calls of intrinsics: memory operations, reads of tiles and identifiers, and the functions that the
// prologue of the shader defines under the name of the intrinsic.
#include <vector>
#include "pool.h"
#include "symbol.h"
#include "tuple.h"
#pragma pack(push, 1)
struct CONSTANT {
    char field_0[0xe];
    const char *characters;              // 0xe
};
struct CONSTANTREF {
    char field_0[4];
    CONSTANT *constant;                  // 0x4
};
struct INITIALIZER {
    char field_0[0x37];
    CONSTANTREF *value;                  // 0x37
};
#pragma pack(pop)
extern TupleType g_103fa598;             // the type of an unsigned
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleVector;
template<> void TupleVector::push_back(Tuple *const &);
struct EmissionInfo {
    char field_0[0x7c];
    TupleVector *lines;                  // 0x7c
};
enum BASE_TYPE_ID_TYPE { BT_INVALID, BT_1 };
#include "intrinfo.h"

static __forceinline unsigned IsSymbol(const Tuple *t)
{
    return (1u << t->kind) & 6;
}

// The mask in a local keeps the full-width `and eax, 6` (docs/codegen.md).
static __forceinline unsigned SymbolMask(const Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    if (mask)
        return mask;
    return 0;
}

static __forceinline bool IsDouble(const Tuple *t)
{
    return t->type.bits == 0x5008;
}

__declspec(noinline) int sub_102348f0(unsigned short op)
{
    return (Intrin_attrs[op].flags & 0xf) == 0xa || (Intrin_attrs[op].flags & 0xf) == 0xb;
}
__declspec(noinline) int sub_102349c0(unsigned short op)
{
    return op == 0x97b || (Intrin_attrs[op].flags & 0xf) == 0xb;
}

class DPCCodeEmitter {
protected:
    class TextBuffer {
        char field_0[0xc0];
    public:
        template<class T> void Append(T);
        void AppendStringLiteral(const char *);
        void NewLine();
        void Format(const char *, ...);
    };
    char field_0[0xc];
    Tuple *current;                      // 0xc
    int field_10;
    EmissionInfo *info;                  // 0x14
    TextBuffer text;                     // 0x18
    char field_d8[0x10];
    int usesClasses;                     // 0xe8
    template<int Op> void GenMemoryOp(Tuple *, unsigned, unsigned, BASE_TYPE_ID_TYPE, unsigned);
    void GenDefaultPrimType();
    void GenReinterpreter(Tuple *);
    void GenVarDecl(Tuple *, int);
    void GenVarUse(Tuple *, int, int, int);
    void GenDoubleUse(Tuple *, int);
    void GenDoubleAssignRhs(Tuple *);
    int GenAssignmentOperator(Tuple *);
    void GenIntrinArgs(Tuple *, int);
    void GenConstBufferRead(Tuple *);
    void GenGetPhysicalId(Tuple *);
    void LowerIntrinsics(int, Tuple *);
    __forceinline void EndLine() {
        info->lines->push_back(current);
        text.NewLine();
    }
};

// @ 0x10234c90 forced conv ??$GenMemoryOp@$01@DPCCodeEmitter@@IAEXPAVTuple@@IIW4BASE_TYPE_ID_TYPE@@I@Z dead=2,3,4,5; conv ??$GenMemoryOp@$02@DPCCodeEmitter@@IAEXPAVTuple@@IIW4BASE_TYPE_ID_TYPE@@I@Z dead=2,3,4,5; conv ?GenIntrinArgs@DPCCodeEmitter@@IAEXPAVTuple@@H@Z dead=2; prio _source$1 first; reg _source$1 esi; reg _this$1 ebx; spill _number$1; frame align pad; slot _arg$1$40722 -4; slot _number$1$40723 8
void DPCCodeEmitter::LowerIntrinsics(int declare, Tuple *t)
{
    unsigned short id = t->intrinNum;
    switch (id) {
    case 0x950:
        GenConstBufferRead(t);
        return;
    case 0x951:
        GenGetPhysicalId(t);
        return;
    }
    Tuple *dst = t->dst;
    if (dst && declare)
        GenVarDecl(dst, 0);
    switch (id) {
    case 0x96d: case 0x96e: case 0x96f: case 0x970: case 0x971: case 0x972:
    case 0xb7e: case 0xb7f: case 0xb80: case 0xb81:
        GenMemoryOp<2>(t, 0, 0, BT_INVALID, 0);
        break;
    case 0x96c: case 0x982: case 0x98e: case 0x9b9: case 0x9c1: case 0x9c7: case 0x9d1: case 0x9d8:
    case 0xa00: case 0xa08: case 0xa0e: case 0xa18: case 0xa1f:
        GenMemoryOp<3>(t, 0, 0, BT_INVALID, 0);
        break;
    case 0xb7c:
        GenMemoryOp<4>(t, 1, 1, BT_INVALID, 1);
        break;
    case 0xb7d:
        GenMemoryOp<5>(t, 1, 1, BT_INVALID, 1);
        break;
    case 0xb8a:
        return;
    case 0x964: case 0x985: {
        text.Append((char *)"{");
        EndLine();
        int number = 0;
        for (Tuple *arg = t->src->next; arg; arg = arg->next, ++number) {
            if (SymbolMask(arg) && IsDouble(arg)) {
                text.Format("double src%d", number);
                text.Append((char *)"=");
                GenDoubleAssignRhs(arg);
                EndLine();
            }
        }
        text.Append((char *)Intrin_attrs[id].name);
        text.Append((char *)"(\"");
        text.AppendStringLiteral(((INITIALIZER *)t->src->sym->definition->src->sym->symbol)->value->constant->characters);
        text.Append((char *)"\"");
        int place = 0;
        for (Tuple *value = t->src->next; value; ++place, value = value->next) {
            text.Append((char *)", ");
            if (IsSymbol(value) && IsDouble(value))
                text.Format("src%d", place);
            else
                GenVarUse(value, 1, 0, 0);
        }
        text.Append((char *)");");
        EndLine();
        text.Append((char *)"}");
        EndLine();
        break;
    }
    case 0x973: case 0x974: case 0x975:
        text.Append((char *)"{");
        GenDefaultPrimType();
        text.Append((char *)"_tmp_ret");
        text.Append((char *)"=");
        text.Append((char *)Intrin_attrs[id].name);
        GenIntrinArgs(t, 0);
        text.Append((char *)";");
        GenVarUse(dst, 0, 0, 0);
        text.Append((char *)"=");
        GenReinterpreter(dst);
        text.Append((char *)"(_tmp_ret); }");
        EndLine();
        break;
    default: {
        int wrapped = sub_102349c0(id);
        int isDouble = 0;
        int close = 0;
        if (wrapped) {
            text.Append((char *)"{");
            isDouble = IsDouble(dst);
            int index = 0;
            for (Tuple *source = t->src; source; source = source->next, ++index) {
                if (SymbolMask(source) && IsDouble(source)) {
                    text.Format("double src%d", index);
                    text.Append((char *)"=");
                    GenDoubleAssignRhs(source);
                    EndLine();
                }
            }
        }
        if (dst && dst->kind != 0xb) {
            if (isDouble) {
                text.Append((char *)"double dst");
                text.Append((char *)"=");
            } else {
                GenVarUse(dst, 0, 0, 0);
                close = GenAssignmentOperator(dst);
            }
        }
        if (sub_102348f0(id)) {
            text.Append((char *)"__dpc_");
            text.Append((char *)Intrin_attrs[id].name);
        } else
            text.Append((char *)Intrin_attrs[id].name);
        GenIntrinArgs(t, 0);
        if (isDouble) {
            text.Append((char *)";");
            text.Append((char *)"asuint(");
            text.Append((char *)"dst, ");
            GenDoubleUse(dst, 1);
            text.Append((char *)", ");
            GenDoubleUse(dst, 0);
            text.Append((char *)");");
        } else {
            if (close)
                text.Append((char *)")");
            text.Append((char *)";");
        }
        if (wrapped)
            text.Append((char *)"}");
        break;
    }
    }
    EndLine();
}
