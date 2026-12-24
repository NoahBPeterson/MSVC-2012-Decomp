#pragma pack(push, 1)
struct initil {
    unsigned field_0[2];
    unsigned kind;
    unsigned short size;
    union {
        char bytes[1];
        short word;
        int dword;
        __int64 qword;
        int dwords[2];
        char *data;
    };
};
#pragma pack(pop)
struct tagMOD {
    char field_0[0x388];
    unsigned flags;
};

static __forceinline int is_zero(__int64 v) { return v == 0; }
// @ 0x1019ad50 forced 0,2,3,13,14,15,22,25,4,5,6,7,8,9,12,19,21,27,28,24,20,16,17,18,10,11,23,1,26
int init_object_is_zero(initil *init, tagMOD *module)
{
    if (module->flags & 4)
        return 0;
    switch (init->kind) {
    case 1:
    case 2:
    case 3:
    case 4:
        switch (init->size) {
        case 1: return !init->bytes[0];
        case 2: return !init->word;
        case 4: return !init->dword;
        case 8: return init->dwords[0] == 0 && init->dwords[1] == 0;
        }
        break;
    case 5: {
        int value = 0;
        int size = init->size;
        for (int i = 0; i < size; ++i)
            value |= init->bytes[i];
        return is_zero(value);
    }
    case 6: {
        int value = 0;
        int size = init->size;
        for (int i = 0; i < size; ++i)
            value |= init->data[i];
        return is_zero(value);
    }
    }
    return 0;
}
