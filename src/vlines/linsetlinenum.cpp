// Gives the virtual line number of a physical line, opening a new range of lines where the last one cannot grow.
struct tagLINERANGE {
    tagLINERANGE *next, *prev;
    unsigned long start, end;
    unsigned long physical;
    const unsigned short *filename;
    void *field_18;
    void *frame;
    int field_20;
};
extern __declspec(thread) tagLINERANGE *tls_11538;
extern __declspec(thread) tagLINERANGE *volatile tls_1153c;
extern __declspec(thread) int tls_11544;
extern __declspec(thread) unsigned long tls_11548;
extern __declspec(thread) const unsigned short *tls_1154c;
extern __declspec(thread) void *tls_11550;
extern __declspec(thread) int tls_11554;
char *getmem(unsigned, unsigned);
// @ 0x10198a60 forced 0,2,3,4,5,6,7,8,10,15,11,13,14,1,9,12; shrinkwrap off; reg _line$1 edi; reg _range$1 edx; reg _number$2 ebx; recalc _physical$1 off
unsigned long LinSetLinenum(unsigned long line)
{
    if (!line)
        return 0;
    tagLINERANGE *last = tls_1153c;
    if (last && !tls_11544 && last->filename == tls_1154c && last->field_20 == tls_11554) {
        unsigned long physical = last->physical;
        unsigned long limit = last->end - last->start + physical;
        if (line >= limit && line <= limit + 1000) {
            unsigned long number = last->start - physical + line;
            if (number > tls_11548) {
                last->end = number;
                tls_11548 = number;
            }
            return number;
        }
    }
    tagLINERANGE *range = (tagLINERANGE *)getmem(0, sizeof(tagLINERANGE));
    tls_11544 = 0;
    tls_11548++;
    unsigned long number = tls_11548;
    if (!tls_1153c)
        tls_11538 = range;
    else
        tls_1153c->next = range;
    range->physical = line;
    range->start = number;
    range->end = number;
    range->filename = tls_1154c;
    range->field_18 = tls_11550;
    range->field_20 = tls_11554;
    range->prev = tls_1153c;
    tls_1153c = range;
    return number;
}
