// What has to be known of two values for a comparison of them to be true, or to be false (HshGetTrueAssertionOpcodeTable,
// HshGetFalseAssertionOpcodeTable): `a <= b` is true where `a <= b`, `a < b` or `a == b` is known, and false where `a > b` is.
// Each list ends with 0.
enum AssertionOpcode {          // the tuples that say it, in the order of the conditions 1 to 6
    OP_ASSERT_EQ = 0x53f, OP_ASSERT_NE, OP_ASSERT_LT, OP_ASSERT_GT, OP_ASSERT_LE, OP_ASSERT_GE
};
extern const unsigned long g_100168f4[4], g_10016904[4], g_10016914[2], g_1001691c[4], g_1001692c[2], g_10016934[2];

// @ 0x100168f4 data
const unsigned long g_100168f4[4] = { OP_ASSERT_LE, OP_ASSERT_LT, OP_ASSERT_EQ, 0 };
// @ 0x10016904 data
const unsigned long g_10016904[4] = { OP_ASSERT_GE, OP_ASSERT_GT, OP_ASSERT_EQ, 0 };
// @ 0x10016914 data
const unsigned long g_10016914[2] = { OP_ASSERT_LT, 0 };
// @ 0x1001691c data
const unsigned long g_1001691c[4] = { OP_ASSERT_NE, OP_ASSERT_GT, OP_ASSERT_LT, 0 };
// @ 0x1001692c data
const unsigned long g_1001692c[2] = { OP_ASSERT_GT, 0 };
// @ 0x10016934 data
const unsigned long g_10016934[2] = { OP_ASSERT_EQ, 0 };
