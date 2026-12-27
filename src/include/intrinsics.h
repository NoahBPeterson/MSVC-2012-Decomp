// The numbers of the intrinsic functions, as an IV_... tuple holds them.
#ifndef INTRINSICS_H
#define INTRINSICS_H

enum IntrinsicNumber {
#define INTRINSIC(name) IV_##name,
#include "intrinsic_list.h"
#undef INTRINSIC
    IV_COUNT
};

#endif
