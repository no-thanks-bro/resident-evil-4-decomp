#include "new.h"
#include "eprintf.h"
#include "gx.h"
#include "ps2otw.h"
#include "stdarg.h"

/* Text on the screen for the developers. The drawing itself is not in this version of the game. */
struct EPRINTF_WORK {
    s16 x;
    s16 y;
    u32 color; /* 0x4 */
    u32 z;     /* 0x8 */
    u8 field_0x0c;
    u8 type; /* 0xD */
};

class cDbgPrint {
public:
    OTW otw;
    u8 field_0x18[0x2604];
    u8* buff; /* 0x261C */
    u32 field_0x2620;
    u8* font; /* 0x2624 */

    cDbgPrint() : font(0), buff(0) {}
    ~cDbgPrint()
    {
        if (buff) {
            delete[] buff;
            buff = 0;
        }
        if (font) {
            delete font;
            font = 0;
        }
    }
};

static _GXColor back_color = { 0xFF, 0xA0, 0xA0, 0x60 };
int eprintf_init = 0;
cDbgPrint dbg_print;

static void setWork(EPRINTF_WORK* work, int x, int y, u32 color, int type, u32 z);
static void print(EPRINTF_WORK* work, int width, int height, const char* format, va_list ap);

void eprintf(int x, int y, u8 color, int type, const char* format, ...)
{
    EPRINTF_WORK work;
    va_list ap;

    if (eprintf_init) {
        va_start(ap, format);
        setWork(&work, x, y, color, type, 0);
        print(&work, 8, 14, format, ap);
        va_end(ap);
    }
}

static void setWork(EPRINTF_WORK* work, int x, int y, u32 color, int type, u32 z)
{
    work->x = x;
    work->y = y;
    work->type = type;
    work->z = z;
    work->color = color;
}

static void print(EPRINTF_WORK* work, int width, int height, const char* format, va_list ap)
{
    char text[0x200];
}
