#include "pool.h"
#include <vector>
#pragma pack(push, 1)
struct lfVftable {
    char field_0[0xe];
    unsigned length;
    char names[1];
};
#pragma pack(pop)
struct tagSYMBOL;
char *getmem(unsigned, unsigned);
template<int Pool, class T> T *Allocate();
namespace TypeSystem {
struct VftableSlot {
    tagSYMBOL *function;
    unsigned field_4;
};
typedef std::vector<VftableSlot *, UTCPoolAllocator<34, VftableSlot *> > Slots;
struct Vftable {
    int field_0;
    Slots *slots;
};
class Builder {
public:
    const char *GetString(const char *&);
    tagSYMBOL *GetSymbol(const char *);
    tagSYMBOL *MakeArtificialFunctionSymbol(const char *);
    void BuildVftableSlots(Vftable *, const lfVftable *);
};
}
template<> __declspec(noinline) void TypeSystem::Slots::push_back(TypeSystem::VftableSlot *const &);

// @ 0x10117600 open 87% frame: slot takes the table parameter home instead of reusing cursor; the end address is also formed with two adds instead of lea and add.
void TypeSystem::Builder::BuildVftableSlots(Vftable *table, const lfVftable *record)
{
    const char *cursor = record->names;
    GetString(cursor);
    const char *p = cursor;
    const char *end = record->names + record->length;
    while (p < end) {
        cursor = p;
        while (*p)
            ++p;
        ++p;
        tagSYMBOL *function = GetSymbol(cursor);
        if (!function)
            function = MakeArtificialFunctionSymbol(cursor);
        if (!table->slots)
            table->slots = Allocate<34, Slots>();
        VftableSlot *slot = (VftableSlot *)getmem(34, sizeof(VftableSlot));
        slot->function = function;
        slot->field_4 = 0;
        table->slots->push_back(slot);
    }
}
