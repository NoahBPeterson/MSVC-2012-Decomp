// build: /Zc:wchar_t-
// getattr.obj: c2 type class -> the front end's type number.

class TupleType {
public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

void __declspec(noreturn) __fastcall assert(const unsigned short *, int);

// @ 0x10090550 forced 0,1,2,3,17,4,5,6,7,8,9,10,11,12,13,14/15,16
int __fastcall iltype(TupleType ty)
{
    switch (ty.BaseType()) {
    case 3: return 3;
    case 1: return 1;
    case 6: return 6;
    case 2: return 2;
    case 5: return 5;
    case 0xc: {
        int type;
        if ((unsigned short)(ty.bits & 0xfff) == 0x20) type = 0x14; else type = 0x13;
        return type;
    }
    case 0xd: {
        int type;
        if ((unsigned short)(ty.bits & 0xfff) == 0x20) type = 0x15; else type = 0x12;
        return type;
    }
    case 0: return 0;
    case 8: return 7;
    case 4: return 4;
    case 7: return 0xe;
    case 0xf: return 0xd;
    case 0xe: {
        int type;
        if ((unsigned short)(ty.bits & 0xfff) == 0x20) type = 0x16; else type = 0x11;
        return type;
    }
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\getattr.c", 0x30a);
        __assume(0);
    }
}
