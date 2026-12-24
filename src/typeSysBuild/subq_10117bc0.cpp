// build: ltcg
#include "pool.h"
#include <vector>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#pragma pack(push, 1)
struct lfVftable {
    char field_0[0xe];
    unsigned length;
    char names[1];
};
#pragma pack(pop)
struct tagSYMBOL;
char *getmem(unsigned, unsigned);
namespace TypeSystem {
struct VftableSlot {
    tagSYMBOL *sym;
    VftableSlot *next;
};
typedef std::vector<VftableSlot *, UTCPoolAllocator<34, VftableSlot *> > Slots;
struct Vftable {
    int field_0;
    Slots *slots;
    VftableSlot *GetSlot(unsigned long index);
};
class Builder {
public:
    const char *GetString(const char *&);
    tagSYMBOL *GetSymbol(const char *);
    tagSYMBOL *MakeArtificialFunctionSymbol(const char *);
    void UnifyVftableSlots(Vftable *, const lfVftable *, int &);
};

inline __forceinline VftableSlot *Vftable::GetSlot(unsigned long index)
{
    Slots *entries = slots;
    if (!entries || index >= entries->size())
        return 0;
    _ReadWriteBarrier(); // Reload begin after checking the slot index.
    return (*entries)[index];
}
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

// @ 0x10117bc0 forced 0,1,2,3,4,6,8,9,10,12,18,19,5,11/7,13,14,15,16,17; reg record edi; frame align pad; reg cursor esi; reg slot edi; reg table edi; reg name edi; prio end last
void TypeSystem::Builder::UnifyVftableSlots(TypeSystem::Vftable *table, const lfVftable *record, int &changed)
{
    changed = 0;
    const char *names = record->names;
    GetString(names);
    int index = 0;
    const char *cursor = names;
    const char *end = record->names;
    __assume(end != 0);       // keeps the start of the names apart from the length
    end += record->length;
    while (cursor < end) {
        const char *name = cursor;
        while (*cursor)
            ++cursor;
        ++cursor;
        tagSYMBOL *sym = GetSymbol(name);
        if (!sym)
            sym = MakeArtificialFunctionSymbol(name);
        if (index >= table->slots->size()) {
            VftableSlot *created = (VftableSlot *)getmem(34, sizeof(VftableSlot));
            created->sym = sym;
            _ReadWriteBarrier(); // keeps the two stores in this order
            created->next = 0;
            VftableSlot *entry = created;
            table->slots->push_back(entry);
            ++index;
            changed = 1;
        } else {
            VftableSlot *slot = table->GetSlot(index);
            ++index;
            while (slot->sym != sym && slot->next)
                slot = slot->next;
            if (slot->sym != sym) {
                VftableSlot *created = (VftableSlot *)getmem(34, sizeof(VftableSlot));
                created->next = 0;
                created->sym = sym;
                slot->next = created;
                changed = 1;
            }
        }
    }
}
