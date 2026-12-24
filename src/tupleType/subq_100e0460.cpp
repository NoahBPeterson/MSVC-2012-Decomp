// TupleType::GetIndex (tupleType.obj): the index of a type in the per-type tables, from its base type and size.

class TupleType {
public:
    unsigned bits;
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned Size() const { return (unsigned short)bits & 0xfff; }
    int GetIndex() const;
};

// @ 0x100e0460 forced 0,2,3,4,5,6,7,63,64,13,14,15,16,17,18,9,36,37,38,39,40,20,41,24,25,27,23,22,44,47,49,51,12,28,52,53,55,42,62,11,43,59,56,58,48,29,33,57,50,54,45,8,10,19,21,26,60,61,46,1/30,31,32,34,35
int TupleType::GetIndex() const
{
    int index;
    switch (BaseType()) {
    case 0:
        index = 0;
        break;
    case 1:
        switch (Size()) {
        case 1: index = 1; break;
        case 2: index = 2; break;
        case 3: index = 3; break;
        case 4: index = 4; break;
        case 6: index = 5; break;
        default: index = 6; break;
        }
        break;
    case 2:
        switch (Size()) {
        case 1: index = 7; break;
        case 2: index = 8; break;
        case 3: index = 9; break;
        case 4: index = 10; break;
        case 6: index = 11; break;
        default: index = 12; break;
        }
        break;
    case 5:
        switch (Size()) {
        case 4: index = 0xd; break;
        case 8: index = 0xe; break;
        case 9: index = 0xf; break;    // the same as the default: without it the build sets 14 or 15 with setne
        default: index = 0xf; break;
        }
        break;
    case 3:
        switch (Size()) {
        case 4: index = 16; break;
        case 6: index = 18; break;
        default: index = 19; break;
        }
        break;
    case 4:
        switch (Size()) {
        case 4: index = 17; break;
        case 6: index = 18; break;
        default: index = 19; break;
        }
        break;
    case 6:
        switch (Size()) {
        case 1: index = 20; break;
        case 2: index = 21; break;
        case 4: index = 22; break;
        case 8: index = 23; break;
        default: index = 24; break;
        }
        break;
    case 7:
        index = 25;
        break;
    case 15:
        index = 26;
        break;
    case 12: {
        unsigned size = Size();
        if (size == 8)
            index = 28;
        else if (size == 4)
            index = 27;
        else
            index = size != 16 ? 35 : 29;
        break;
    }
    case 14: {
        unsigned size = Size();
        if (size == 8)
            index = 31;
        else if (size == 4)
            index = 30;
        else
            index = size != 16 ? 37 : 32;
        break;
    }
    case 13: {
        unsigned size = Size();
        if (size == 8)
            index = 33;
        else
            index = size != 16 ? 36 : 34;
        break;
    }
    case 9:
        index = 38;
        break;
    case 10:
        index = 39;
        break;
    case 11:
        index = 40;
        break;
    case 8:
        index = 41;
        break;
    default:
        __assume(0);
    }
    return index;
}
