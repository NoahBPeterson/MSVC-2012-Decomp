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
        char *data;
    };
};
#pragma pack(pop)
struct tagMOD {
    char field_0[0x388];
    unsigned flags;
};

// @ 0x1019ad50 open 85% regalloc: the byte scans zero the accumulator directly rather than copying zero from ecx and sharing the conditional return with the eight-byte case.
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
        case 8: return init->qword == 0 ? 1 : 0;
        }
        break;
    case 5: {
        int value = 0;
        int size = init->size;
        for (int i = 0; i < size; ++i)
            value |= init->bytes[i];
        return value == 0 ? 1 : 0;
    }
    case 6: {
        int value = 0;
        int size = init->size;
        for (int i = 0; i < size; ++i)
            value |= init->data[i];
        return value == 0 ? 1 : 0;
    }
    }
    return 0;
}
