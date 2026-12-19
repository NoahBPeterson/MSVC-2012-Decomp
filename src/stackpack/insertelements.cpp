// Inserts a symbol node into the StackPack doubly-linked list after `after` (or at head).
struct tagSYM {
    char pad_00[0x34];
    tagSYM *next; // 0x34
    tagSYM *prev; // 0x38
};

class StackPack {
public:
    char pad_00[0x1c];
    tagSYM *head; // 0x1c

protected:
    void InsertStackElements(tagSYM *after, tagSYM *node);
};

// @ 0x10091890 forced 0,1,2,3,7,4,5,6; reg _node$2 edx
void StackPack::InsertStackElements(tagSYM *after, tagSYM *node)
{
    if (after) {
        if (after->next)
            after->next->prev = node;
        node->next = after->next;
        after->next = node;
        node->prev = after;
    } else {
        if (head)
            head->prev = node;
        node->next = head;
        node->prev = 0;
        head = node;
    }
}
