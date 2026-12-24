// Check whether two value numbers differ by an integer constant.
struct Constant {
    char pad_0[0x28];
    unsigned __int64 value;
};
struct Value {
    unsigned char kind;
    char pad_1[3];
    union { int opcode; Constant *constant; };
    unsigned lhs, rhs;
};
extern __declspec(thread) Value *tls_ecb4;

// @ 0x100a49f0 forced 0,2,3,5,6,7,25,26,27,13,14,16,17,18,19,1,4~,8,9,11,12,24,15~/10,20,21,22,23
int __fastcall ItfCSEConstDiff(unsigned a, unsigned b, long *difference)
{
    if (a == b) {
        *difference = 0;
        return 1;
    }
    Value *table = tls_ecb4;
    // Only addition permits the value number on either side.
    // Set the sign only after checking the kind. Loading inside each arm lets the
    // compiler negate the low word before loading the high word on subtraction.
    int sub_a;
    if (table[a].kind == 3 && ((sub_a = 0, table[a].opcode == 0x52c) ||
            (sub_a = 1, table[a].opcode == 0x52d))) {
        unsigned c = table[a].rhs;
        if (b != table[a].lhs) {
            c = table[a].lhs;
            if (sub_a || b != table[a].rhs)
                return 0;
        }
        if (table[c].kind != 1)
            return 0;
        unsigned __int64 value = sub_a ? -table[c].constant->value : table[c].constant->value;
        *difference = (long)value;
        return 1;
    }
    int sub_b;
    if (table[b].kind == 3 && ((sub_b = 0, table[b].opcode == 0x52c) ||
            (sub_b = 1, table[b].opcode == 0x52d))) {
        unsigned c = table[b].rhs;
        if (a != table[b].lhs) {
            c = table[b].lhs;
            if (sub_b || a != table[b].rhs)
                return 0;
        }
        if (table[c].kind != 1)
            return 0;
        unsigned __int64 value = sub_b ? table[c].constant->value : -table[c].constant->value;
        *difference = (long)value;
        return 1;
    }
    return 0;
}
