// build: /Ob1
#include "type_builder.h"
#include "pool.h"
#include "accesscontrolled.h"

extern AccessControlled<int, ValidateNoWorkerWrite> NoTypeOpt;

// @ 0x100f8130 exact
TypeSystem::Builder::Builder()
    : field_0(!NoTypeOpt.value), field_4(0), field_8(0), field_c(0),
      field_10(0), field_14(0), field_18(0)
{
}

// @ 0x100f8110 exact
template<int Pool, class T> T *Allocate()
{
    char *storage = getmem(Pool, sizeof(T));
    if (storage)
        return new (storage) T;
    return 0;
}
template TypeSystem::Builder *Allocate<4, TypeSystem::Builder>();
