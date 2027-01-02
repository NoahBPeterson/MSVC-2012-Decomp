// build: ltcg /Ob1 /Zc:wchar_t-
#include "tuple.h"
#include "managed.h"
#include "context.h"

int MscHasStructParam(int, TupleType, unsigned long);
TupleType ParsePackLength(unsigned long, unsigned short, unsigned short);
__declspec(noreturn) void assert(const unsigned short *, int);
extern const TupleType g_103e7378, g_103e737c, g_103e7380, g_103e7384, g_103e7388;
extern const TupleType g_103e738c, g_103e7390, g_103e7394, g_103e7398;

// Same linked conversion as misc/formal_count.cpp: the trailing arguments are unused.
TupleType p2type(unsigned kind, unsigned long size, unsigned short, unsigned short)
{
    TupleType type = g_103e7378;
    switch (kind) {
    case 0: break;
    case 1: type.bits = 0x1000 | (size & 0xfff); break;
    case 2: type.bits = 0x2000 | (size & 0xfff); break;
    case 3: case 11: case 12:
        type.bits = (tlsContext.pointerType & 0x1f000) | (size & 0xfff);
        break;
    case 4: type.bits = (tlsContext.referenceType & 0x1f000) | (size & 0xfff); break;
    case 5: case 10: type.bits = 0x5000 | (size & 0xfff); break;
    case 6: type.bits = 0x6000 | (size < 0x1000 ? size : 0); break;
    case 7:
        if (size)
            type.bits = 0x6000 | (size & 0xfff);
        else
            type = g_103e7394;
        break;
    case 13: type = ParsePackLength(size, 0, 0); break;
    case 14: type = g_103e7398; break;
    case 17: type = g_103e7384; break;
    case 18: type = g_103e7380; break;
    case 19: type = g_103e737c; break;
    case 20: type = g_103e7388; break;
    case 21: type = g_103e7390; break;
    case 22: type = g_103e738c; break;
    default: assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\getattr.c", 0x3e4);
    }
    return type;
}

// @ 0x100f16b0 forced 0,2,3,4,5,6,7,9,10,12,1,8/11
void WvmAllocParams(tagFUNC *func)
{
    int slot = 0;
    Tuple *entry = Tuple::FindNext(func->graph->first->marker, 0x17);
    tagSYMBOL *sym = ((tagFUNC *)entry->field_28)->symbol;
    unsigned long size = sym->returnSize;
    unsigned kind = sym->typeFlags & 31;
    unsigned attributes = sym->attributes_20;
    if (MscHasStructParam(attributes & 0x1c, p2type(kind, size, 0, 0), size))
        slot = 1;
    for (Tuple *arg = entry->parameters; arg; arg = arg->next) {
        if (arg->kind != 2 || arg->sym->kind != 5)
            continue;
        tagSYMBOL *param = arg->sym->root->symbol;
        if (!param)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x86);
        param->frameOffset_18 = slot++;
        if (((WvmOptions *)tlsContext.module)->flags & 0x1000)
            WvmAttachTypeSigSym(param);
    }
}
