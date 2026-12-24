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
template<> __declspec(noinline) void TypeSystem::Slots::push_back(TypeSystem::VftableSlot *const &);
namespace TypeSystem {
static __forceinline void Append(Slots *slots, VftableSlot *entry)
{
    slots->push_back(entry);
}
}

// @ 0x10117bc0 open 95% schedule: the end pointer. The original has `lea eax, [record+0x12]; add eax, [record+0xe]`; ours loads the length first, then adds 0x12 and record. With the registers, the padding and the block order forced, that and one stack slot are what is left: the slot of `names` is used again for `entry` in the original, which this source does only with `// build: ltcg` and a body of GetString in the file (91% plain). An assertion on the pointer keeps the order of the sum but shares the address with `names`; swapping operands (swap 0 to 37) changes nothing.
void TypeSystem::Builder::UnifyVftableSlots(TypeSystem::Vftable *table, const lfVftable *record, int &changed)
{
    changed = 0;
    const char *names = record->names;
    GetString(names);
    const char *cursor = names;
    int index = 0;
    const char *end = record->names + record->length;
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
