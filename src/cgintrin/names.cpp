// The names of the intrinsic functions, by number. Nothing in the finished compiler reads them.
#include "intrinsics.h"

extern const char *const g_1001db00[IV_COUNT];

// @ 0x1001db00 data
const char *const g_1001db00[IV_COUNT] = {
#define INTRINSIC(name) "IV_" #name,
#include "intrinsic_list.h"
#undef INTRINSIC
};
