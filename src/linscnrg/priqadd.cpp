// Inserts an interval into the linear-scan register allocator priority queue.
struct tagLSRAINTERVAL;

struct tagLSRAPRIQ {
    tagLSRAINTERVAL **items; // 0x00
    int count;               // 0x04
    int capacity;            // 0x08
};

void __fastcall LsraPriQResize(tagLSRAPRIQ *q);
void __fastcall LsraPriQUpHeap(tagLSRAPRIQ *q, int idx);

// @ 0x10196a30 open 68% frame: whole body; original reserves a dead push ecx/pop ecx frame slot and places LsraPriQResize in a cold block instead of tail-calling LsraPriQUpHeap
void __fastcall LsraPriQAdd(tagLSRAPRIQ *q, tagLSRAINTERVAL *item)
{
    if (q->count == q->capacity)
        LsraPriQResize(q);
    q->items[q->count] = item;
    LsraPriQUpHeap(q, q->count++);
}
