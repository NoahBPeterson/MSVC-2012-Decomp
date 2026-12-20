struct tagILMAP {
    char *cur;
};
inline char cread(tagILMAP *map) { return *map->cur++; }

// Reads a 64-bit number from the IL: one byte (sign-extended), or 0x80 and then eight.
// @ 0x1019f000 layout
void int64read(tagILMAP *map, long *lo, long *hi)
{
    char c = cread(map);
    if (c != -128) {
        *hi = c < 0 ? -1 : 0;
        *lo = c;
        return;
    }
    ((char *)lo)[0] = cread(map);
    ((char *)lo)[1] = cread(map);
    ((char *)lo)[2] = cread(map);
    ((char *)lo)[3] = cread(map);
    ((char *)hi)[0] = cread(map);
    ((char *)hi)[1] = cread(map);
    ((char *)hi)[2] = cread(map);
    ((char *)hi)[3] = cread(map);
}
