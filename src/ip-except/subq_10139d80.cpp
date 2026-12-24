// build: ltcg /Ob1 /EHs-c-
// ip-except.obj: the types that a try region's body throws, passed on to its handlers.
struct tagBV;
struct tagSYMBOL;
struct tagSBVNEXTPOS {
    int field_0, field_4, field_8;
};
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
unsigned char SbvCmp(tagBV *, tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvFreeList(tagBV *);
void SbvClrBit(tagBV *, unsigned long);
tagSYMBOL *ModL2SymLook(unsigned long);

namespace InterProceduralExceptionOptimization {
bool ThrowInfoMatchesCatch(tagSYMBOL *thrown, tagSYMBOL *caught, unsigned long catchObject);

class CppEHRegionNode {
public:
    CppEHRegionNode *next;
    union {
        CppEHRegionNode *firstCatch;                // of a try region
        tagSYMBOL *type;                            // of a catch: what it catches
    };
    unsigned long catchObject;
    CppEHRegionNode *tryRegion;
    CppEHRegionNode *nextCatch;                     // 0x10
    char field_14[0x10];
    tagBV *cumulativeThrownTypes;                   // 0x24
    tagBV *inFlight;
    char field_2c[8];
    unsigned char field_34 : 2;
    unsigned char unknownCumulative : 1;
    unsigned char unknownInFlight : 1;
    unsigned char field_34_4 : 1;
    unsigned char field_34_5 : 1;
    unsigned char catchesAll : 1;
    unsigned char dead : 1;

    void SetIsDead(bool);
    bool SetHasUnknownInFlightThrownTypes();
    bool SetHasUnknownCumulativeThrownTypes(bool value);
    bool AddInFlightThrowInfoSymbol(tagSYMBOL *);
};

// Bodies for the link, which decides from them how the caller below is written: the argument is not read, and ecx
// survives the call.
void CppEHRegionNode::SetIsDead(bool)
{
    dead = 0;
}

bool CppEHRegionNode::SetHasUnknownInFlightThrownTypes()
{
    bool wasUnknown = unknownInFlight;
    unknownInFlight = 1;
    return !wasUnknown;
}

class PropagateThrownTypesVisitor {
    tagBV *types, *previous;
    unsigned char changed : 1;
    unsigned char field_c_1 : 1;
    unsigned char requeue : 1;
public:
    virtual void VisitTry(CppEHRegionNode *);
    bool VisitNodeHelper(CppEHRegionNode *);
};

// @ 0x10139d80 forced 0,2,31,3,4,11,12,13,14,15,16,17,30,32,34,35,37,39,18,19,20,21,22,23,24,27,28,29,25,26,33~,5,6,7,8,9,10,36,38,1; frame align on; reg index ecx
// Collects what the body throws, then gives each handler the types it catches and takes them out of the region's own
// set. The visitor notes whether that set is another one than before.
void PropagateThrownTypesVisitor::VisitTry(CppEHRegionNode *node)
{
    SbvFreeList(previous);
    if (node->cumulativeThrownTypes)
        SbvCopy(previous, node->cumulativeThrownTypes);
    bool wasUnknown = node->unknownCumulative;
    VisitNodeHelper(node);
    bool differs = false;       // in the loop: whether a handler for everything is reached
    for (CppEHRegionNode *handler = node->firstCatch; handler; handler = handler->nextCatch) {
        if (handler->catchesAll) {
            differs = false;
            if (node->cumulativeThrownTypes) {
                tagSBVNEXTPOS pos;
                for (unsigned long index = SbvNextEx(node->cumulativeThrownTypes, &pos); index != -1;
                     index = SbvNextEx(0, &pos)) {
                    differs = true;
                    if (handler->AddInFlightThrowInfoSymbol(ModL2SymLook(index)))
                        requeue = 1;
                }
                SbvFreeList(node->cumulativeThrownTypes);
            }
            if (node->unknownCumulative) {
                if (!wasUnknown)
                    requeue = 1;
                differs = true;
                handler->SetHasUnknownInFlightThrownTypes();
            }
            node->SetHasUnknownCumulativeThrownTypes(false);
            if (differs)
                handler->SetIsDead(false);
            differs = false;
        } else {
            if (node->unknownCumulative) {
                if (!wasUnknown)
                    requeue = 1;
                handler->SetIsDead(false);
                handler->SetHasUnknownInFlightThrownTypes();
            }
            if (node->cumulativeThrownTypes) {
                bool matched = false;
                tagSBVNEXTPOS pos;
                unsigned long i = SbvNextEx(node->cumulativeThrownTypes, &pos);
                while (i != -1) {
                    unsigned long next = SbvNextEx(0, &pos);
                    tagSYMBOL *thrown = ModL2SymLook(i);
                    if (ThrowInfoMatchesCatch(thrown, handler->type, handler->catchObject)) {
                        matched = true;
                        SbvClrBit(node->cumulativeThrownTypes, i);
                        if (handler->AddInFlightThrowInfoSymbol(thrown))
                            requeue = 1;
                    }
                    i = next;
                }
                if (matched)
                    handler->SetIsDead(false);
            }
        }
    }
    if (node->cumulativeThrownTypes && !SbvCmp(node->cumulativeThrownTypes, previous))
        differs = true;
    if (wasUnknown != node->unknownCumulative)
        differs = true;
    if (differs)
        changed = differs;
}
}
