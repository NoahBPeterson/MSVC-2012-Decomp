// build: /GS
struct tagILMAP {
    unsigned char *cur; // read cursor into the IL stream
};

void __fastcall zsread(tagILMAP *map, char *dst, int maxLen);
char *__fastcall pstrdup(const char *text, unsigned pool);
char *getmem(unsigned pool, unsigned size);
void __fastcall add_comment(int kind, char *text);

// Reads one comment record: kind 7 is a length-prefixed string, the others are zero-terminated.
// @ 0x10187b20 open 96% layout: frame is 8 bytes smaller than the original (0x20c4 vs 0x20cc, unknown 8-byte local); original places the kind-7 block out of line after the shared add_comment tail and spills text to the stack, this build keeps the kind-7 block inline and the text spill differs slightly
void __fastcall read_comment(tagILMAP *map, int kind)
{
    char buf[0x20bc];
    char *text;
    if (kind != 7) {
        zsread(map, buf, 0x20bc);
        text = pstrdup(buf, 0);
    } else {
        char first = *map->cur++;
        int len = first;
        char *p = getmem(0, len + 1);
        text = p;
        *p = (char)len;
        for (; len; --len) {
            char c = *map->cur++;
            *++p = c;
        }
    }
    add_comment(kind, text);
}
