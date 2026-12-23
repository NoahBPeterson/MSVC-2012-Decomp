// Compares two integer constants the way the generated code would (globopt.obj).

enum {
    CC_EQ = 1,
    CC_NE = 2,
    CC_LT = 3,
    CC_GT = 4,
    CC_LE = 5,
    CC_GE = 6
};

// @ 0x101012c0 forced 0,1,2,3,4,8,9,10,11,14,15,16,56,57,58,59~,63,66,67,68,60,69,70,17,18,19,20,26,27,28,24,25,61,62,6,7,64,65,47,48,49,50,51,52,21,22,23,38,44,45,46,42,43,29,30,31,32,33,34,53,54,55,35,36,37,39,40,41,5,13,12; reg result ecx; prio result first
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int isSigned, unsigned size, unsigned char cond)
{
    __int64 sa = a;
    unsigned __int64 ua = a;
    __int64 sb = b;
    unsigned __int64 ub = b;
    int result = 0;
    if (!isSigned) {
        switch (size) {
        case 1:
            ua = (unsigned char)a;
            ub = (unsigned char)b;
            break;
        case 2:
            ua = (unsigned short)a;
            ub = (unsigned short)b;
            break;
        case 4:
            ua = (unsigned)a;
            ub = (unsigned)b;
            break;
        }
    } else {
        switch (size) {
        case 1:
            sa = (signed char)a;
            sb = (signed char)b;
            break;
        case 2:
            sa = (short)a;
            sb = (short)b;
            break;
        case 4:
            sa = (int)a;
            sb = (int)b;
            break;
        }
    }
    switch (cond) {
    case CC_EQ:
        if (isSigned) {
            if (sa == sb)
                result = 1;
        } else if (ua == ub) {
            result = 1;
        }
        break;
    case CC_NE:
        if (isSigned) {
            if (sa != sb)
                result = 1;
        } else if (ua != ub) {
            result = 1;
        }
        break;
    case CC_LT:
        if (isSigned) {
            if (sa < sb)
                result = 1;
        } else if (ua < ub) {
            result = 1;
        }
        break;
    case CC_GT:
        if (isSigned) {
            if (sa > sb)
                result = 1;
        } else if (ua > ub) {
            result = 1;
        }
        break;
    case CC_LE:
        if (isSigned) {
            if (sa <= sb)
                result = 1;
        } else if (ua <= ub) {
            result = 1;
        }
        break;
    default:
        if (isSigned) {
            if (sa >= sb)
                result = 1;
        } else if (ua >= ub) {
            result = 1;
        }
        break;
    }
    return result;
}
