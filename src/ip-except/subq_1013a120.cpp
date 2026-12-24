// @ 0x1013a120 forced 0,1,2,3,4,18,23,24,25,27,28,29,26,19,20,21,22,8,9,11,13,14,15,16,17,5,7,10,12,6; frame align pad; reg t313 edx
// The C++ exception regions of a function, read from its tuple list (ip-except.obj).
#include "accessors.h"
#include "tuple.h"
CHECKED_READ(intrinNum)

// The first test reads the number for itself: the original compares one copy of it three times.
static __forceinline bool IsB97OrB95(unsigned short intrinsic) { return intrinsic == 0xb97 || intrinsic == 0xb95; }
static __forceinline bool IsUnwindIntrinsic(Tuple *t)
{
    return Read_intrinNum(t) == 0xb94 || IsB97OrB95(Read_intrinNum(t));
}

struct FunctionBody { char field_0[0x1c]; Tuple *first; };
struct FunctionRecord { FunctionBody *body; };
struct tagFUNC { char field_0[8]; FunctionRecord *record; };

namespace InterProceduralExceptionOptimization {

struct HandlerType { char field_0[4]; tagSYMBOL *type; unsigned catchObject; };

class CppEHRegionNode {
public:
    CppEHRegionNode *next;
    tagSYMBOL *type;                                // of a catch: what it catches
    unsigned catchObject;
    CppEHRegionNode *tryRegion;
    CppEHRegionNode *nextCatch;
    CppEHRegionNode *firstChild;
    CppEHRegionNode *parent;
    Tuple *firstTuple;
    Tuple *lastTuple;
    char field_24[0x10];
    unsigned char field_34 : 4;
    unsigned char hasLocalUnwind : 1;
    unsigned char field_34_5 : 1;
    unsigned char catchesAll : 1;
    unsigned char dead : 1;

    enum Kind { Root = 1, Try, Catch };
    bool IsTry() const;
    void SetTryRegion(CppEHRegionNode *region);
};

typedef CppEHRegionNode *(*RegionFactory)(CppEHRegionNode::Kind, CppEHRegionNode *, unsigned);

bool TypeDescriptorIsEllipsis(tagSYMBOL *descriptor);
void ProcessCallInstruction(Tuple *t, CppEHRegionNode *node);

enum { OP_TRY = 0x57d, OP_CATCH, OP_END_CATCH };

CppEHRegionNode *BuildCppRegionTree(tagFUNC *func, RegionFactory makeRegion, bool recordTuples)
{
    CppEHRegionNode *root = makeRegion(CppEHRegionNode::Root, 0, 1);
    unsigned count = 2;
    CppEHRegionNode *node = root;
    for (Tuple *t = func->record->body->first; t; t = t->next) {
        switch (t->opcode) {
        case OP_TRY:
            node = makeRegion(CppEHRegionNode::Try, node, count++);
            if (recordTuples)
                node->firstTuple = t;
            break;
        case OP_CATCH: {
            CppEHRegionNode *tryRegion = node->IsTry() ? node : node->tryRegion;
            if (recordTuples)
                node->lastTuple = t;
            node = makeRegion(CppEHRegionNode::Catch, node->parent, count++);
            node->SetTryRegion(tryRegion);
            HandlerType *handler = (HandlerType *)t->field_3c;
            tagSYMBOL *type = handler->type;
            unsigned catchObject = handler->catchObject;
            node->type = type;
            node->catchObject = catchObject;
            if (TypeDescriptorIsEllipsis(type))
                node->catchesAll = 1;
            if (recordTuples)
                node->firstTuple = t;
            break;
        }
        case OP_END_CATCH:
            if (recordTuples)
                node->lastTuple = t;
            node = node->parent;
            break;
        }
        if (t->kind == 0x12) {
            if (IsUnwindIntrinsic(t))
                node->hasLocalUnwind = 1;
        }
        if (!recordTuples && (t->flags & 1) && t->kind == 0xe)
            ProcessCallInstruction(t, node);
    }
    return root;
}

}
