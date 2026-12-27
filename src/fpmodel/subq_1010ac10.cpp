// build: /Zc:wchar_t-
// fpmodel.obj: whether a floating-point operation is allowed by the current
// function's floating-point model.

enum FPMOperation {
    FPM_OPERATION_UNKNOWN = 0,
};

struct tagMOD {
    char field_0[0x398];
    unsigned flags;                 // 0x398
};

struct tagSYM {
    char field_0[8];
    tagMOD *mod;                    // +8
};

struct tagFUNC {
    tagSYM *sym;                    // +0
    char field_4[0x1c];
    unsigned bits;                  // +0x20
    char field_24[0xc0];
    unsigned flags;                 // +0xe4
};

extern __declspec(thread) tagFUNC *tls_dcd0;
extern __declspec(thread) int tls_123f4;
void __fastcall assert(const unsigned short *msg, int line);

// Each case tests its bit with `if (...) return 1; return 0;`: `(bits >> n) & 1` reads bit 16 from the byte at +0x22.
// @ 0x1010ac10 forced 0,1,12,3,28,16,17,23,10,5,6,7,18,19,20,21,4,8,22~,26,2,9,11/13,14,15,24,25,27
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation)
{
    tagFUNC *func = tls_dcd0;

    switch (operation) {
    case 0:
        if (func->bits & 0x4)
            return 1;
        return 0;
    case 1:
        return 0;
    case 2:
        if (!(func->bits & 0x80))
            return 1;
        return 0;
    case 3:
        if (!(func->bits & 0x1000))
            return 1;
        return 0;
    case 4:
        if (!(func->bits & 0x1000))
            return 1;
        return 0;
    case 5:
        if (!(func->bits & 0x1000))
            return 1;
        return 0;
    case 6:
        if (!(func->bits & 0x1000))
            return 1;
        return 0;
    case 7:
        if (!(func->bits & 0x80))
            return 1;
        return 0;
    case 8:
        if (func->bits & 0x1000)
            return 1;
        return 0;
    case 9:
        if (func->bits & 0x80)
            return 1;
        return 0;
    case 10:
        return 0;
    case 11:
        return 0;
    case 12:
        if (!(func->bits & 0x1000))
            return 1;
        return 0;
    case 13:
        if (!(func->bits & 0x80))
            return 1;
        return 0;
    case 14:
        if (!(func->bits & 0x80))
            return 1;
        return 0;
    case 15:
        if (func->bits & 0x1000)
            return 1;
        return 0;
    case 16:
        if (!(func->bits & 0x1000))
            return 1;
        return 0;
    case 17:
        if (!(func->bits & 0x1000))
            return 1;
        return 0;
    case 18:
        return 1;
    case 19:
        if (!(func->bits & 0x1000))
            return 1;
        return 0;
    case 20:
        if (!(func->bits & 0x1000))
            return 1;
        return 0;
    case 21:
        if (!(func->bits & 0x80))
            return 1;
        return 0;
    case 22:
        if (!(func->bits & 0x10000))
            return 1;
        return 0;
    case 23:
        if (!(func->bits & 0x1000))
            return 1;
        return 0;
    case 24:
        if (!(func->bits & 0x1000))
            return 1;
        return 0;
    case 25:
        return 1;
    case 26:
        if (func->bits & 0x10000)
            return 1;
        return 0;
    case 27:
        if ((func->bits & 0x10000) && !(func->sym->mod->flags & 0x80))
            return 1;
        return 0;
    case 28:
        if (!tls_123f4)
            return 1;
        if (!(func->bits & 0x1000))
            return 1;
        return 0;
    case 29:
        if (func->bits & 0x10000)
            return 1;
        return 0;
    case 30:
        if ((func->bits & 0x1000) && !(func->sym->mod->flags & 0x100))
            return 0;
        return 1;
    case 31:
        if (!(func->bits & 0x1000))
            return 1;
        return 0;
    case 32:
        if (!(func->bits & 0x80))
            return 1;
        return 0;
    case 33:
        if (!func)
            return 1;
        if (func->bits & 0x1000)
            return 1;
        return 0;
    case 34:
        if (!(func->bits & 0x10000))
            return 1;
        return 0;
    case 35:
        if (!(func->bits & 0x10000) && !(func->sym->mod->flags & 0x200))
            return 0;
        return 1;
    case 36:
        return tls_123f4 == 0;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\fpmodel.c", 0x1ed);
        __assume(0);
    }
}
