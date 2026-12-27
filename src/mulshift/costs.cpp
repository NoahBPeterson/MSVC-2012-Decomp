// What a step of a multiplication by shifts, additions and lea costs, by MulOp (MsTryOption, MsFindSequence).
extern const unsigned g_1001cb0c[14];

// @ 0x1001cb0c data
const unsigned g_1001cb0c[14] = {
    0, 1, 2, 2, 3, 3, 3, 3,
    1, 1, 1, 1, 1, 1,           // 8 to 13: a lea (FindLea)
};
