// Gives the name of the checked wrapper of an intrinsic, or null.
// @ 0x101c85d0 exact
char *IntrinsicWrapperName(unsigned short intrinsic)
{
    switch (intrinsic) {
    case 0xac: return "_guard_memcpy";
    case 0xad: return "_guard_memset";
    case 0xa6: return "_guard_strcat";
    case 0xa3: return "_guard__strset";
    case 0xa4: return "_guard_strcpy";
    case 0x34b: return "_guard__wcsset";
    case 0x34c: return "_guard_wcscpy";
    case 0x34e: return "_guard_wcscat";
    case 0x341: return "_guard_MovsB";
    case 0x342: return "_guard_MovsW";
    case 0x343: return "_guard_MovsD";
    case 0x344: return "_guard_MovsQ";
    case 0x5de: return "_guard_StosB";
    case 0x5df: return "_guard_StosW";
    case 0x5e0: return "_guard_StosD";
    case 0x5e1: return "_guard_StosQ";
    }
    return 0;
}
