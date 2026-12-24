// build: ltcg /Zc:wchar_t-
#include <string.h>
#pragma intrinsic(strlen)
struct tagSYMBOL {
    char field_0[0x30];
    unsigned flags;
};
struct tagSYM {
    void *field_0;
    tagSYMBOL *symbol;
    char field_8[4];
    tagSYM *base;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[0x24 - 0xd];
    tagSYM *sym;
};
class DebugInfoClasses {
public:
    struct DebugSSymbols { static char *GetLocalStaticSymName(tagSYMBOL *); };
};
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned long, const char *, int,
                                                                   unsigned short *, int);
template<int Pool, class T> T *AllocateArray(unsigned);
unsigned short *GetDPCallSiteInfoStr();
void __cdecl error(int, ...);

// Its body (matched in analyze.cpp) shows the link that it leaves ecx alone.
extern "C" __declspec(noinline) int sub_102348a0(tagSYM *s)
{
    tagSYMBOL *symbol = s->base->symbol;
    if (symbol)
        return symbol->flags & 0x10000000;
    return 0;
}

// Reports an operand that is a static variable, which DPC code may not use.
// @ 0x1022c1f0 forced shrinkwrap off
extern "C" void sub_1022c1f0(Tuple *operand)
{
    if (operand && (operand->kind == 2 || operand->kind == 3) && sub_102348a0(operand->sym)) {
        char *name = DebugInfoClasses::DebugSSymbols::GetLocalStaticSymName(operand->sym->symbol);
        int length = strlen(name) + 1;
        unsigned short *wide = AllocateArray<8, unsigned short>(length);
        MultiByteToWideChar(65001, 0, name, length, wide, length);
        error(0x640, wide, GetDPCallSiteInfoStr());
    }
}
