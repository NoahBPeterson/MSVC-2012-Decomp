// String-value comparison.

// Compares two strings of characters that are `size` bytes wide, stored with the low byte first: from the highest byte of
// each character down. A character of zeros ends both.
// @ 0x101e23b0 forced speed off; counts entry=0 bi@17.0=0:0:0 fill
int RdrStrcmpValue(char *a, char *b, unsigned size)
{
    for (unsigned start = 0;; start += size) {
        char *last = a + start - 1;                  // before the character of a at `start`
        unsigned i;
        for (i = size; i; i--)
            if (last[i] != (&last[i])[b - a])
                return (unsigned char)a[start + i - 1] > (unsigned char)b[start + i - 1] ? 1 : -1;
        int isEnd = 1;
        for (i = size; isEnd && i; i--)
            if (last[i])
                isEnd = 0;
        if (isEnd)
            break;
    }
    return 0;
}
