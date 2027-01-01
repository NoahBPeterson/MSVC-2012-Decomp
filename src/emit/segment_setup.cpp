#include "module.h"
#include "fesymbol.h"
#include "context.h"
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> GlobalSegments, GlobalSegmentTail;
extern AccessControlled<const char *, ValidateNoWorkerWrite> TextName;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> Seg_align;
enum tagSSR_TYPE { SSR_SEGMENT = 9 };
enum tagMEMPOOL { POOL_SEGMENT = 4 };
tagSYMBOL *newsym(tagSSR_TYPE, tagMEMPOOL);
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
int SsrMapSectionAttributes(tagSYMBOL *, char **, unsigned long *);
tagSYMBOL *symadd(tagSYMBOL *, int);
tagSYMBOL *seginit(tagSYMBOL *);
tagSYMBOL *build_deadtext_segm(tagSYMBOL *);
tagSYMBOL *build_septext_segm(tagSYMBOL *);

// @ 0x10101710 exact
tagSYMBOL *newseg(const char *name, char *className, unsigned long key, int type, int insert)
{
    tagSYMBOL *seg = newsym(SSR_SEGMENT, POOL_SEGMENT);
    SSSetKey(seg, key);
    seg->name = const_cast<char *>(name);
    seg->sectionType = (unsigned char)type;
    seg->className = className;
    SsrMapSectionAttributes(seg, 0, &key);
    seg->attributes_52 = key;
    if (insert)
        seg = symadd(seg, 0);
    return seg;
}

// @ 0x100f3490 forced frame align on
void build_Text_seg()
{
    tagSYMBOL *seg = newseg(TextName.value, "CODE", 5, 0, 1);
    tlsContext.module->text = seg;
    seginit(seg);
    seg->alignment_u = Seg_align.value;
    build_deadtext_segm(seg);
    build_septext_segm(seg);
}

// @ 0x10101860 forced 0,5,10,1,2,4,3/6,7,8,9; speed off
void addsegment(tagSYMBOL *seg)
{
    tagMOD *module = seg->module;
    if (!module) {
        if (GlobalSegments.value)
            GlobalSegmentTail.value->next_37 = seg;
        else
            GlobalSegments.value = seg;
        GlobalSegmentTail.value = seg;
    } else if (module->flags & 1) {
        if (module->segments)
            module->tail->next_37 = seg;
        else
            module->segments = seg;
        module->tail = seg;
    }
}
