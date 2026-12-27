// The DPC debug-symbol sink: it forwards mutation to the base sink and keeps the patch offsets current.
struct tagLOCBLK;
struct tagFUNC;
struct tagSYMBOL;
namespace CodeViewInfo { class BinaryAnnotation; }

namespace DebugInfoClasses {

struct DebugSSymbols {
    DebugSSymbols();
    virtual void db_inlineSite(tagLOCBLK *, CodeViewInfo::BinaryAnnotation *);
    virtual void db_inlineSiteEnd();
protected:
    virtual void db_funcend();
};

// The patch offsets live in a second base: that is what puts the vftable store after the two zeroings in the ctor.
struct OffsetsBase {
    OffsetsBase();
    char filler_4[0x418 - 4];
    unsigned field_418;
    char filler_41c[0x534 - 0x41c];
    unsigned field_534;
    unsigned field_538;
};

struct DPCDebugSSymbols : DebugSSymbols, OffsetsBase {
    void db_funcend();
    void db_inlineSite(tagLOCBLK *, CodeViewInfo::BinaryAnnotation *);
    void db_inlineSiteEnd();
    void db_entry(tagFUNC *);
    void db_typedef(tagSYMBOL *, unsigned long);
    void UpdateOffset();
    DPCDebugSSymbols();
};

// @ 0x1023dc40 exact
DPCDebugSSymbols::DPCDebugSSymbols() : OffsetsBase()
{
}

OffsetsBase::OffsetsBase() : field_534(0), field_538(0)
{
}

// @ 0x10240ad0 exact
void DPCDebugSSymbols::db_funcend()
{
    DebugSSymbols::db_funcend();
    UpdateOffset();
}

// @ 0x10240ae0 exact
void DPCDebugSSymbols::db_inlineSite(tagLOCBLK *blk, CodeViewInfo::BinaryAnnotation *ann)
{
    DebugSSymbols::db_inlineSite(blk, ann);
    UpdateOffset();
}

// @ 0x10240b00 exact
void DPCDebugSSymbols::db_inlineSiteEnd()
{
    DebugSSymbols::db_inlineSiteEnd();
    UpdateOffset();
}

// @ 0x102404f0 exact
void DPCDebugSSymbols::UpdateOffset()
{
    unsigned *current = &field_418;
    unsigned delta = *current - field_538;
    field_534 += 3;
    field_534 += delta;
    field_534 &= ~3u;
    field_538 = *current;
}

} // namespace DebugInfoClasses
