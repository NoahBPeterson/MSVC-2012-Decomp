// build: /GS /Zc:wchar_t-
// Collects the names of a method's local variables from its debug information (imeta.obj).
#include "metadata.h"
#include <string.h>
#pragma intrinsic(strlen)

struct ISymUnmanagedVariable : IUnknownBase {
    virtual long __stdcall GetName(unsigned long max, unsigned long *length, unsigned short *name) = 0;
    virtual long __stdcall GetAttributes(unsigned long *) = 0;
    virtual long __stdcall GetSignature(unsigned long, unsigned long *, unsigned char *) = 0;
    virtual long __stdcall GetAddressKind(unsigned long *) = 0;
    virtual long __stdcall GetAddressField1(unsigned long *) = 0;
};
struct ISymUnmanagedScope : IUnknownBase {
    virtual long __stdcall GetMethod(void **) = 0;
    virtual long __stdcall GetParent(ISymUnmanagedScope **) = 0;
    virtual long __stdcall GetChildren(unsigned long max, unsigned long *count, ISymUnmanagedScope **children) = 0;
    virtual long __stdcall GetStartOffset(unsigned long *) = 0;
    virtual long __stdcall GetEndOffset(unsigned long *) = 0;
    virtual long __stdcall GetLocalCount(unsigned long *count) = 0;
    virtual long __stdcall GetLocals(unsigned long max, unsigned long *count, ISymUnmanagedVariable **locals) = 0;
};

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned codePage, unsigned long flags, const unsigned short *wide, int wideCount, char *bytes, int size,
    const char *defaultChar, int *usedDefault);

#define NAME_SIZE 0x101e
#define MAX_CHILDREN 500

// Stores the name of each local under its slot number, then does the scopes inside this one.
// @ 0x101f1990 forced frame align pad
void sub_101f1990(ISymUnmanagedScope *scope, char **names, unsigned long pool, unsigned long arg)
{
    unsigned long total;
    VERIFY_AT(0x1542, scope->GetLocalCount(&total) >= 0);
    unsigned long count = total;
    if (count) {
        ISymUnmanagedVariable **locals = (ISymUnmanagedVariable **)getmem(pool, count * sizeof(*locals));
        VERIFY_AT(0x154e, scope->GetLocals(count, &count, locals) >= 0);
        for (unsigned long i = 0; i < count; i++) {
            unsigned short wide[NAME_SIZE];
            char name[NAME_SIZE];
            unsigned long length, slot;
            VERIFY_AT(0x1553, locals[i]->GetName(NAME_SIZE, &length, wide) >= 0);
            VERIFY_AT(0x1558, WideCharToMultiByte(65001, 0, wide, -1, name, NAME_SIZE, 0, 0) >= 0);
            VERIFY_AT(0x155d, locals[i]->GetAddressField1(&slot) >= 0);
            unsigned size = strlen(name) + 1;
            names[slot] = getmem(pool, size);
            strcpy_s(names[slot], size, name);
            locals[i]->Release();
        }
    }
    ISymUnmanagedScope *children[MAX_CHILDREN];
    unsigned long childCount;
    VERIFY_AT(0x156a, scope->GetChildren(MAX_CHILDREN, &childCount, children) >= 0);
    for (unsigned long i = 0; i < childCount; i++) {
        sub_101f1990(children[i], names, pool, arg);
        children[i]->Release();
    }
}
