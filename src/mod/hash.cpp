// mod.obj: the hash of a module's name, narrow or wide.
//
// Nine bits of the hash move up at each character, the bits 14 to 23 come back to mix with them, and a character
// goes in as itself. The result is never 0 for a name: the first character stands in then.

// @ 0x101183e0 open 82% other: the loop is the original's only with speed on (a load at [edx+1], then lea edx,[edx+1]); the null-name exit shares the last ret here, where the original gives it its own xor eax, eax; ret
unsigned long __fastcall ModHashName(const char *name)
{
    unsigned long hash = 0;
    if (!name)
        return hash;
    char first = *name;
    while (*name) {
        hash = (hash << 9) ^ ((hash >> 14) & 0x3fe00) ^ (unsigned long)*name;
        name++;
    }
    if (hash == 0)
        return first;
    return hash;
}

// @ 0x100ff890 open 93% other: as ModHashName: speed on gives the loop's instructions, and the null-name exit lacks its own xor and ret
unsigned long __fastcall ModHashFileName(unsigned short *name)
{
    unsigned long hash = 0;
    if (!name)
        return hash;
    unsigned short first = *name;
    while (*name) {
        hash = (hash << 9) ^ ((hash >> 14) & 0x3fe00) ^ (unsigned long)*name;
        name++;
    }
    if (hash == 0)
        return first;
    return hash;
}
