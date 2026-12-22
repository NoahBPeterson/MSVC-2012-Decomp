// Queues the vectorizer's and the parallelizer's messages for a loop that is not in a form they handle.
struct TupleInfo { char field_0[0xb0]; unsigned char flags_b0; };
class Tuple {
public:
    char field_0[0x3c];
    TupleInfo *field_3c;
};
struct tagLOOP;
enum LUR_ANALYSIS_RESULT { LUR_NONE };
extern unsigned short g_100176d8[];
extern unsigned short g_1002d408[];
extern unsigned short *g_1001d758[];
extern unsigned short *g_1001d908[];
unsigned short *__NMSG_TEXT(unsigned);
class VectorizerDiagnosticManager {
public:
    char field_0[0xc];
    unsigned field_c;
    unsigned field_10;
    void QueueDiagnostic(unsigned short *, ...);
    void QueueDoLoopFormDiagnostic(tagLOOP *, LUR_ANALYSIS_RESULT);
private:
    void enqueueDiagnosticHeader(Tuple *, int);
    void enqueueDiagnosticHeader(tagLOOP *, int);
};
// @ 0x100872d0 forced 0,1,5,9,10/2,3,4,6,7,8
void VectorizerDiagnosticManager::QueueDoLoopFormDiagnostic(tagLOOP *loop, LUR_ANALYSIS_RESULT result)
{
    if (!result)
        return;
    if (field_c > 1) {
        enqueueDiagnosticHeader(loop, 0x138a);
        unsigned short *text = __NMSG_TEXT(0x11b);
        QueueDiagnostic(text, g_1001d758[result]);
        if (field_c > 2)
            QueueDiagnostic(g_1002d408, g_1001d908[result]);
        QueueDiagnostic(g_100176d8);
    }
    if (field_10 > 1) {
        enqueueDiagnosticHeader(loop, 0x1394);
        unsigned short *text = __NMSG_TEXT(0x11c);
        QueueDiagnostic(text, g_1001d758[result]);
        if (field_10 > 2)
            QueueDiagnostic(g_1002d408, g_1001d908[result]);
        QueueDiagnostic(g_100176d8);
    }
}
