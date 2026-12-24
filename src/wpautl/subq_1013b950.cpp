// wpautl: whole-program analysis utilities.
// @ 0x1013b950 forced 0,1,31,32,2,3,11,18,19,20,21,22,23,26,29,30,4,5,6,8,9,10,12,16,17,7,13,15,14,24,25,28,27; shrinkwrap off; prio _q$1 first; reg _q$1 ebx; reg _p$1#2 ecx

struct tagWPARANGEDESC;
struct tagCONSTPARAMINFO;

struct tagCONSTPARAMINFO {
    unsigned char param;            // 0x0
    unsigned char field_1[0x17];
};

struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;          // 0x0
    char pad_4[0x25];
    unsigned char flags;           // 0x29
    char pad_2a[6];
};

struct tagWPARANGEPARAMINFO {
    unsigned char param;           // 0x0
    char pad_1[3];
    tagWPARANGEDESC *range;         // 0x4
};

struct tagCALLGRAPHNODE {
    unsigned char field_0[0x28];
    tagCONSTPARAMINFO *constParams; // 0x28
    char field_2c[8];
    tagWPARANGEPARAMINFO *ranges;   // 0x34
};

char *getmem(unsigned pool, unsigned size);
int WpaParamIsConstProped(unsigned number, tagCONSTPARAMINFO *info);

// Keep only the ranges that can still decide a compare; rebuild the array in module memory.
void __fastcall WpaCompressRangeParamInfo(tagCALLGRAPHNODE *cg)
{
    tagWPARANGEPARAMINFO *info = cg->ranges;
    if (info == 0)
        return;
    unsigned char keep, nkept = 0, i = 0;
    while (info[i].param != 0) {
        keep = 0;
        int isConst = WpaParamIsConstProped(info[i].param, cg->constParams);
        tagWPARANGEDESC *lst = info[i].range;
        if (isConst)
            lst = 0;
        while (lst != 0 && !keep) {
            if (((lst->flags >> 1) ^ lst->flags) & 1) {
                keep = 1;
                nkept++;
            } else {
                lst = lst->next;
            }
        }
        info[i].range = lst;
        if (keep) {
            tagWPARANGEDESC *prev = lst;
            tagWPARANGEDESC *p;
            for (p = lst->next; p != 0; p = p->next) {
                if ((((p->flags >> 1) ^ p->flags) & 1) != 0) {
                    prev->next = p;
                    prev = p;
                }
            }
            prev->next = p;         // 0 by now
        }
        i++;
    }
    if (nkept != 0) {
        unsigned char j = 0;
        tagWPARANGEPARAMINFO *out = (tagWPARANGEPARAMINFO *)getmem(5, nkept * 8 + 8);
        i = 0;
        while (info[i].param != 0) {
            tagWPARANGEDESC *p = info[i].range;
            if (p != 0) {
                out[j] = info[i];
                tagWPARANGEDESC *nd = (tagWPARANGEDESC *)getmem(5, 0x30);
                *nd = *p;
                out[j].range = nd;
                tagWPARANGEDESC *q = p->next;
                while (q != 0) {
                    tagWPARANGEDESC *n2 = (tagWPARANGEDESC *)getmem(5, 0x30);
                    *n2 = *q;
                    q = q->next;
                    nd->next = n2;
                    nd = n2;
                }
                nd->next = 0;
                j++;
                if (j == nkept)
                    break;
            }
            i++;
        }
        out[nkept].param = 0;
        cg->ranges = out;
        return;
    }
    cg->ranges = 0;
}
