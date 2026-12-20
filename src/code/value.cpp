// Writes an immediate value of the given size to the code buffer and advances it.
// The value is read through &val (not a cast of val) and the pointer is reloaded per case: that is what the bytes need.
extern __declspec(thread) char *tls_115bc;

// @ 0x100c3f00 layout
void __fastcall value(__int64 val, int size)
{
    switch (size) {
    case 0:
        return;
    case 1: {
        char *p = tls_115bc;
        *p = *(char *)&val;
        break;
    }
    case 2: {
        char *p = tls_115bc;
        *(short *)p = *(short *)&val;
        break;
    }
    case 4: {
        char *p = tls_115bc;
        *(int *)p = *(int *)&val;
        break;
    }
    default: {
        char *p = tls_115bc;
        *(int *)p = *(int *)&val;
        *(int *)(p + 4) = *((int *)&val + 1);
        break;
    }
    }
    tls_115bc += size;
}
