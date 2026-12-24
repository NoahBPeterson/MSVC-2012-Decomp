// build: ltcg
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
// The library's push_back, kept out of line. The link sees here that it does not keep the address it gets.
template<> __declspec(noinline) void TypeSystem::Slots::push_back(TypeSystem::VftableSlot *const &value)
{
    if (this->_Inside(&value)) {
        size_type index = &value - this->_Myfirst;
        if (this->_Mylast == this->_Myend)
            this->_Reserve(1);
        this->_Getal().construct(this->_Mylast, this->_Myfirst[index]);
    } else {
        if (this->_Mylast == this->_Myend)
            this->_Reserve(1);
        this->_Getal().construct(this->_Mylast, value);
    }
    ++this->_Mylast;
}

// Its body lets the link see that the cursor's address is not kept.
__declspec(noinline) const char *TypeSystem::Builder::GetString(const char *&cursor)
{
    const char *start = cursor;
    if (*start) {
        const char *end = start;
        do {
            ++end;
        } while (*end);
        cursor = end;
    }
    ++cursor;
    return start;
}

static __forceinline TypeSystem::VftableSlot *NewSlot(tagSYMBOL *function)
{
    TypeSystem::VftableSlot *slot = (TypeSystem::VftableSlot *)getmem(34, sizeof(TypeSystem::VftableSlot));
    slot->function = function;
    _ReadWriteBarrier();      // keeps the two stores in this order
    slot->field_4 = 0;
    return slot;
}

// @ 0x10117600 forced 0,1,2,3,4,5,7,9,10,6,8; frame align pad; reg record edi; prio end last
void TypeSystem::Builder::BuildVftableSlots(Vftable *table, const lfVftable *record)
{
    const char *cursor = record->names;
    GetString(cursor);
    const char *p = cursor;
    const char *end = record->names;
    __assume(end != 0);       // keeps the start of the names apart from the length
    end += record->length;
    while (p < end) {
        const char *name = p;
        while (*p)
            ++p;
        ++p;
        tagSYMBOL *function = GetSymbol(name);
        if (!function)
            function = MakeArtificialFunctionSymbol(name);
        if (!table->slots)
            table->slots = Allocate<34, Slots>();
        VftableSlot *const slot = NewSlot(function);
        table->slots->push_back(slot);
    }
}
