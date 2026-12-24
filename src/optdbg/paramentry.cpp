// build: ltcg
// CDbgInfoGenerator::AddDefRangeForParamAtEntry (optdbg.obj): the def range that covers a parameter at the
// function's entry, in its register or in its frame slot. GetDbgSymbol's matched body is here so that the
// whole-program link sees that it does not read `this`.
struct tagSYMBOL {
    char field_0[0x18];
    int offset;
    char field_1c[0x10];
    unsigned long typeIndex;
    char field_30[4];
    unsigned char storage;
    char field_35[10];
    unsigned char field_3f;
};
namespace OptDbg { struct SymDefRangeInfo; }
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    char field_8[0x18];
    int reg;                    // +0x20, index into the CodeView register map
    char field_24[0x1c];
    OptDbg::SymDefRangeInfo *info;
};
struct tagFUNC {
    tagSYMBOL *symbol;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;         // +0x0c
    char field_d[0x1b];
    tagSYM *reg;                // +0x28
};
struct CV_LVARFLAGS {
    unsigned short fIsParam : 1;
    unsigned short rest : 15;
};
enum SYM_ENUM_e { S_DEFRANGE_REGISTER = 0x1141, S_DEFRANGE_FRAMEPOINTER_REL_FULL_SCOPE = 0x1145 };
extern const unsigned short g_10022368[];      // compiler register number -> CodeView register
template<int Pool, class T, class A1, class A2, class A3> T *__fastcall Allocate(A1 &&a1, A2 &&a2, A3 &&a3);
char *__fastcall und_name_aux(tagSYMBOL *, int, int);

namespace OptDbg {
enum RangeAttrib { RANGE_ATTRIB_0 = 0, RANGE_ATTRIB_MAYBE_AVAILABLE = 1 };
struct SymDefRangeInfo {
    void AddReachingNameRanges(SYM_ENUM_e, unsigned, unsigned, tagSYMBOL *, unsigned, unsigned, RangeAttrib);
};
class CDbgInfoGenerator {
public:
    static tagSYM *__fastcall GetNormalizedSym(Tuple *tuple);
    void AddDefRangeForParamAtEntry(Tuple *param);
protected:
    SymDefRangeInfo *GetDbgSymbol(tagSYM *sym);
    void *vtable;
    char field_4[0x10];
public:
    tagFUNC *func;              // +0x14
};

static __forceinline SymDefRangeInfo *Make(tagSYMBOL *symbol)
{
    unsigned long type = symbol->typeIndex;
    CV_LVARFLAGS flags = { symbol->storage == 1 && (symbol->field_3f & 0xe) == 6 };
    const char *name = und_name_aux(symbol, 0, 1);
    return Allocate<8, SymDefRangeInfo>(name, type, flags);
}

// (also written as 0x101dcbf0 in src/optdbg/getdbgsymbol.cpp, exact there; that one counts)
__declspec(noinline)
SymDefRangeInfo *CDbgInfoGenerator::GetDbgSymbol(tagSYM *sym)
{
    SymDefRangeInfo *info = sym->info;
    if (!info) {
        tagSYMBOL *symbol = sym->symbol;
        info = Make(symbol);
        sym->info = info;
    }
    return info;
}

// @ 0x101dae80 open 90% frame: with frame align pad+callee the pad push of the prologue is right; left are the push/pop of ecx around the GetDbgSymbol call, probably the alignment the link keeps at calls to a function that is padded itself, which no force line gives, and eax and ecx swapped for the pushed values
void CDbgInfoGenerator::AddDefRangeForParamAtEntry(Tuple *param)
{
    tagSYM *sym;
    switch (param->kind) {
    case 1:                     // in a register
        sym = GetNormalizedSym(param);
        if (sym)
            GetDbgSymbol(sym)->AddReachingNameRanges(S_DEFRANGE_REGISTER, g_10022368[param->reg->reg],
                0, func->symbol, 0, 1, RANGE_ATTRIB_MAYBE_AVAILABLE);
        break;
    default:                    // in its frame slot
        sym = GetNormalizedSym(param);
        if (sym)
            GetDbgSymbol(sym)->AddReachingNameRanges(S_DEFRANGE_FRAMEPOINTER_REL_FULL_SCOPE, 0x14f,
                sym->symbol->offset, func->symbol, 0, 1, RANGE_ATTRIB_MAYBE_AVAILABLE);
        break;
    }
}

} // namespace OptDbg
