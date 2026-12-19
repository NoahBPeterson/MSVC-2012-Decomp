// ehgen.obj: a new value for the data the exception handler needs.

struct tagSYMBOL;

unsigned long __fastcall newkey(void);
tagSYMBOL *__fastcall newseg(const char *section, char *segment, unsigned long key, int a, int b);
tagSYMBOL *__fastcall seginit(tagSYMBOL *seg);
tagSYMBOL *__fastcall symadd(tagSYMBOL *seg, int arg);

class InitEHDataSeg {
public:
    static tagSYMBOL *create_new_value();
};

// Makes the segment the value lives in (the xdata section Microsoft's unwind data goes by), gives it its
// key, and adds the value to it.
// @ 0x101adf80 open 86% schedule: the original sets the second argument of symadd (the zero) before the first;
// this build sets the first one first, and no order line takes
tagSYMBOL *InitEHDataSeg::create_new_value()
{
    tagSYMBOL *seg = newseg(".xdata$x", "EHDATA", newkey(), 0x11, 0);
    seginit(seg);
    return symadd(seg, 0);
}
